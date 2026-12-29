# Rogue Crystals

A crystal-powered dungeon roguelite for the CHGame handheld. This repository contains the Arduino sketch, source art, and design notes. It pins the CHGame libraries and tools as a Git submodule.

## Setup

```sh
git clone --recurse-submodules https://github.com/SellswordSoftware/RogueCrystals.git
cd RogueCrystals
```

After pulling updates in an existing clone, run `git submodule update --init --recursive`.

Install Python 3.10+ and put `arduino-cli` on your PATH. Install the CHGame 0.4.1 board core if you do not already have it.

```sh
arduino-cli config add board_manager.additional_urls https://github.com/bateske/CHGame/releases/latest/download/package_chgame_index.json
arduino-cli core update-index
arduino-cli core install CHGame:ch32v@0.4.1
python3 -m venv .venv
source .venv/bin/activate
python3 -m pip install -e ./chgamerepo
```

## Build and play

- `./build.sh` builds for Rev0 and Rev1, checks both save pages on each board, and produces `dist/RogueCrystals.chgame` plus board-specific SD folders.
- `./build.sh rev0` or `./build.sh rev1` builds one firmware image in `roguecrystals/build/<board>/release/`.
- For a spare FAT32 microSD card, copy the contents of `dist/sd-rev0` or `dist/sd-rev1` to the card root. Boot the handheld, choose Rogue Crystals, and press **A**.
- For the interactive native emulator, install the emulator separately and run `python3 emulate.py --executable /path/to/CHGame_Emulator`. Add `--no-build` to reuse the Rev0 firmware.
- For the submodule's headless simulator, install a supported C++ compiler (or run `python3 -m pip install -e './chgamerepo[sim]'` for Zig). Then run `python3 chgamerepo/tools/chgame.py --sketch roguecrystals sim --free --frames 60 --png "$PWD/dist/sim"` from the repository root.

## Browser edition

[Play Rogue Crystals on GitHub Pages](https://sellswordsoftware.github.io/RogueCrystals/). Use the arrow keys to move, **X** for A, and **Z** for B.

The [Pages workflow](.github/workflows/pages.yml) builds the Rev0 firmware and a pinned Emscripten build of [joyrider3774's CHGame Emulator](https://github.com/joyrider3774/chgame_emulator) on pushes to `main`. The page loads the bundled firmware on open. For a local preview, check out the same emulator revision, activate Emscripten 6.0.4, run `tools/build-web.sh /path/to/chgame_emulator`, then serve `dist/web` with `python3 -m http.server --directory dist/web`.
