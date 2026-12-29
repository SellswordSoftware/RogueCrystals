#!/usr/bin/env bash
set -euo pipefail

if [[ $# != 1 ]]; then
    echo "Usage: $0 /path/to/chgame_emulator" >&2
    exit 2
fi
emulator=$(cd "$1" && pwd)
cd "$(dirname "${BASH_SOURCE[0]}")/.."

# This pinned emulator revision models Rev0 hardware.
./build.sh rev0
bash "$emulator/tools/make_web.sh"

site=dist/web
mkdir -p "$site"
cp "$emulator"/build_web/{CHGame_Emulator.js,CHGame_Emulator.wasm,sdcard.html,sdtools.js} "$site/"
cp "$emulator/LICENSE" "$site/emulator-license.txt"
cp roguecrystals/build/rev0/release/roguecrystals.ino.bin "$site/RogueCrystals.bin"

python3 - "$emulator/build_web/CHGame_Emulator.html" "$site/index.html" <<'PY'
from pathlib import Path
import hashlib
import sys

source, target = map(Path, sys.argv[1:])
page = source.read_text(encoding="utf-8")
rom = target.with_name("RogueCrystals.bin")
version = hashlib.sha256(rom.read_bytes()).hexdigest()[:12]

replacements = {
    "<title>CHGame Emulator</title>": "<title>Rogue Crystals</title>",
    "<strong>CHGame Emulator</strong>": "<strong>Rogue Crystals</strong>",
    "</head>": (
        "<script>{"
        "const url = new URL(location.href);"
        'if (!url.searchParams.has("rom")) {'
        f'url.searchParams.set("rom", "RogueCrystals.bin?v={version}");'
        "history.replaceState(null, '', url);"
        "}"
        "addEventListener('DOMContentLoaded', () => document.body.insertAdjacentHTML("
        """'beforeend', `<p class="keys">Powered by the """
        '<a href="https://github.com/joyrider3774/chgame_emulator">CHGame Emulator</a>'
        ' · <a href="./emulator-license.txt">MIT license</a></p>`));'
        "}</script></head>"
    ),
}
for original, replacement in replacements.items():
    if page.count(original) != 1:
        raise SystemExit(f"Unexpected emulator HTML: {original!r}")
    page = page.replace(original, replacement)
target.write_text(page, encoding="utf-8")
PY

printf '[{"file":"RogueCrystals.bin","name":"Rogue Crystals"}]\n' > "$site/games.json"
