"""Decode AC v1 and compare cold, equal-size chain caches within each picture."""
import argparse
import json
from collections import Counter
import re
from pathlib import Path

OUTCOMES = ("memo", "resident", "built", "quota", "pressure", "pending",
            "repeat_quota", "repeat_pressure", "repeat_pending", "pinned", "early")


def pictures(lines, with_levels=False):
    """Raise on loss or incomplete packets. Never join separate samples."""
    frame = pending = None
    for line in lines:
        if "trace levels:" in line:
            m = re.search(r"trace levels: frame (\d+) masks ([13579BDF]{1,16})\s*$", line)
            if frame is not None or pending or not m:
                raise ValueError("invalid level mask record")
            pending = int(m[1]), [int(x, 16) for x in m[2]]
            continue
        match = re.search(r"(trace sample:|trace end\b|\btk |\bte )", line)
        if not match:
            continue
        row = line[match.start():].strip()
        if row.startswith("trace sample:"):
            m = re.fullmatch(r"trace sample: frame (\d+) keys (\d+) events (\d+) lost (\d+) v1", row)
            if frame is not None or not m:
                raise ValueError("invalid or interrupted header")
            frame, nk, ne, lost = map(int, m.groups())
            if lost or nk > 16 or ne > 256 or (not ne and nk):
                raise ValueError(f"lost events or invalid size in frame {frame}")
            if not ne:
                frame = None
            if pending and (pending[0] != frame or len(pending[1]) != nk):
                raise ValueError("mask frame or dictionary mismatch")
            levels = pending[1] if pending else None
            pending = None
            keys, events = [], []
        elif frame is None:
            raise ValueError("orphaned trace record")
        elif row.startswith("tk "):
            m = re.fullmatch(r"tk (\d+) ([0-9A-Fa-f]{56})", row)
            if not m or int(m[1]) != len(keys) or events or len(keys) >= nk or m[2].upper() in keys:
                raise ValueError("invalid key dictionary")
            keys.append(m[2].upper())
        elif row.startswith("te "):
            m = re.fullmatch(r"te (\d+) ([0-9A-Fa-f]+)", row)
            if (not m or int(m[1]) != len(events) or len(keys) != nk or
                    len(m[2]) != 4*min(32, ne-len(events))):
                raise ValueError("missing or malformed trace chunk")
            for i in range(0, len(m[2]), 4):
                value = int(m[2][i:i+4], 16)
                key, result, slot = value >> 12, (value >> 8) & 15, value & 255
                if (result >= len(OUTCOMES) or (slot >= 64 if result < 3 else slot != 255)
                        or (key != 0 if result == 10 else key >= nk)):
                    raise ValueError("invalid trace event")
                events.append((None if result == 10 else keys[key], OUTCOMES[result], slot))
        elif row == f"trace end {frame}" and len(events) == ne and len(keys) == nk:
            yield (frame, events, dict(zip(keys, levels)) if levels else None) if with_levels else (frame, events)
            frame = None
        else:
            raise ValueError("incomplete or mismatched trace")
    if frame is not None or pending:
        raise ValueError("truncated trace")


def pinned_footprint(events, masks, slots):
    """Cold picture, no eviction, whole-request admission. Model the three
    32/8/2-block regions independently. Never split a level across slots."""
    if slots < 1:
        raise ValueError("no GS slots")
    used = [0, 0, 0]
    accepted, refused = set(), set()
    skipped = unknown = 0
    for key, _, _ in events:
        if key is None:
            unknown += 1
            continue
        if key in accepted:
            continue
        mask = masks.get(key, 15)
        want = [i for i in range(3) if mask & (2 << i)]
        if any(used[i] >= 3*slots for i in want):
            refused.add(key)
            skipped += 1
            continue
        accepted.add(key)
        for i in want:
            used[i] += 1
    return dict(levels=used, payload_bytes=sum(n*b for n, b in zip(used, (8192, 2048, 512))),
                refused_keys=len(refused), missed_events=skipped, unidentified=unknown)


def misses(requests, capacity, policy):
    cache = {}
    count = 0
    for i, key in enumerate(requests):
        if key not in cache:
            count += 1
            if len(cache) == capacity:
                if policy == "future":
                    def next_use(k):
                        try:
                            return requests.index(k, i+1)
                        except ValueError:
                            return len(requests)
                    victim = max(cache, key=next_use)
                elif policy == "lfu":
                    victim = min(cache, key=cache.get)
                else:
                    victim = min(cache, key=lambda k: cache[k][1])
                del cache[victim]
        cache[key] = (cache.get(key, (0,))[0]+1, i)
    return count


