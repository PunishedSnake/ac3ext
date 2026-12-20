"""Synthetic logs exercise the same format strings as the EE heartbeat."""
from pathlib import Path
import re
import unittest

from render_routes import windows


def heartbeat(field, count):
    src = (Path(__file__).resolve().parents[3] / "game/platform/ps2/main.c").read_text()
    for fmt in re.findall(r'rt_log\("([^"]+)\\n"', src):
        if fmt.startswith("field "):
            yield fmt % (field, 123)
            yield cost % ("active submit", 300, 3, 5, 6, 7000)
        elif fmt.startswith("native VU1/EE"):
            yield fmt % (40, 4, 12, 120, 2, 6, 9)
        elif fmt.startswith("buffered cumulative"):
            yield fmt % ((count,) + (0,) * 7)
        elif " cumulative " in fmt or fmt.startswith("pack reads/seeks "):
            yield fmt % ((count,) * fmt.count("%u"))
        elif fmt.startswith("flight %s "):
            cost = fmt


class Routes(unittest.TestCase):
    def test_partial_and_wrap(self):
        rows = list(windows([*heartbeat(1200, 0xfffffffe), *heartbeat(1800, 3),
                             *heartbeat(3000, 20), *list(heartbeat(3600, 25))[:-1]]))
        self.assertEqual(len(rows), 3)
        self.assertNotIn("direct", rows[0])
        self.assertEqual(rows[1]["arithmetic"], 5)
        for key in ("inline_upload", "inline_single", "inline_stream", "image_load", "image_busy",
                    "rescue_near", "rescue_detail", "bypass"):
            self.assertEqual(rows[1][key], 5)
        self.assertEqual(rows[1]["words_saved"], 120)
        self.assertEqual(rows[1]["active_p95_ms"], 5)
        self.assertNotIn("direct", rows[2])

    def test_buckets(self):
        old = [x for x in heartbeat(600, 4) if not x.startswith("buffered cumulative")]
        rows = list(windows([*old, *heartbeat(1200, 7), *heartbeat(1800, 11),
                             "==== AC3ext boot ====", *heartbeat(2400, 3)]))
        self.assertNotIn("buf_control", rows[0])
        self.assertNotIn("buf_control", rows[1])
        self.assertEqual(rows[1]["buffered"], 3)
        self.assertEqual(rows[2]["buf_control"], 4)
        self.assertNotIn("buffered", rows[3])
        with self.assertRaisesRegex(ValueError, "buffered"):
            list(windows(x.replace("read/state 1", "read/state 2") for x in heartbeat(600, 1)))

    def test_inconsistent(self):
        with self.assertRaises(ValueError):
            list(windows(x.replace("saved 120", "saved 100") for x in heartbeat(600, 1)))


if __name__ == "__main__":
    unittest.main()
