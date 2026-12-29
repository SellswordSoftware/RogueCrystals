#line 1 "/home/mike/code/chgame/roguecrystals/crystalplan.md"
# Rogue Crystals

A short, hooded mage explores a seeded dungeon one screen at a time. Combat rooms seal on first entry and open when the last enemy falls. Cleared rooms stay open. Each floor has a boss at the end of its main path, and defeating it opens the stairs. Each floor has a crystal challenge before its boss. The crystals you find change how you fight and carry forward through the run. Each new run starts with a choice of Ice (Frostbolt), Fire (Cinder), or Gale (Gale Fan).

## Jam scope

The jam scope is **three floors and three distinct bosses**, with one boss per floor. Aim for **8–12 minutes for a successful run** as a starting playtest target. Budget three required combat rooms per floor before the boss, including one crystal challenge room. Keep the boss order fixed and vary the routes, room encounters, and crystal offers by seed.

| Floor | Role in the run | Boss |
| --- | --- | --- |
| 1 | Fill the second active slot early, then give the player rooms to try both spells. | **Crystal Guardian.** Alternates a readable charge with a stationary ranged phase. |
| 2 | Offer a passive and a chance to replace the oldest active. Add enemies that reward positioning and crowd control. | **Geode Brood.** Spawns a few small shards, creating opportunities for Cold Arc and burst damage. Direct damage still works throughout. |
| 3 | Let the player use their assembled build for several rooms before the finale. | **Prism Warden.** Alternates sweeping volleys with exposed recovery windows. Every core spell can deal damage during those windows. |

Build the first floor as the playable slice. If jam time runs short, finish and tune a complete two-floor run using the Guardian and Warden. A fourth boss as an alternate for Floor 2 is a stretch goal and keeps the same run length.

