"""Small captures and a failed launch, without a game or emulator."""
import contextlib
import io
import os
from pathlib import Path
import struct
import subprocess
import sys
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
import golden_frames as gold


class Capture(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.a, self.b = Path(tmp.name)/"a", Path(tmp.name)/"b"
        self.a.mkdir()
        self.b.mkdir()

    def compare(self):
        with contextlib.redirect_stdout(io.StringIO()):
            return gold.compare(self.a, self.b, 0, 0, True)

    def test_exact(self):
        self.assertEqual(self.compare(), 1)
        target = "TARGET_1_0.BIN"
        ram = "RAM_1.BIN"
        pixel = struct.pack("<4sHH8xH", b"AC3T", 1, 1, 0)
        for folder in (self.a, self.b):
            (folder/ram).write_bytes(bytes(2097152))
            (folder/target).write_bytes(pixel)
        self.assertEqual(self.compare(), 0)
        (self.b/ram).write_bytes(bytes(2097151)+b"\x80")
        self.assertEqual(self.compare(), 1)
        (self.b/ram).write_bytes(bytes(2097152))
        (self.b/target).write_bytes(pixel[:-1]+b"\x80")
        self.assertEqual(self.compare(), 1)
        (self.b/target).write_bytes(pixel)
        (self.b/"TARGET_1_1.BIN").write_bytes(pixel)
        self.assertEqual(self.compare(), 1)
        self.a, self.b = self.b, self.a
        self.assertEqual(self.compare(), 1)

    def test_paired_omissions(self):
        for folder in (self.a, self.b):
            (folder/"RAM_1.BIN").write_bytes(bytes(2097152))
        with contextlib.redirect_stdout(io.StringIO()):
            self.assertEqual(gold.compare(self.a, self.b, 0, 0, True, [1]), 1)
            for folder in (self.a, self.b):
                (folder/"VRAM_1.BIN").write_bytes(bytes(1048576))
            self.assertEqual(gold.compare(self.a, self.b, 0, 0, True, [1, 2]), 1)
            self.assertEqual(gold.compare(self.a, self.b, 0, 0, True, [1]), 0)

    def test_failed_launch(self):
        sentinels = {name: name.encode() for name in
                     [*gold.DUMP_FILES, gold.TEST_ELF, "VRAM_1.BIN", "DBGTRACE.TXT",
                      "AC3LOG.TXT", "RAM_1.BIN", "AC3EXT.CFG.OK", "WORK_1.BIN"]}
        for name, data in sentinels.items():
            (self.a/name).write_bytes(data)
        args = SimpleNamespace(game=self.a, fields="1", script=__file__, elf=__file__, pcsx2="missing")
        with patch.dict(os.environ, DISPLAY=":0"), patch.object(subprocess, "Popen", side_effect=OSError):
            with self.assertRaises(OSError):
                gold.run(args, self.b, [])
        self.assertEqual({p.name:p.read_bytes() for p in self.a.iterdir()}, sentinels)
        with self.assertRaises(ValueError):
            gold.run(args, self.b, [])

    def test_masks(self):
        for pair, status in [(["--native","31","65567"],1), (["--native","31","16777215"],1),
                             (["--native","0","16777216"],2), (["--recovery","0","64"],2),
                             (["--native","31","95"],1), (["--batch","64","0"],2)]:
            # Valid options reach the missing game check. argparse rejects invalid options first.
            result = subprocess.run([sys.executable,HERE/"render_ab.py","a","b","out",*pair],
                                    env=dict(os.environ, AC3_GAME=str(self.a)), capture_output=True)
            self.assertEqual(result.returncode, status, result.stderr)
