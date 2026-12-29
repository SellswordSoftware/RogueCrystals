#!/usr/bin/env python3
"""Build Rogue Crystals for Rev0 and open it in the native CHGame emulator."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import sys


def main():
    game = Path(__file__).resolve().parent
    workspace = game.parent
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--no-build", action="store_true", help="Reuse the last Rev0 build")
    parser.add_argument("--executable", type=Path,
                        default=workspace / ".build/chgame-emulator/build/CHGame_Emulator",
                        help="Path to an existing native emulator")
    args = parser.parse_args()

    emulator = args.executable.resolve()
    if not emulator.is_file() or not os.access(emulator, os.X_OK):
        parser.error(f"Emulator is missing or not executable: {emulator}")

    if not args.no_build:
        env = os.environ.copy()
        if not shutil.which("arduino-cli"):
            bundled = workspace / ".build/arduino-cli/resources/app/lib/backend/resources"
            if not (bundled / "arduino-cli").is_file():
                parser.error("arduino-cli was not found on PATH or in the workspace bundle")
            env["PATH"] = str(bundled) + os.pathsep + env.get("PATH", "")
        build = subprocess.run([
            sys.executable, str(workspace / "chgamerepo/tools/chgame.py"),
            "--sketch", str(game), "--board", "rev0", "build",
        ], env=env, cwd=workspace)
        if build.returncode:
            return build.returncode

    rom = game / "build/rev0/release/roguecrystals.ino.bin"
    if not rom.is_file():
        parser.error("Firmware is missing. Run again without --no-build.")
    return subprocess.call([
        str(emulator), str(rom), "--integer-scale", "--scale", "4", "--no-sd",
    ], cwd=emulator.parent)


if __name__ == "__main__":
    sys.exit(main())
