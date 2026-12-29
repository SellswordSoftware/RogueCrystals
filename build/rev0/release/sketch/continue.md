#line 1 "/home/mike/code/chgame/roguecrystals/continue.md"
# Continue Rogue Crystals

## Current build

The Crystal Lab and its shortcuts have been removed to make space for the full-resolution ending. Use a temporary debug build or starting-loadout fixture for focused combat tests. The release still supports starting a new run and replaying the last seed.

The Prism Keep exit shows the approved blue-mist art at native resolution. Run `python3 roguecrystals/art/pack-victory.py` to rebuild the lossless art data. The notes below record earlier checkpoints, including the retired Lab.

## Playable checkpoint

Run `python3 roguecrystals/emulate.py` from the workspace root. Space or X opens the starter picker. Left/Right selects Ice, Fire, or Gale. Space or X confirms and casts, and holding it repeats. Arrow keys move and set the aim, which persists while stationary. Backspace returns to the title. Z on the title replays the last seed and starter.

The Cave generates 24–28 rooms with a short main path through the Prospector’s Cache to the Guardian chamber. Each seed has one scrolling 2×2 Grand Cavern with two or more connected doors. The minimap reveals visited rooms only and draws the Grand Cavern as one solid block. The Guardian chamber has side access and a north exit that runs the descent cutscene into the Crystal Cistern. Monolith guards the north exit with telegraphed charges and a stationary three-shot volley.

The three starter cards have faceted crystal sprites. Frostbolt travels until it hits a wall or rock. Fire and Gale show clipped area attacks. The latest Rev0 build and simulator picker check passed. Earlier host checks exercised 20,000 seeds for footprint overlap, connectivity, and two-way doorway traversal. Physical hardware is still untested.

## Suggested next action

Playtest both floors through their bosses, then build the Prism Keep.

## Where to look

- [crystalplan.md](crystalplan.md) has the agreed run scope, crystal catalog and reactions, rewards, health rules, floor themes, and all 15 planned enemies.
- [Dungeon.cpp](Dungeon.cpp) owns the seeded map, room templates, movement, and doors. Keep the 2×2 cavern footprint and the Guardian’s side entrance and north exit rules.
- [Spells.cpp](Spells.cpp) owns starter timing, aim, and room-local effects. [roguecrystals.ino](roguecrystals.ino) owns input, rendering, the picker, and floor transition. Fire and Gale’s fan shapes currently live in rendering. Share their geometry with hit detection when adding combat.
- The Cistern roster includes Glassfin Ray Channel Skaters and Crown Barnacle Husks. The Sluice Ambush features a skater in the first wave and a husk in the second. Shield Sentinels, Prism Archers, and Shard Squires appear in Keep rooms and guard the Sentinel Vault alongside returning Cave enemies. Mirror Wisps and Prism Adepts appear in Keep combat rooms and the Grand Gallery. The FINAL Lab door opens the two-phase Prism Warden fight, and the Keep exit leads to the completion screen.

The workspace did not expose Git status at this checkpoint. The sketch, launcher, plan, and this handoff are saved in `roguecrystals/`.

## Combat checkpoint

All Cave rooms now use seed-based encounters from the implemented roster: Long-Ears, Sling Goblin, Scallop Wing, and Crystal Slime. The Grand Cavern spawns six to ten enemies who wake within 48 pixels or when they take damage. Spawns keep clear of the entrance used by the mage. The room locks until all enemies are gone, including both blobs from a split slime. Seed `180` in a debug build places the Grand Cavern immediately south of the entrance. Defeat the entrance goblin to reach it.

Clearing both Cache waves unlocks the chest. Press B beside it to choose from the shared active/passive pool, then hold A to take one. The Guardian uses the same reward pool. Seed `3E1E` is a convenient debug replay with the first two doors east. Ice freezes regular enemies for two seconds on the first eligible hit, and Fire consumes Freeze to cause Thermal Shock. The chest marker identifies the doorway during exploration, and B dismisses or reopens the choice.

