"""Synthetic logs exercise the same format strings as the EE heartbeat."""
from pathlib import Path
import re
import unittest

from render_routes import terrain_windows, windows


def heartbeat(field, count):
    src = (Path(__file__).resolve().parents[3] / "game/platform/ps2/main.c").read_text()
    for fmt in re.findall(r'rt_log\("([^"]+)\\n"', src):
        if fmt.startswith("field "):
            yield fmt % (field, 123)
            yield cost % ("active submit", 300, 3, 5, 6, 7000)
        elif fmt.startswith("native VU1/EE"):
            yield fmt % (40, 4, 12, 120, 2, 6, 9)
        elif " cumulative " in fmt or fmt.startswith("pack reads/seeks "):
            yield fmt % ((count,) * fmt.count("%u"))
        elif fmt.startswith("flight %s "):
            cost = fmt


class Routes(unittest.TestCase):
    def test_terrain_window(self):
        lines = ["renderer mission id 6", "field 4200, phase 80033EF0",
                 "land last tick 936 camera -128750 -821 -67023 forward Q12 -7 -4 4095",
                 "land patches 22321 quads 239287 back faces left out 245761 budget cells 1521 fallbacks 8226 passes redone 0; far land 1056 us a frame (300 frames)",
                 "pack reads/seeks 0/0"]
        row, = terrain_windows(lines + lines[:-1])
        self.assertEqual((row["mission"], row["dx"], row["budget"], row["fallbacks"]), (6,-7,1521,8226))
        self.assertNotIn("tiles_lost_total", row)
        self.assertEqual(list(terrain_windows(lines[:3]+["==== AC3ext boot ===="]+lines[3:])), [])

    def test_partial_and_wrap(self):
        rows = list(windows([*heartbeat(1200, 0xfffffffe), *heartbeat(1800, 3),
                             *heartbeat(3000, 20), *list(heartbeat(3600, 25))[:-1]]))
        self.assertEqual(len(rows), 3)
        self.assertNotIn("outside_filled", rows[0])
        for key in ("outside_lost", "image_load", "uploads_lost", "rescue_near", "rescue_detail", "bypass"):
            self.assertEqual(rows[1][key], 5)
        self.assertEqual(rows[1]["words_saved"], 120)
        self.assertEqual(rows[1]["active_p95_ms"], 5)
        self.assertNotIn("outside_filled", rows[2])

    def test_boots(self):
        rows = list(windows([*heartbeat(600, 4), *heartbeat(1200, 7), *heartbeat(1800, 11),
                             "==== AC3ext boot ====", *heartbeat(2400, 3)]))
        self.assertEqual([row.get("image_move") for row in rows], [4, 3, 4, None])

    def test_inconsistent(self):
        with self.assertRaises(ValueError):
            list(windows(x.replace("saved 120", "saved 100") for x in heartbeat(600, 1)))


if __name__ == "__main__":
    unittest.main()
