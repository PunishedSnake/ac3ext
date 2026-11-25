"""Decode radio cue headers and timed events from the BPB mission bundles."""
import csv
import struct
import sys
from pathlib import Path

from ac3lib.disc import Disc
from ac3lib.packs import bph_entries
from ac3lib.ulz import decompress


def children(data):
    count = struct.unpack_from("<I",data)[0]
    offsets = list(struct.unpack_from(f"<{count}I",data,4)) + [len(data)]
    assert offsets[0] == 4+4*count and offsets == sorted(offsets)
    return [data[a:b] for a,b in zip(offsets,offsets[1:])]


def extract(path, output):
    disc = Disc(path)
    pack = disc.read("ACE.BPB")
    entries = bph_entries(disc.read("ACE.BPH"))
    with Path(output).open("w") as f:
        out = csv.writer(f,delimiter="\t",lineterminator="\n")
        out.writerow("bpb member alternative cue kind tick action value audio_asset audio_byte_offset".split())
        resident = disc.read("ACE3.BIN")
        mission_bundles = struct.unpack_from("<61H", resident, 0x800b0b08-0x8000f800)
        for index in range(5,66):
            e = entries[index]
            bundle = children(pack[e["offset"]:e["offset"]+e["size"]])
            mission = mission_bundles.index(index)
            table = struct.unpack_from("<I",resident,0x800b29f4-0x8000f800+4*mission)[0]
            bank = bundle[16]
            first, total, header_words, spu_base, sample_size = struct.unpack_from("<BBHII", bank)
            script = decompress(bundle[7])[0]
            alts = children(script) if struct.unpack_from("<I",script)[0]==3 else [script]
            for alt,data in enumerate(alts):
                sections = children(data)
                if len(sections)==4:
                    continue
                section = sections[4]
                count = struct.unpack_from("<I",section)[0]
                for cue in range(count):
                    kind,arg,pos = struct.unpack_from("<BBh",section,4+cue*4)
                    if kind==0:
                        tag = struct.unpack_from("<H",resident,table-0x8000f800+12*arg)[0]
                        asset = f"stream/{tag & 2047}" if tag != 65535 else ""
                        out.writerow((index,7,alt,cue,"stream","","descriptor_index",arg,asset,""))
                        continue
                    offset = 4+count*4+4*pos
                    assert offset>=4+count*4
                    while True:
                        tick,op,value = struct.unpack_from("<hBB",section,offset)
                        if tick==-1:
                            break
                        action = {0:"sound_id",1:"display_1",2:"display_2",4:"panel"}.get(op,f"opcode_{op}")
                        asset, location = "", ""
                        if op == 0 and first <= value < first + total:
                            sample = struct.unpack_from("<I", bank, 12+20*(value-first)+16)[0]
                            if spu_base <= sample < spu_base + sample_size:
                                asset = f"bpb/{index}/16"
                                location = 4*header_words + sample-spu_base
                                assert location < len(bank)
                        out.writerow((index,7,alt,cue,"timed",tick,action,value,asset,location))
                        offset+=4
    disc.f.close()

if __name__ == "__main__":
    extract(*sys.argv[1:])