The Crystal Lab opens with SELECT on the title. START resets it. CISTERN FOES on the west wall and KEEP FOES on the east wall each load the full regular roster with your current Lab loadout. Add future pickups and test enemy positions in `CrystalLab.h`. Arc is available on the ground directly north of the lab start and in the shared chest pool. Test Cold Arc using the paired goblins with Ice on A and Arc on B.

Flint Lance is immediately west of the Lab spawn. It adds Fracture and the Earth pairings with Ice, Fire, Arc, and Gale. Start with Ice → Flint for Shatter, then use the nearest wall for Gale → Flint.

Briar Seed is immediately east of the Lab spawn. Test Briar → Ice and Ice → Briar first, then use two nearby snared enemies to check Root Relay.

Venom Orb is southeast of the Lab spawn. Pick up the violet crystal and test with Briar for Seep, Fire for Toxic Flare, or Gale for Spore Trail.

Rime Halo is a passive Lab pickup at the cyan snowflake north of Arc. It preserves both actives and sets up Cold Arc and Cold Wake.

Static Pearl is the round yellow pickup southwest of Arc in the Lab. It upgrades Arc to a two-target Needle Arc and supplies Charge for Fire, Gale, and Flint. Both passives can be held together without using an active slot.

Seed Husk is the green-and-gold pod between Arc and Gale. Direct kills plant a snare patch, and Gale becomes Thorn Fan when the passive is owned. Thorns and reaction kills are ineligible for the patch.

Faultstone is the cracked gray pickup just west of Flint Lance. It adds one damage to close projectile hits and changes close Flint impacts into Scattershot. Secondary shards do not trigger reactions or Seed Husk.

Ember Glass is southwest of Lab spawn. Every third active cast across A and B adds a Fire payload on its first direct enemy hit. Empower an Ice shot against an already frozen enemy for Steam Lance.

Jet Shard is the pale wing east of Lab spawn. It speeds up active projectiles and changes Gale to Twin Draft. The Lab Sling Goblin can be used to test the aimed reflection.

Spore Bead is the round purple pickup below Jet Shard. Its aura sets up Toxic Flare and Spore Trail while leaving both active slots available.

The Cache and Guardian reward chests now share a seed-based pool of all seven actives and seven passives. Each chest grants one of two distinct offers. The reward screen shows a blurb and highlights the slot that would be replaced if both active slots are filled.

The Crystal Cistern now starts after the Guardian descent and preserves current health, both active spells and replacement order, all passives, and Tempo Chips. It includes the Reservoir Hall, Sluice Ambush, and Geode Brood with summoned larvae.

## Sound effects

The stock CHGame audio sequencer plays three cues. A short soft sweep plays when a spell actually fires, a lower sweep plays when the mage loses a heart, and a rising chime plays on Lab pickups and accepted chest rewards. The damage cue has highest priority, then crystals, then casts. Simultaneous A and B casts share one cue.

The Rev0 build keeps both save pages. The native Rev0 emulator produced audio for all three cues. Use the Crystal Lab to hear a pickup and repeated casts, then enter a combat room to hear the damage cue.

Cistern Echo with Grotto Taps loops on the title and starter picker using a compact, single-voice step list. Entering a run or the Lab cuts the title loop and frees the voice for combat cues. The preview and game use the same arrangement in TitleMusic.h.

The ten-cue set now includes reward navigation, direct impacts and nearby hazard bursts, shield blocks and reflections, reactions, clears, warnings, and victory. The mixer selects one request per frame and rate-limits ordinary impacts. The title theme still follows the title and starter picker and stops during gameplay.

The final north exit opens the blue-mist victory illustration. The firmware expands a 32×32 RGB444 backdrop and draws the mage, parapet highlights, and distant tower at native resolution. Both save pages remain available. The original 128×128 artwork is in `art/victory-c-blue-mist.png`.