For scale, *The Binding of Isaac: Rebirth* initially ends at Mom on floor 6. Mom’s Heart is on floor 8 of the standard route, and the later Chest and Dark Room routes end on floor 10. Other routes and unlocks change the count. [Mom](https://bindingofisaacrebirth.wiki.gg/wiki/Mom) · [Mom’s Heart](https://bindingofisaacrebirth.wiki.gg/wiki/Mom%27s_Heart) · [Game progression](https://bindingofisaacrebirth.wiki.gg/wiki/Game_Progression)

## Floor visuals

| Floor | Theme | Room shapes and palette |
| --- | --- | --- |
| 1 | Stone Cave | Rough gray stone walls, dark stone ground, and sparse crystal seams. Irregular rock edges frame open combat space. |
| 2 | Crystal Cistern | An old reservoir overtaken by crystals. Dark teal water sits in recessed wall channels. Worn stone walkways, cracked sluices, and large violet crystal clusters show where the cave meets the castle foundations. |
| 3 | Prism Keep | Dressed stone blocks, sharp archways, warm torchlight, and tall crystal inlays. Straight lines and regular masonry give the castle a distinct silhouette. |

Every generated floor has exactly one oversized scrolling room on a seed-selected side branch. It reserves a 2×2 block in the layout and minimap and connects to at least two neighboring rooms. Doors can use either half of each wall. Give each floor its own version.

| Floor | Oversized room |
| --- | --- |
| Stone Cave | Grand Cavern with crystal-studded boulders. |
| Crystal Cistern | Reservoir Hall with long recessed water channels. |
| Prism Keep | Grand Gallery with stone columns and tall crystal inlays. |

The cistern starts with rough stone at the entry and introduces arches and laid masonry at the exit. The Geode Brood nests in crystal clusters around a drained basin. Keep the pool and channel tiles along the edges, visually quiet and outside combat space. Reserve bright flashes and saturated accents for spells, pickups, and enemy tells on the 128×128 display. The cistern uses the same door and walkable-floor rules as the cave.

## Controls and loadout

- The D-pad moves the mage and sets the aim to the movement direction. When movement input stops, the mage keeps facing and casting in the last movement direction. Start with cardinal aim and test diagonal aim on hardware.
- A and B each cast the assigned active spell independently. Hold either or both to repeat at each spell’s current casting speed. Equip the chosen starter on A and leave B empty. If both casts are ready on the same tick, start A first. Reactions follow impact order.
- Item effects can modify casting speed for a specific spell or both slots. Each successful cast starts its own cooldown using the spell’s base interval and its current cast-speed modifiers. Apply any later modifier change when starting the next cooldown. For example, +25% casting speed changes a 1.0 s interval to 0.8 s.
- An active pickup fills an empty button, then replaces the oldest equipped active in place. With Frostbolt on A and Cinder on B, taking Arc puts Arc on A and leaves Cinder on B. Cinder is now oldest. Passives leave the order alone.
- After the encounter, press B beside the reward chest. Highlight either choice to see its effect and where it goes in the loadout. Hold A to take it or press B to defer. A chest can be claimed once.
- Every active crystal pickup adds 10% of base direct spell damage to both slots for the rest of the run. Bonuses add together and survive replacements and floor transitions. Track fractional bonus damage across landed direct hits so low-damage spells benefit too. The starting spell and passive pickups do not add power.
- Every distinct passive can be kept for the run. Filter owned passives and equipped actives out of reward rolls. A previously replaced active can reappear.
- Show both spell glyphs, cooldowns, and an oldest-slot marker on the 128×128 screen. Give status effects distinct silhouettes as well as colors, such as a snowflake for Chill and a solid ice outline for Frozen. Give triggered reactions a brief visual signature at the point of impact.

## Crystal catalog

Numbers are first playtest values. Specialization gives each crystal a job even when the player never finds its ideal partner.

| Crystal | Element | Type | Standalone effect | Timing or limit | First pool |
| --- | --- | --- | --- | --- | --- |
| Frostbolt | Frost | Active | Straight shard. One hit freezes a regular enemy outside its brief freeze immunity. | 0.45 s cooldown. Chill slows movement by 30% for 2 s. Freeze lasts 2 s. | Yes, starter |
| Cinder | Fire | Active | Forward cone that applies Burn. Good against crowds at close range. | 0.85 s cooldown. Burn ticks once per second for 3 s. | Yes, starter |
| Arc | Lightning | Active | Straight spark that applies Charged to its first target. Short cooldown rewards repeated line-ups. Cold Arc jumps from a chilled or frozen enemy to a nearby target. | 0.35 s cooldown. Charged lasts 2 s. | Yes |
| Briar Seed | Nature | Active | Seed deals one damage on direct impact, then plants a patch at the impact or end of its flight. | 1.2 s cooldown. One patch for 3 s. Each enemy touched is snared once per patch for 2 s and moves at one-quarter speed. Bosses keep their reduced slow. | Yes |
| Flint Lance | Earth | Active | Heavy stone spike that Fractures its first target and pushes light enemies. | 1.0 s cooldown. Fracture lasts 2 s. Bosses take damage and keep their position. | Yes |
| Gale Fan | Wind | Active | Wide, low-damage fan that pushes light enemies away from the mage. | 0.65 s cooldown. Each target hit once per cast. | Yes, starter |
| Venom Orb | Poison | Active | Slow orb deals one damage and poisons the first enemy struck. | 0.75 s cooldown. Venom deals one damage per second for 4 s, and refreshes preserve the next tick. | Yes |
| Rime Halo | Frost | Passive aura | Pulses around the mage to Chill nearby enemies with line of sight. | Every 2 s within 29 px. Each Chill lasts 2 s. Uses a passive slot and never replaces an active spell. | Yes |
| Ember Glass | Fire | Passive modifier | Every third successful active cast carries a Fire payload on its first direct hit, applying Burn and enabling Fire reactions. | Count across both buttons. A missed cast spends the payload. Primary reactions take priority. | Yes |
| Static Pearl | Lightning | Passive aura | Deals one damage and Charges the nearest enemy within 38 px and line of sight. | One enemy per pulse. Waits 2.5 s after firing. | Yes |
| Seed Husk | Nature | Passive on kill | A direct active kill plants a small Snare patch at the enemy's position. | 3 s internal cooldown. One patch for 1.5 s. | Yes |
| Faultstone | Earth | Passive modifier | Direct active projectile hits gain one damage within their first 24 px of travel. | Once per target per cast. The bonus does not apply to cones, secondary shards, or reaction damage. | Yes |
| Jet Shard | Wind | Passive modifier | Moves active projectiles 20% faster. They expire at the same distance. | Always on. Applies to projectile spells. | Yes |
| Spore Bead | Poison | Passive aura | Poisons nearby enemies within 32 px and line of sight. | Pulses when at least one enemy is in range, then waits 3 s. Refreshes Venom without delaying its next tick. | Yes |

## Element interaction matrix

Read across from the **incoming hit** to the **status already on the enemy**. The order matters. Fire hitting Frozen makes a burst. Frost hitting Burn spends the remaining Burn to make cover. A dash leaves both spells behaving normally. **Thermal Shock**, **Cold Arc**, **Ice Ram**, **Fan the Flames**, **Flashover**, **Spark Mine**, and **Storm Carry** are playable, along with Flint Lance’s **Shatter**, **Ice Splinters**, **Fault Line**, **Kiln**, **Grounding**, **Wall Slam**, and **Grit Blast**. Briar Seed also enables **Deep Freeze**, **Thaw Bloom**, **Brushfire**, **Root Relay**, **Root Through Stone**, and **Uproot**. Venom Orb enables **Seep**, **Toxic Flare**, and **Spore Trail**. The remaining reactions and recipes are proposals.

Earth and Wind have setup states. A direct Earth hit **Fractures** its target for 2 s, shown by a crack. An enemy moved by Gale or another knockback is **Displaced** for 0.6 s, shown by a short motion streak. An enemy that hits a wall immediately and never moves does not get Displaced. Bosses can be Fractured but cannot be Displaced. A recipe can change the cast itself, while a projectile interaction can happen without hitting an enemy.

| Incoming hit | Chill / Frozen | Burn | Charged | Snare | Fractured | Displaced | Venom |
| --- | --- | --- | --- | --- | --- | --- | --- |
| Frost | Freeze or Chill | Quench | — | Deep Freeze | Ice Splinters | — | — |
| Fire | **Thermal Shock**, Frozen only | Refresh | Spark Mine | Brushfire | — | — | Toxic Flare |
| Lightning | **Cold Arc** | Flashover | Refresh | Root Relay | Fault Line | — | — |
| Nature | Thaw Bloom, Frozen only | — | — | Refresh | Root Through Stone | — | — |
| Earth | Shatter, Frozen only | Kiln | Grounding | — | Refresh | Wall Slam | — |
| Wind | Ice Ram if Frozen, Cold Wake if Halo-Chilled | Fan the Flames | Storm Carry | Uproot | Grit Blast | — | Spore Trail |
| Poison | — | — | — | Seep | — | — | Refresh |

| Reaction | What the player does | Result and limit |
| --- | --- | --- |
| **Thermal Shock** | Freeze an enemy, then hit it with Fire while others are close. | Spend Frozen for one burst around the target. Nearby enemies each take burst damage once. |
| **Cold Arc** | Hit a Chilled or Frozen enemy with Arc when another enemy is nearby. | Jump once to the closest other enemy within 36 px and line of sight. Spend frost only if the jump finds a target. |
| Quench | Hit a Burning enemy with Frost before a ranged volley reaches you. | Spend Burn for a brief steam cloud that intercepts one ordinary hostile projectile. Frost still applies its base effect. |
| Deep Freeze | Frost an enemy already held by a Snare. | Spend Snare to extend a successful freeze by 0.5 s. Freeze immunity still applies. |
| Ice Splinters | Hit a Fractured enemy with Frostbolt while lining up another foe behind it. | Spend Fractured to send two short shards past the first target. The shards deal damage only. |
| Spark Mine | Charge a target, then use Fire where enemies are coming through. | Spend Charged to leave a delayed spark at the hit position. It flashes before bursting once. |
| Brushfire | Set Fire to a Snared enemy in a busy lane. | Spend Snare for a short-lived damaging ring fixed at the hit position. |
| Toxic Flare | Hit a poisoned group with Fire when several enemies share the cone. | Spend Venom on one qualifying target per cast to release a wider, low-damage puff. The puff does not poison. |
| Flashover | Use Arc to cash out Burn on a target about to escape your range. | Turn up to two remaining Burn ticks into immediate damage and end that Burn. |
| Root Relay | Arc a Snared enemy while another Snared enemy is nearby. | Spend the first Snare to jump once to the other Snared enemy. If the pair breaks, both keep their Snare. |
| Fault Line | Arc a Fractured enemy while another enemy stands farther along the shot line. | Spend Fractured to send one small spark straight through the impact along the cast direction. |
| Thaw Bloom | Land Nature on a Frozen enemy at a chokepoint. | Spend Frozen to widen the Snare patch from 14 px to 24 px. The patch can catch other enemies but deals no reaction damage. |
| Root Through Stone | Follow Earth with Nature to pin a heavy target. | Spend Fractured to extend the incoming Snare by 0.5 s. Respect the usual boss slow cap. |
| Shatter | Use Earth to finish a Frozen target with a heavy hit. | Spend Frozen for single-target bonus damage. Thermal Shock is still the crowd option. |
| Kiln | Strike a Burning enemy with Earth while another enemy is approaching from behind it. | Spend Burn to leave a short-lived hot tile at the hit position. Each enemy takes damage from that tile once. |
| Grounding | Hit a Charged enemy with Earth. | Spend Charged with no bonus. Keep this weak pairing as part of the tradeoff when replacing an active. |
| Wall Slam | Push a light enemy with Gale, then hit it with Earth while it is still near a wall. | If Earth’s push hits a wall or solid obstacle, spend Displaced for bonus impact damage. Give ordinary open-space knockback if there is no collision. |
| Ice Ram | Push a Frozen enemy into another enemy or a wall. | The frozen body slides with the push. Its first collision ends Frozen and damages the slider and any enemy it hit. No collision leaves the remaining Freeze in place. |
| Fan the Flames | Blow a Burning enemy toward an unburned group. | Copy its remaining Burn to one nearby enemy in Gale’s forward direction. Keep the original Burn and use the longer duration on the recipient. |
| Storm Carry | Push a Charged enemy so it lands near another enemy. | Spend Charged at the end of the push to arc once to the nearest other enemy. No push or no target preserves Charged. |
| Uproot | Use Wind on an enemy trapped in a Nature patch. | Spend Snare to allow the push and scatter a small Snare patch at the landing point. One relocation per cast. |
| Grit Blast | Follow a heavy Earth hit with Wind when several enemies line up. | Spend Fractured to eject a short cone of grit from the target in Gale’s direction. One grit cone per cast. |
| Cold Wake | Use Gale on an enemy Chilled by Rime Halo. | Push up to 40 px and spend Halo Chill only if the enemy moves. Bosses stay in place. |
| Spore Trail | Push a poisoned enemy across a busy lane. | Spend Venom only if the enemy moves. Mark the shove path with a brief damaging trail that does not apply Venom. |
| Seep | Poison an enemy already standing in a Snare patch. | Extend Venom by one tick while leaving Snare in place. Refreshing the poison cannot keep adding ticks. |

### Combined attacks and room interactions

Recipes stay active while their ingredients are equipped or owned. Teach each recipe with its changed silhouette and show its name on the pickup preview.

| Recipe or interaction | Requirement | What changes |
| --- | --- | --- |
| Steam Lance | Frostbolt equipped and Ember Glass owned | Playable. An empowered Frostbolt can trigger Thermal Shock at range if the target was already Frozen. A Freeze applied by that same hit cannot trigger the burst. |
| Needle Arc | Arc equipped and Static Pearl owned | Playable. Pierce and Charge up to two targets. Cold Arc and other jumps look for a target outside the direct hits. Base interval is 0.5 s. |
| Thorn Fan | Gale Fan equipped and Seed Husk owned | Playable. Gale throws three short thorns inside its fan. Limit each enemy to one cone hit and one thorn hit per cast. Thorns cannot trigger reactions or Seed Husk kills. |
| Twin Draft | Gale Fan equipped and Jet Shard owned | Playable. A narrower gust reaches 55 px and pushes light enemies up to 45 px. It redirects hostile projectiles along the aim line. Keep one push per target. Seed Husk still adds thorns inside the narrower fan. |
| Scattershot | Flint Lance equipped and Faultstone owned | Playable. A close Flint hit sends two stone shards about 23 px past the impact. Each deals one damage and stops at solid rock or its first eligible target. The primary target cannot be hit by its own shards, and shard hits do not Fracture or start reactions. |
| Projectile reflection | Gale intersects a hostile projectile | Playable. Reverse the shot along its incoming line. It changes to teal, deals damage if it reaches the shooter, and cannot hit the mage. |

### Playtest order

1. **Ice Ram.** Use Ice and Gale in the Lab. The left-side goblin gives a nearby wall test. Use the center goblins for a collision with another enemy, and the open floor for a shove that leaves Freeze intact.
2. **Fan the Flames.** Burn one enemy, push it toward the group, and look for an orange hop to the recipient. The original keeps its Burn.
3. **Flashover** and **Spark Mine.** Try Fire then Arc for immediate damage, then reset and reverse the cast order for a blinking mine. A mine explodes after 0.5 s, dealing two damage within 20 px and line of sight. Up to three mines can wait per Fire slot.
4. **Storm Carry.** Charge a target with Arc and shove it closer to another enemy with Gale. The jump comes from the landing point. Try the same shove when there is no eligible neighbor and verify Charged stays on the target.
5. Use **Rime Halo** for Cold Arc or Cold Wake without spending an active slot. Its Chill does not supply Frozen for Thermal Shock or Ice Ram. Try the Earth, Nature, and Poison proposals as their sources become playable.

## Resolution rules

1. Check each direct impact against the statuses that were present before that impact. Apply the base hit, then its reaction. Establish new statuses on survivors afterward. A spell with an extra Fire payload cannot freeze and react to that same new freeze.
2. Allow at most one reaction per target per cast. The attack’s primary element gets first priority, then any payload. Within an element, use the published matrix column order. A reaction that requires a target, movement, or collision only spends a status once that condition is met.
3. Periodic damage, bonus shards, reaction damage, and reflected shots do not start another reaction or trigger direct-kill passives. Explicit status copies and patches can set up a later direct hit. When a recipe hits several enemies directly, each can still react subject to the recipe’s limits.
4. Refresh durations rather than stacking identical effects. A target that thaws or spends Frozen gets 1 s of freeze immunity, during which Frost can still Chill it. Bosses cannot be frozen or shoved. Cold Arc can still jump off a Chilled boss if an add is nearby.
5. Use fixed pools for patches, mines, and trails. A reaction that needs a new room effect should preserve its setup if the slot is unavailable. Give each temporary effect a brief visible tell, with different shapes for a delayed burst, a slow patch, and a shove collision.

## Reward pacing and room flow

Generate a short connected main path from entrance to boss using a seeded grid, then grow optional branches. Assign combat from small authored spawn patterns so doorways stay clear and ranged and melee enemies can pressure different spell shapes. Put the challenge on the main path as one of the three combat rooms and place the boss at the far end. Clearing the challenge opens its doors and reveals a choice of two crystals. The player can leave either offer behind.

| Floor | Challenge | Crystal reward |
| --- | --- | --- |
| 1 · Stone Cave | **Prospector’s Cache.** Two Club Goblins guard the first wave. A Sling Goblin and a Cave Bat arrive for the second. | Take one of two seeded crystal offers from the shared active and passive pool. |
| 2 · Crystal Cistern | **Sluice Ambush.** Enemies emerge from two marked inlets on opposite sides of the drained walkway. Bring in the second group while a few enemies from the first are still alive, with a cap on simultaneous spawns. | Offer a passive that works with the current loadout and an active that would replace the oldest slot. The fight rewards lining up attacks and using area damage. |
| 3 · Prism Keep | **Sentinel Vault.** One shielded melee enemy and a ranged guard defend the vault. The sentinel drops its guard after a telegraphed lunge, leaving time to land a combo. | Show one item that enables a reaction or recipe with the current build when eligible. Draw the other from the general pool. Give the player at least one ordinary combat room after this reward to try the pickup before the Warden. |

The five pre-finale crystal choices are Cave challenge → Guardian → Cistern challenge → Geode Brood → Keep challenge. The Prism Warden ends the run. On the Cave and Cistern floors, both challenge and boss chests each draw two distinct choices from the same pool of seven actives and seven passives. Exclude equipped actives and owned passives. Each chest uses the run seed and room index, so deferring and reopening with the same loadout preserves the choices. If only one eligible crystal remains, offer it. Later floors can build on the same pool.

Use the first floor boss to test whether close-range, ranged, and passive-heavy builds can all win. A crystal guardian that alternates a telegraphed charge with a stationary ranged phase gives both Frostbolt and Cinder a clear opportunity. A later floor can remix room patterns and introduce a new boss pattern while preserving the loadout.

*The Binding of Isaac: Rebirth* uses generated runs and treasures that change what the player can do. Here, a piercing ray or an aura that frees an active slot should change how the player approaches a room as much as it changes damage. *Hades* uses prerequisites for bespoke Duo Boons. Use that idea for a small list of legible spell recipes, with ordinary reactions available directly from the crystals in play. [Rebirth on Steam](https://store.steampowered.com/app/250900/The_Binding_of_Isaac_Rebirth/) · [Hades Duo Boons](https://hades.wiki.gg/wiki/Hades%3ADuo_Boon)

## Combat interfaces

**Combat module with a room view.** The room calls `pickUp(crystal)`, `step(input, roomView)`, and `loadout()`. On a Fire hit, the combat step consumes Frozen in the supplied enemy view and returns a visual burst cue. The module owns cooldowns and reaction order. The room owns map, collision queries, and progression. Extra sources of elemental hits need an explicit way into the step.

**Declarative event interface.** The caller dispatches cast, hit, and tick events. Item definitions specify a trigger, target, condition, and effect. A Fire hit event matches the Frozen condition and emits bounded bonus damage. The resolver owns effect order and limits. That gives designers reusable rules but makes callers responsible for submitting every event at the right time.

**Entire room simulation per frame.** Call `beginRoom(spec, loadout, seed)`, then feed controller input to `stepRoom(input)`. The result carries the HUD view, pickup prompt, and door state. A Fire cast can kill the last frozen enemy and open the door in the same frame. This supports deterministic input replay with minimal work at the board entry point. It couples crystal tests to room movement and lifecycle.

Use the combat module with a room view and author crystals, reactions, and recipes as static tables behind it. The room loop gets one resolution path and item authors get reusable rules without needing to coordinate event ordering. Keeping the map and room lifecycle outside combat also lets a small encounter reproduce a reaction in isolation.

## Health and floor transitions

- Start with three hearts. A hit grants brief invulnerability. Destructible scenery can roll a chicken leg when broken. Give it a low drop chance and restore one heart when collected, up to full health.
- Restore one heart when a floor boss is defeated. Keep health and crystal inventory between floors. Clear room-local hazards and projectiles when leaving. Cleared rooms stay cleared on return.
- Every boss room has its exit on the north wall and its entrance on the east or west wall. The generator can attach a boss room only to the left or right of its predecessor. Reserve the north doorway for progression outside the current floor's room graph.
- Defeating the boss opens the north exit. Taking it plays a brief transition cutscene and starts the next floor. The final north exit leads to the ending.

## Planned enemy roster

Keep all five enemy types per floor. The Cave prototype currently includes the Club Goblin, Sling Goblin, Cave Bat, and Crystal Slime.

| Floor | Enemy | Combat behavior |
| --- | --- | --- |
| Stone Cave | Club Goblin | Walks toward the mage with the club lowered, raises it to telegraph the swing, and follows through on impact. |
| Stone Cave | Cave Bat | Hovers briefly, then swoops in a straight line. Clusters offer easy area attack setups. |
| Stone Cave | Sling Goblin | Holds its distance and telegraphs a single shot. |
| Stone Cave | Pebbleback Beetle | Takes reduced damage from the front and exposes its rear after a short charge. |
| Stone Cave | Crystal Slime | Crawls slowly and splits once into two weaker blobs. |
| Crystal Cistern | Silt Crawler | Surfaces beside a marked inlet and lunges down a lane. |
| Crystal Cistern | Brine Spitter | Sends a slow, three-shot fan across the walkway. |
| Crystal Cistern | Channel Skater | Glides sideways before dashing across the mage’s path. |
| Crystal Cistern | Barnacle Husk | Anchors in place and spits a slow shot that leaves a short-lived hazard. |
| Crystal Cistern | Crystal Larva | Approaches in a swarm. Can double as the Geode Brood’s summoned enemy. |
| Prism Keep | Shield Sentinel | Guards the front and exposes itself after a telegraphed lunge. |
| Prism Keep | Prism Archer | Shows a thin aim line before releasing a fast bolt. |
| Prism Keep | Shard Squire | Advances in short steps and commits to a broad, close-range swing. |
| Prism Keep | Mirror Wisp | Blinks to a marked location and fires along a fixed line after reappearing. |
| Prism Keep | Prism Adept | Places a visible rune that bursts after a short delay. |

## First playable build and balance checks

Start with four actives and four passives. Play one generated cave floor with the cache challenge and Crystal Guardian, then verify the floor transition carries health, active slot ages, and all passives. Then add elemental entries one at a time. For each crystal, record its standalone job, trigger, eligible targets, cooldown, visual cue, and a strong or weak pairing. For each reaction, record setup, direction, consumption, effect budget, and a test case before tuning damage.

Use fixed-size enemy, projectile, patch, and effect pools with measured headroom for CHGame's 20 KB RAM. If a projectile pool is full, defer the cast without spending its cooldown. Drop cosmetic particles first. Store crystal definitions in flash where the board build permits it. Keep the combat step deterministic for replay in the emulator, as the local Flipblade example does for its game logic. [CHGame board specs](../chgamerepo/README.md) · [Flipblade developer notes](../flipblade/README.md)

- Any of the three starters alone can clear every required encounter. One hit freezes an eligible normal enemy, and Cinder consumes that freeze for one burst.
- Check both orders for Fire and Frost once Quench is enabled. Thermal Shock needs an actual freeze. Test Chill alone, a lone boss, and a packed room.
- Rime Halo can provide the frost setup after Frostbolt is replaced. Arc with Static Pearl visibly changes attack shape and can still clear a room with no other active.
- Collect a third active and more than two passives. Verify the preview matches the overwritten slot and the other button stays put. Verify held fire never accepts a reward.
- Replay the same seed and inputs to confirm reward rolls, simultaneous hits, and reaction outcomes repeat. Check a crowded room on hardware for readability and frame time.

## Cave generation prototype

From the workspace root, run `python3 roguecrystals/emulate.py` to build and launch the native emulator. Add `--no-build` to replay the existing binary.

Open `roguecrystals.ino` as a CHGame sketch. Press A on the title to open the starter picker. Use Left/Right to choose Ice, Fire, or Gale, then press A to start a Cave using the elapsed microseconds and title frame count. B backs out of the picker. Move with the D-pad and walk into a marked doorway to change rooms. SELECT returns to the title. B on the title or completion screen repeats the last seed and starter. The seed appears in hex on the room HUD. In a CHGame debug build, the serial command `G <hex seed>` starts a specific seed.

Each layout has 24–28 rooms. The direct route still has an entrance, three combat room slots including the cache, and a Guardian room. The remaining rooms form optional branches using several room templates. The minimap reveals a room when the mage enters it and draws links only between discovered rooms. The generator chooses room templates with different dimensions and rock placement, then connects them with reciprocal doors. The Cave prototype lets you hold A to cast the chosen starter. The Prospector’s Cache has a marked doorway and a locked chest. Defeat two Club Goblins, then a Sling Goblin and a Cave Bat. The doors stay shut during the pause between waves. After the second wave, press B beside the chest to see two crystal options. Hold A to take one or press B to leave the choice for later. The Guardian reveals a second chest on defeat. The north exit remains available whether or not the chest is claimed. Both active slots fire independently and receive Tempo Chip bonuses. Ice fires a straight bolt, Fire projects a short cone, and Gale sends a wider gust. The attacks stop at walls and rocks. Every room now rolls an encounter from the implemented Cave roster, including the entrance and the Guardian chamber. The Guardian chamber contains the Crystal Guardian instead of a random encounter. Regular rooms contain one to three enemies, with one at the entrance. The Grand Cavern contains six to ten enemies who become alert when the mage comes within 48 pixels or they take damage. Rosters repeat by seed and room. Positions also account for the entry point to give the player time to react. Defeating a slime creates two weaker blobs, and the room stays locked until all enemies are gone. The Guardian chamber’s north exit plays the descent, then generates the Crystal Cistern from the run seed.

Every Cave seed contains one Grand Cavern on a seed-selected side branch. It occupies four minimap cells and uses world-space doors aligned with the neighboring room cells on a 224×176 floor. The camera follows the mage on both axes and stops at the room edges.

### Breakable scenery

Some ordinary side rooms contain two to four pots and crates. All three starter spells can break them. Each prop has a seeded 8% chance to drop a chicken leg and a 5% chance to drop a Tempo Chip. Broken props and uncollected drops persist when backtracking. Walk over a chicken leg to restore one heart if injured. Walk over a Tempo Chip to gain 10% casting speed for the run, with up to three chips stacking additively. The modifier applies to both slots on their next cast. The Cave’s stone pillars and boulders remain solid scenery.

### Crystal Guardian

The Cave boss uses the Monolith sprite. It telegraphs a straight charge, pauses to recover, then aims and fires three crystal shots in succession from a stationary position. Ice can slow the charge. Gale can reflect the Guardian’s crystal shots along their incoming path. Reflected shots turn teal and deal two damage if they hit the boss. The boss resists forced movement and freezing.

## Crystal Lab

Five labeled doors along the south wall lead to the Keep entrance, the Crystal Guardian fight, the Cistern entrance, the Geode Brood fight, and the Keep boss chamber, from left to right. Each uses seed zero and carries your current Lab health, active spells, passives, and any Tempo upgrades. START returns to a fresh Lab from any test encounter. Lab shortcuts do not replace the last normal run seed. The west-wall CISTERN FOES and east-wall KEEP FOES doors open standalone combat rooms with one of every regular enemy from that floor. Use START to reset the Lab or SELECT to return to the title.

From the title, press SELECT (Backspace or Right Shift in the emulator). The lab starts with Ice on A, seven crystal pickups visible as you explore, and a repeatable enemy setup on the Grand Cavern template. Walk near a crystal and press A to take it. The first pickup goes to B, and later pickups replace the oldest active in place. START (Enter) resets the room, items, health, and loadout. SELECT returns to the title. Lab sessions keep the last normal Cave seed available for replay.

To develop a crystal, add its combat parameters and behavior in [Spells.h](Spells.h) and [Spells.cpp](Spells.cpp), give it a HUD color and a visible cast, then place it in [CrystalLab.h](CrystalLab.h). Use the lab enemy table to set up an isolated target and a group for the combination. Check the base spell, the setup followed by the reaction, the reverse cast order, targets on the far side of a wall, and replacement of an active slot. The main-game pool includes every active and passive in the implemented catalog. Add a short description for new crystals so their purpose is clear on the reward screen.

Arc is a fast, single-target lightning bolt. Hitting a chilled or frozen enemy makes the bolt jump to the nearest other enemy within 36 pixels and line of sight. The jump deals one damage and consumes the frost status on the original target. It preserves the frost status when there is no valid target. The two goblins near the middle of the lab are spaced for this test.

Flint Lance is the gray crystal immediately west of the Lab spawn. It deals three damage, shoves light enemies up to 12 px, and Fractures the target. Try Ice then Flint for Shatter, Fire then Flint to leave a hot tile for 0.9 s, or Gale then Flint near a wall for Wall Slam. In the other direction, Flint sets up Ice Splinters, Fault Line, and Grit Blast if there are enemies beyond the target. Arc then Flint spends Charged without a damage bonus.

Briar Seed is the green pickup to the right of the Lab spawn. Start with Briar then Ice for a 2.5 s freeze, or use Ice first for an enlarged patch. Fire burns a patch for chip damage, Arc jumps between two snared enemies, Flint lets Briar extend its slow, and Gale moves a snare to its landing point. Venom Orb on a snared enemy triggers Seep.

Venom Orb is the violet Lab pickup southeast of spawn. Seep adds a fifth poison tick while preserving Snare. Fire spends Venom on up to one enemy per cast for a 26 px fume burst that deals two damage and stops at scenery. Gale spends Venom only if the target moves, leaving a one-second trail that can damage each enemy once. The fume burst and trail do not spread poison.

Rime Halo is the cyan snowflake just north of Arc in the Lab. Pick it up while both active slots are equipped to check the passive inventory. It pulses immediately, then every two seconds. Wait for a snowflake marker on a goblin before using Arc for Cold Arc or Gale for Cold Wake.

Static Pearl is the round yellow pickup southwest of Arc in the Lab. It fits in the passive inventory beside Rime Halo. With Arc equipped, the HUD shows ARC+ for Needle Arc. Line up two enemies for the piercing shot, or let Pearl charge a target and follow with Fire for Spark Mine, Gale for Storm Carry, or Flint for Grounding. Rime Halo’s Chill and Briar’s Snare still set up Needle Arc’s Cold Arc and Root Relay.

Seed Husk is the green-and-gold pod between Arc and Gale in the Lab. A direct active kill plants a 1.5-second patch at the kill, with a three-second cooldown. It inherits the standard two-second Snare, which sets up Deep Freeze, Brushfire, Root Relay, Uproot, or Seep. With Gale equipped, the HUD shows GALE+ for Thorn Fan. Each thorn can hit one enemy for one damage up to 24 px away, and no enemy can take more than one thorn hit per cast.

Faultstone is the cracked gray pickup west of Flint Lance in the Crystal Lab. It does not take an active slot. With Flint equipped, the HUD shows FLNT+ for Scattershot. Stand within 24 px of an aligned target and aim so the two shards can hit enemies behind it. Close Needle Arc hits also benefit individually. Flint’s Shatter and Wall Slam can still occur on the original hit.

Ember Glass is the orange glass pickup southwest of spawn in the Crystal Lab. Equip it without replacing either active. Two casts light the charge meter gold, then the next cast carries Fire on its first enemy hit. Use pre-existing Charged, Snare, or Venom to trigger Spark Mine, Brushfire, or Toxic Flare with a non-Fire spell. New statuses from that same hit cannot trigger its extra Fire reaction.

Jet Shard is the pale wing-shaped pickup east of the Lab spawn. Wind becomes Twin Draft when combined with Gale. It reaches 55 px instead of 37 px and pushes light enemies up to 45 px instead of 30 px. Aim into a hostile projectile to send it along the gust’s line. Cold Wake adds 10 px of shove when it triggers, and Ice Ram, Storm Carry, and Spore Trail use the new push distance. Ice, Arc, Flint, Briar, and Venom fly 20% faster with the same range.

Spore Bead is the round purple pickup southeast of the Lab spawn, below Jet Shard. It poisons several enemies at once without using an active slot. Use Fire after the pulse to trigger Toxic Flare, or Gale to leave a Spore Trail if the target moves. The pulse can refresh a longer Seep application without shortening it.

## Crystal Cistern prototype

The Guardian’s north exit starts a new floor after the descent. The Cistern uses a separate deterministic layout from the same run seed and has one 2×2 Reservoir Hall. Teal water channels, masonry, and crystal banks distinguish it from the Cave. Entering the Cistern preserves current hearts, active spells and their pickup order, passives, and Tempo Chips. Room discovery, cleared encounters, reward claims, breakables, and room-local effects start fresh.

The Cistern roster uses Silt Crawlers, Brine Spitters, Crystal Larvae, Glassfin Ray Channel Skaters, and Crown Barnacle Husks. The Sluice Ambush opens with a crawler and a skater, then follows with a spitter and a husk. The husk stays rooted and leaves a short-lived damage puddle wherever its slow glob lands. Gale can reflect the glob. The skater glides sideways, marks its dash lane, and commits to that direction once it launches. Geode Brood fires from the drained basin and hatches up to three pairs of larvae. Any living larvae crumble when it falls. The challenge and boss chests use the shared crystal pool. The boss restores one heart and opens the north exit to the Prism Keep.

### Optional enemy animation polish

The Club Goblin uses three attack poses in-game. If time allows, give other enemies similarly readable windups and releases.

| Enemy | Three poses |
| --- | --- |
| Cave Bat | Hover, pull wings back, tuck wings into the swoop. |
| Silt Crawler | Crawl, crouch, stretch forward into the lunge. |
| Crystal Guardian | Stand, brace, lean into the charge. |
| Sling Goblin | Relax the sling, pull back the band, release the shot. |


## Prism Keep prototype

The Geode Brood’s north exit leads to the Prism Keep after the descent. The Keep derives a distinct layout from the run seed and includes one scrolling 2×2 Grand Gallery. Dressed stone, torch sconces, violet inlays, and arched north doors distinguish it from the Cistern. Health, both active slots and their replacement order, passives, and Tempo Chips carry over.

The Sentinel Vault uses the existing two-wave cache and crystal reward flow. Shield Sentinels appear in ordinary Keep rooms, the Grand Gallery, and the two-wave Sentinel Vault alongside returning Cave enemies. The Tower Helm Sentinel blocks frontal bolts, sprays, and thorns. Its shield flashes on a block and dims during the recovery after a telegraphed lunge. Flanking and area damage can reach it while it guards. The Shard Stringer Prism Archer backs away at close range and locks a thin aim line before firing a fast, Gale-reflectable bolt. An archer guards the first wave of the Vault alongside a Sentinel. The second wave pairs a Sentinel with a Geode Maul Shard Squire. The Squire advances in short steps, raises its hammer, then sweeps the area in front of it before recovering. Mirror Wisps appear in Keep encounters and mark their blink destination before the shards reform. After reappearing, a Wisp locks its aim and launches one reflectable bolt. The Runekeeper Prism Adept marks the mage’s current position with a diamond rune. The outline brightens before a single burst and the marked position stays fixed.

### Prism Warden

The Crowned Bulwark opens with telegraphed rushes and uses a short-range sweep when the mage is close. Both attacks leave a recovery window. Defeating him summons the Prism Hierophant while keeping the room locked.

The Hierophant opens with an aimed five-bolt fan and cycles through a rotated ring with an aimed bolt, a longer recovery, and a regular ring. Its bolts pass through the throne room columns. Both forms and the other bosses deal contact damage while active. The mage can move through gaps or reflect bolts back with Gale. Defeating the Hierophant clears the remaining shots and opens the north exit. Test both phases through the FINAL door in the Crystal Lab.

## Sound effects plan

Use the stock CHGame sequencer and its single audible voice. The initial cast, hurt, and crystal cues passed a device playtest. The full cue set below is implemented and ready for hardware playtesting.

### Event inventory

- **Menus and crystals.** Open the starter picker, move between cards, confirm a starter, open a reward chest, browse offers, back out, accept an active or passive, take a Lab crystal, pick up a chicken leg, pick up a Tempo Chip, reset the Lab.
- **Mage combat.** Attempt to cast, successfully fire A or B, fire both on the same tick, land a bolt or cone, hit multiple targets, apply a status, trigger a combo, reflect a projectile, get blocked by a shield, break a pot or crate, lose a heart, take a lethal hit.
- **Enemy combat.** Aggro, wind up a swing or dash, aim a projectile, launch it, mark a Wisp destination, mark an Adept rune, warn of a boss volley, land a glob, spawn or detonate a hazard, take a hit, die, split or summon adds, and start the Warden's second phase.
- **Room and run progression.** Enter or leave a room, seal or unlock doors, start the next cache wave, unlock a reward chest, defeat a boss, restore a post-boss heart, take the stairs, win the run, lose the run.

### Shared cue families

Priorities are for the complete cue set. Higher numbers take the speaker first.

| Cue | Priority | Shared events and sound | Status |
| --- | --- | --- | --- |
| Menu tick | 0 | Reward chest open, move between reward cards, and back out. One dry, soft tick. The title and starter picker use the single voice for music. | In game |
| Cast | 1 | Any successful active cast on A or B. One soft rising chirp, including when both fire together. | In game |
| Impact | 1 | Direct spell hit, pot or crate break, or a nearby Husk puddle landing or Adept rune burst. One short low click. | In game |
| Crystal | 2 | Accepted active or passive reward, Lab crystal, chicken leg, or Tempo Chip. Reuse the rising pickup chime. | In game |
| Clack | 2 | Sentinel block or Gale reflection. One sharp metallic click. Both use the same pitch. | In game |
| Reaction | 2 | A combo that resolves into a burst, jump, or other distinct payoff. One quick two-tone sparkle shared by all elements. | In game |
| Clear | 2 | Room clear, cache chest unlock, boss exit unlock, or descent. One short rising cue. Where several events coincide, play it once. | In game |
| Warning | 3 | Selected dodge-critical tells, including an Adept rune, Hierophant volley, or Warden phase change. One brief rising or repeated pulse at the start of the tell. | In game |
| Hurt | 4 | A heart lost, including a lethal hit. One low falling sweep. Use the same cue on the final hit and let the defeat screen carry the result. | In game |
| Victory | 4 | Final run completion. One short cadence. | In game |

Movement, ordinary door traversal, routine enemy aggro or death, blocked cast attempts, repeated status ticks, and post-boss healing can stay silent. Their feedback already comes from movement, animation, the HUD, or the cue for the parent event. Start with visuals for ordinary enemy windups, Wisp blinks, and wave reinforcements. The shared warning currently highlights Adept casts, Hierophant volleys, and the Warden phase change.

Play at most one new cue per tick and coalesce duplicate events. If a cast starts and damages a target on the same tick, prefer the impact. A reaction or shield clack replaces the ordinary impact. Debounce routine impacts during repeated damage or crowd hits. Count simultaneous damage sources as one Hurt cue only when a heart is actually lost. Give a final victory cue a single trigger when the ending opens.
