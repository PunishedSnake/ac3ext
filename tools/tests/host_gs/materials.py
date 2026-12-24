#!/usr/bin/env python3
"""materials.c, built like run.py's scene and run. Needs gcc, Linux on x86-64 and $PS2SDK; no dumps."""
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run  # noqa: E402

if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as tmp:
        exe = run.build(Path(tmp), {"renderer": "materials", "scene": None})
        sys.exit(subprocess.run(["setarch", "-R", str(exe), *sys.argv[1:]]).returncode)
