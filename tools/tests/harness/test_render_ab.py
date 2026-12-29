"""Reject misleading comparisons even when both sides wrote full dumps."""
from pathlib import Path
import struct
import tempfile
import unittest

from render_ab import settings, validate, DEFAULT_SCENES


class Comparison(unittest.TestCase):
    def test_isolation(self):
        self.assertEqual(DEFAULT_SCENES, ("turn", "dive", "fire", "legacy"))
        def config(scene, msn):
            args = settings(scene, "extended", 127, 30, mission=msn, mips=1, sky=1, recovery=3)
            return dict(arg.split("=", 1) for arg in args[1::2])
        cfg = config("start", 0)
        self.assertEqual([cfg[k] for k in ("research_mission", "mipmaps", "texcache", "smooth_sky",
                                           "native_batch", "render_recovery", "view_distance")],
                         ["1", "1", "0", "1", "30", "3", "1"])
        self.assertEqual(config("legacy", 8)["mipmaps"], "0")
        self.assertEqual(config("fire", 8)["research_mission"], "9")

    def test_hybrid_selection(self):
        for scene, pair in [("fire", ("1", "1")), ("legacy", ("0", "0"))]:
            cfg = dict(arg.split("=", 1) for arg in settings(scene, "extended", 127, 31, cache=1)[1::2])
            self.assertEqual((cfg["texcache"], cfg["mipmaps"]), pair)

    def test_actual_load(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out/"pcsx2.log").touch()
            for name, size in (("RAM", 2097152), ("VRAM", 1048576)):
                with (out / f"{name}_6500.BIN").open("wb") as stream:
                    stream.truncate(size)
            target = "TARGET_6500_0.BIN"
            (out/target).write_bytes(struct.pack("<4sHH10x", b"AC3T", 1, 1))
            msg = ("settings: render_batch 127 smooth_sky 0\nsettings: native_batch 30\n"
                   "settings: texcache 0 mipmaps 0\nsettings: render_recovery 2\nrenderer mission id 28\n")
            def check(text):
                (out/"AC3LOG.TXT").write_text(text)
                return validate(out, 6500, 127, 30, mips=0, recovery=2, mission=28)
            self.assertEqual(check(msg), [target])
            hybrid = msg.replace("texcache 0", "texcache 1")
            counts = ("adaptive: evictions 4 candidates 3 loads 1 bytes 8192 hits 2 escapes 0 "
                      "busy 0 changed 0 checked 3 bad 0\n")
            for bad in ("", counts.replace("checked 3", "checked 2"), counts.replace("bad 0", "bad 1")):
                (out/"AC3LOG.TXT").write_text(hybrid + bad)
                with self.assertRaisesRegex(ValueError, "Hybrid"):
                    validate(out, 6500, 127, 30, cache=1, mips=0, mission=28)
            (out/"AC3LOG.TXT").write_text(hybrid + counts)
            for cache in (1, 2):
                self.assertEqual(validate(out, 6500, 127, 30, cache=cache, mips=0, mission=28,
                                          require_compact=True), [target])
            with self.assertRaisesRegex(ValueError, "texcache"):
                validate(out, 6500, 127, 30, cache=1)
            with self.assertRaisesRegex(ValueError, "remap"):
                check(msg + "VU remap checked 3 bad 1\n")
            for bad in (msg.replace("mipmaps 0", "mipmaps 1"), msg.replace("texcache 0", "texcache 1"),
                        msg.replace("recovery 2", "recovery 0"), msg.replace("sky 0", "sky 1"),
                        msg.replace("id 28", "id 3"), msg + "renderer mission id 3\n",
                        msg.replace("renderer mission id", "missing")):
                with self.assertRaisesRegex(ValueError, "unconfirmed"):
                    check(bad)


if __name__ == "__main__":
    unittest.main()
