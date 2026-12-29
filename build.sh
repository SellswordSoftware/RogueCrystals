#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "${BASH_SOURCE[0]}")"

if [[ ! -f chgamerepo/tools/chgame.py ]]; then
    echo "Initialize CHGame with git submodule update --init --recursive." >&2
    exit 1
fi

chgame=(python3 chgamerepo/tools/chgame.py)
if [[ $# == 1 && ( $1 == rev0 || $1 == rev1 ) ]]; then
    "${chgame[@]}" --sketch roguecrystals --board "$1" build
    exit
fi
if [[ $# != 0 ]]; then
    echo "Usage: $0 [rev0|rev1]" >&2
    exit 2
fi

for board in rev0 rev1; do
    "${chgame[@]}" --sketch roguecrystals --board "$board" build
done

mkdir -p dist
package=dist/RogueCrystals.chgame
version=1.0.2
"${chgame[@]}" cart new "$package" roguecrystals --no-build --title "Rogue Crystals" \
    --version "$version" --description "A crystal-powered dungeon roguelite for CHGame."
"${chgame[@]}" cart set "$package" --game roguecrystals 'title=Rogue Crystals' "version=$version"
"${chgame[@]}" cart picture "$package" roguecrystals/art/title-chgame-preview.png --game roguecrystals
"${chgame[@]}" cart verify "$package"

for board in rev0 rev1; do
    "${chgame[@]}" cart prepare "$package" "dist/sd-$board" --device "$board"
done
