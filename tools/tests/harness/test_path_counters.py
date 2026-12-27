"""The heartbeat's own format strings, filled in, against path_counters."""
from pathlib import Path
import re
import unittest

from path_counters import PATHS, WRONG, check

MAIN = Path(__file__).resolve().parents[3] / "game/platform/ps2/main.c"


def heartbeat(value):
    """every line main.c logs, each number the same"""
    lines = re.findall(r'rt_log\("((?:[^"\\]|\\.)*)"', MAIN.read_text(encoding="utf-8"))
    return "".join(re.sub(r"%[-0-9]*[udX]", str(value), l).replace("\\n", "\n") for l in lines if "%s" not in l)


class PathCounters(unittest.TestCase):
    def test_every_pattern_is_in_the_heartbeat(self):
        text = heartbeat(1)
        for name, pattern, *_ in WRONG + PATHS:
            self.assertRegex(text, pattern, name)

    def test_verdicts(self):
        self.assertEqual(len(check(heartbeat(1))[0]), len(WRONG))
        idle = check(heartbeat(0))[0]
        self.assertEqual(len(idle), len(PATHS))
        self.assertTrue(all("never ran" in p for p in idle))
        off = 128 + 256 + 1024 + 2048 + 4096
        self.assertEqual(len(check(heartbeat(0), 31 + off)[0]), len(PATHS) - 3)
        self.assertEqual(len(check("")[0]), len(WRONG)+len(PATHS))


if __name__ == "__main__":
    unittest.main()