def audit(events):
    """Reconstruct observed chain placements inside a single picture."""
    resident, stamp, by_slot = {}, {}, {}
    builds = versions = moves = overflow = 0
    for key, result, slot in events:
        if key is None:
            continue
        identity = key[:16]  # page and palette/layer, excluding the version tuple
        if stamp.get(identity, key) != key:
            versions += 1
        stamp[identity] = key
        if slot == 255:
            continue
        moves += key in resident and resident[key] != slot
        resident[key] = slot
        builds += result == "built"
        seen = by_slot.setdefault(slot, set())
        seen.add(identity)
        overflow += len(seen) == 4
        if len(seen) == 4:
            seen.clear()  # another occupant implies at least one change of ownership
            seen.add(identity)
    return dict(slots=len(by_slot), version_changes=versions, relocations=moves,
                turnover_lower_bound=overflow, built_bytes=builds*10752)


def mission_pictures(lines, mission, with_levels=False):
    """Use only trace packets after the requested mission marker."""
    current = None
    ids = []
    for line in lines:
        if "settings: renderer_stages " in line:
            current = None
        match = re.search(r"renderer mission id (\d+),", line)
        if match:
            current = int(match[1])
        if "trace sample: frame " in line and " events 0 " not in line:
            ids.append(current)
    samples = list(pictures(lines, with_levels))
    if len(samples) != len(ids):
        raise ValueError("ambiguous sample boundaries")
    return [s for m, s in zip(ids, samples) if mission is None or mission == m]


def rank(samples, limit):
    # At most one vote per sampled picture. Repeated memo hits in a single
    # large batch should not dictate map-wide preparation priorities.
    counts = Counter(k[:16] for _, events in samples
                     for k in sorted({k[:16] for k, _, _ in events if k is not None}))
    return sorted(counts, key=lambda k: (-counts[k], k))[:limit]


def profile(samples, mission, map_id, limit):
    return dict(version=1, mission=mission, map_id=map_id, chains=limit,
                pictures=len(samples), keys=rank(samples, limit))


def evaluate(data, samples, mission, map_id, limit):
    if (not isinstance(data, dict) or data.get("version") != 1 or data.get("mission") != mission or
            data.get("map_id") != map_id or data.get("chains") != limit):
        raise ValueError("profile identity or chain budget mismatch")
    keys = data.get("keys")
    if (not isinstance(keys, list) or not keys or len(keys) > limit or
            not all(isinstance(k, str) and re.fullmatch("[0-9A-F]{16}", k) for k in keys)
            or len(keys) != len(set(keys))):
        raise ValueError("invalid profile keys")
    queries = [k[:16] for _, events in samples for k, _, _ in events if k is not None]
    return dict(covered=sum(q in keys for q in queries), requests=len(queries),
                unused=len(set(keys)-set(queries)))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--chains", type=int, default=6)
    parser.add_argument("--audit", action="store_true")
    parser.add_argument("--slots", type=int, help="compare pinned full and split chains for N empty mip slots")
    parser.add_argument("--mission", type=int)
    parser.add_argument("--map-id", help="map and build identity for advisory profiles")
    group = parser.add_mutually_exclusive_group()
    group.add_argument("--profile-out", type=Path)
    group.add_argument("--compare-profile", type=Path)
    args = parser.parse_args()
    if (args.profile_out or args.compare_profile) and (args.mission is None or not args.map_id):
        parser.error("profiles require --mission and --map-id")
    if args.slots is not None and not 1 <= args.slots <= 64:
        parser.error("provide 1 to 64 mip slots")
    if args.chains < 1:
        parser.error("provide a positive chain capacity")
    try:
        measured = mission_pictures(args.log.read_text(errors="replace").splitlines(), args.mission, True)
        samples = [(frame, events) for frame, events, _ in measured]
    except ValueError as exc:
        parser.error(str(exc))
    if not samples:
        parser.error("no complete non-empty samples")
    try:
        if args.profile_out:
            data = profile(samples, args.mission, args.map_id, args.chains)
            if not data["keys"]:
                parser.error("no identified chains to train on")
            with args.profile_out.open("x") as f:
                json.dump(data, f, indent=2)
        elif args.compare_profile:
            data = json.loads(args.compare_profile.read_text())
            print("advisory coverage", evaluate(data, samples, args.mission, args.map_id, args.chains))
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    for frame, events, masks in measured:
        if args.slots:
            print("pinned full", frame, pinned_footprint(events, {}, args.slots))
            print("pinned split", frame, pinned_footprint(events, masks, args.slots)
                  if masks is not None else "no level masks in trace")
        if args.audit:
            print("placement", frame, audit(events))
        print("frame", frame, "observed", dict(Counter(r for _, r, _ in events)))
        requests = [k for k, _, _ in events if k is not None]
        print("cold chain misses", {p: misses(requests, args.chains, p) for p in ("lru", "lfu", "future")},
              "unlimited", len(set(requests)))


if __name__ == "__main__":
    main()
