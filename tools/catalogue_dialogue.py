"""Trace resident stream descriptors to XA audio sectors and display control words."""
import argparse
import csv
import struct
from pathlib import Path

from ac3lib.disc import Disc
from ac3lib.packs import sph_entries


def extract(paths, output):
    discs = [Disc(path) for path in paths]
    resident = discs[0].read("ACE3.BIN")
    assert resident == discs[1].read("ACE3.BIN")
    base = 0x8000f800
    def word(address):
        return struct.unpack_from("<I", resident, address-base)[0]
    indexes = [sph_entries(d.read("ACE.SPH")) for d in discs]
    assert [index["disc"] for index in indexes] == [1, 2]
    output.mkdir(parents=True, exist_ok=True)
    with (output/"streams.tsv").open("w") as links, (output/"display.tsv").open("w") as events:
        link = csv.writer(links, delimiter="\t", lineterminator="\n")
        event = csv.writer(events, delimiter="\t", lineterminator="\n")
        link.writerow("mission_index mission_name cue descriptor stream disc xa_channel start_lba sector_span observed_audio_sectors".split())
        event.writerow("mission_index cue stream disc channel relative_sector display_1 display_2 display_3 panel control".split())
        for mission in range(61):
            start = word(0x800b29f4 + 4*mission)
            end = word(0x800b29f8 + 4*mission) if mission < 60 else 0x800b29f4
            assert (end-start)%12 == 0 and end>start
            name = resident[word(0x800b0ca0+4*mission)-base:].split(b"\0",1)[0].decode("ascii")
            for cue, addr in enumerate(range(start,end,12)):
                tag, _, _, skip, next_ptr = struct.unpack_from("<HhhhI",resident,addr-base)
                if tag == 0xffff:
                    continue
                assert tag & 0x800 and skip == 0 and next_ptr == 0
                sid = tag & 0x7ff
                for disc, idx in zip(discs,indexes):
                    entry = idx["entries"][sid]
                    if not entry["here"]:
                        continue
                    packed = struct.unpack_from("<I",disc.read("ACE.SPH"),20+8*sid)[0]
                    ch = (packed >> 19) & 31
                    length = (packed & 0x7ffff) << ((packed>>24)&7)
                    spb, size = disc.extent("ACE.SPB")
                    assert entry["offset"]+length <= (size+2047)//2048
                    lba = spb + entry["offset"]
                    last = None
                    audio = 0
                    for offset in range(length):
                        sector = disc.raw(lba+offset)
                        channel, mode = sector[17:19]
                        if channel == ch and mode & 4:
                            audio += 1
                        if channel or not mode & 8 or not struct.unpack_from("<I",sector,24)[0] & (1<<ch):
                            continue
                        valid, _, bits = struct.unpack_from("<HHI",sector,28+16*ch)
                        if valid and bits != 0xffffffff and bits != last:
                            event.writerow((mission,cue,sid,idx["disc"],ch,offset,bits>>25,(bits>>18)&127,(bits>>11)&127,(bits>>5)&63,(bits>>2)&7))
                        if valid:
                            last = bits
                    link.writerow((mission,name,cue,f"{addr:08x}",sid,idx["disc"],ch,lba,length,audio))
    for disc in discs:
        disc.f.close()

if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("out", type=Path)
    p.add_argument("discs", nargs=2)
    a = p.parse_args()
    extract(a.discs,a.out)
