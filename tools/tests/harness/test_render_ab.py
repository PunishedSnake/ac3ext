"""Reject misleading comparisons even when both sides wrote full dumps."""
from pathlib import Path
import struct
import tempfile
import unittest

from render_ab import settings, validate, DEFAULT_SCENES, RETIRED


def config(*args, **kw):
    return dict(arg.split("=", 1) for arg in settings(*args, **kw)[1::2])


class Comparison(unittest.TestCase):
    def test_settings(self):
        self.assertEqual(DEFAULT_SCENES, ("turn", "dive", "fire", "legacy"))
        cfg = config("start", "extended", ["bloom=1", "mipmaps=1"], ["bloom=2"], mission=0)
        self.assertEqual([cfg[k] for k in ("research_mission", "bloom", "mipmaps", "view_distance", "language")], ["1", "2", "1", "1", "0"])
        # a build from before 1 January 2027 runs with what is built in now
        self.assertEqual({k: cfg[k] for k in RETIRED}, {k: str(v) for k, v in RETIRED.items()})
        self.assertEqual(config("fire", "normal", mission=8)["research_mission"], "9")
        self.assertEqual(config("fire", "normal")["view_distance"], "0")
        self.assertEqual([config("legacy", "extended")[k] for k in ("mipmaps", "far_detail", "view_distance")], ["0", "0", "0"])

    def test_actual_load(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out/"pcsx2.log").touch()
            for name, size in (("RAM", 2097152), ("VRAM", 1048576)):
                with (out / f"{name}_6500.BIN").open("wb") as stream:
                    stream.truncate(size)
            target = "TARGET_6500_0.BIN"
            (out/target).write_bytes(struct.pack("<4sHH10x", b"AC3T", 1, 1))
            msg = ("renderer mission id 28\nterrain mip memo checked 12 bad 0\n"
                   "render stages: pictures 9 bounds hits/scans 0/0 near 0 post reuse/busy 36/0\n"
                   "emotion pool: live work/mip/land/disc 0/0/0/0 opens 3 pending 0 bad 0\n"
                   "layers: heads peak 9 resizes 1 tick runs peak 2 held 0 lost 0 native lost 0 local fallback 0 model peak 3 full lists 0\n"
                   "adaptive: evictions 4 candidates 3 loads 1 bytes 8192 hits 2 escapes 0 busy 0 changed 0 checked 3 bad 0\n")
            def check(text, mission=28):
                (out/"AC3LOG.TXT").write_text(text)
                return validate(out, 6500, mission=mission)
            self.assertEqual(check(msg), [target])
            self.assertEqual(check("", None), [target])
            for bad in (msg.replace("id 28", "id 3"), msg + "renderer mission id 3\n", msg.replace("renderer mission id", "missing")):
                with self.assertRaisesRegex(ValueError, "unconfirmed"):
                    check(bad)
            for was, now, why in (("checked 12 bad 0", "checked 12 bad 1", "mip memo"), ("36/0", "36/1", "post reuse"), ("pending 0 bad 0", "pending 0 bad 2", "emotion pool"),
                                  ("native lost 0", "native lost 4", "draw lists"), ("full lists 0", "full lists 1", "draw lists"), ("checked 3 bad 0", "checked 3 bad 1", "compact")):
                with self.assertRaisesRegex(ValueError, why):
                    check(msg.replace(was, now))
            with self.assertRaisesRegex(ValueError, "runtime"):
                check(msg + "gs check: a register\n")


if __name__ == "__main__":
    unittest.main()
