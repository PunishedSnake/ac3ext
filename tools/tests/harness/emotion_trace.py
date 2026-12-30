"""Decode AC v1 and compare cold, equal-size chain caches within each picture."""
import argparse
from collections import Counter
import re
from pathlib import Path

OUTCOMES = ("memo", "resident", "built", "quota", "pressure", "pending",
            "repeat_quota", "repeat_pressure", "repeat_pending", "pinned", "early")


def pictures(lines):
    """Raise on loss or incomplete packets. Never join separate samples."""
    frame = None
    for line in lines:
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
            yield frame, events
            frame = None
        else:
            raise ValueError("incomplete or mismatched trace")
    if frame is not None:
        raise ValueError(f"truncated frame {frame}")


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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("log", type=Path)
    parser.add_argument("--chains", type=int, default=6)
    args = parser.parse_args()
    if args.chains < 1:
        parser.error("provide a positive chain capacity")
    try:
        samples = list(pictures(args.log.read_text(errors="replace").splitlines()))
    except ValueError as exc:
        parser.error(str(exc))
    if not samples:
        parser.error("no complete non-empty samples")
    for frame, events in samples:
        print("frame", frame, "observed", dict(Counter(r for _, r, _ in events)))
        requests = [k for k, _, _ in events if k is not None]
        print("cold chain misses", {p: misses(requests, args.chains, p) for p in ("lru", "lfu", "future")},
              "unlimited", len(set(requests)))


if __name__ == "__main__":
    main()
