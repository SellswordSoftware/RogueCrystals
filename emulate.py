#!/usr/bin/env python3
"""Build Rogue Crystals for Rev0 and open it in the native CHGame emulator."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys


def main():
    root = Path(__file__).resolve().parent
    sketch = root / "roguecrystals"
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--no-build", action="store_true", help="Reuse the last Rev0 build")
    parser.add_argument("--executable", type=Path, help="Path to the native CHGame emulator")
    args = parser.parse_args()

    executable = args.executable or os.environ.get("CHGAME_EMULATOR") or shutil.which("CHGame_Emulator")
    if not executable:
        parser.error("Set --executable or CHGAME_EMULATOR to the native emulator path.")
    emulator = Path(executable).resolve()
    if not emulator.is_file() or not os.access(emulator, os.X_OK):
        parser.error(f"Emulator is missing or not executable: {emulator}")

    if not args.no_build:
        build = subprocess.run(["bash", str(root / "build.sh"), "rev0"], cwd=root)
        if build.returncode:
            return build.returncode

    rom = sketch / "build/rev0/release/roguecrystals.ino.bin"
    if not rom.is_file():
        parser.error("Firmware is missing. Run again without --no-build.")
    return subprocess.call([
        str(emulator), str(rom), "--integer-scale", "--scale", "4", "--no-sd",
    ], cwd=emulator.parent)


if __name__ == "__main__":
    sys.exit(main())
