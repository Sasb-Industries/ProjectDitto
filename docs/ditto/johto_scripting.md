# Johto: hand-scripting brief

Sasha has decided every design question this brief raised. The decisions are in the Decided table of [design.md](design.md) and in [route.md](route.md); where this file and design.md ever differ, design.md wins. Nothing is left open except the one point listed at the end of area 9. [status.md](status.md) says which areas are done.

This is the Johto counterpart of [kanto_scripting.md](kanto_scripting.md), which seven agents used to hand-script Kanto's first visit. Johto is split into ten areas (1 to 9, with 3b split out of 3) so several can be scripted at once without two agents editing the same map. Each area has its own maps, its own slice of story flags and vars, and its own test prefix. The shared brief applies to every area; the area sections add the specifics. When starting an agent on an area, give it this file and name its area.

## What Johto looks like now (the inventory)

Johto's 230 maps already have Crystal's people, signs, items, ordinary trainers (292 `TRAINER_JOHTO_*`, 244 placed as real battles), wild Pokémon (day tables only), Marts and Pokémon Centers (each a heal location), Crystal's music and its own morning, day and night palettes. What is missing is everything that needed a human, exactly as in Kanto: Crystal's cutscenes, gifts, roadblocks, gym leaders, Rocket events, puzzles.

`python3 tools/ditto/list_johto_stubs.py` (new, read-only, committed with this brief; `--reasons`, `--map NAME`, `--csv`) counts what is left from each map's `scripts.inc`:

| What | Count | Where it lives |
|---|---|---|
| Placeholder stubs | **352** on 158 of 230 maps | `@ Project Ditto placeholder: needs hand script (<reason>; Crystal <label>)` above a script that shows Crystal's first line |
| Coordinate triggers not placed | **97** | listed as `@ Crystal trigger not placed: (x, y) SCENE_... -> label` comments; 30 of them are the Rocket base's B1F cameras and exploding traps |
| Scene scripts not ported | **118** | `@ Crystal scene script not ported` comments (they carry Crystal's story-state gating) |
| Map callbacks not ported | **73** | `@ Crystal map callback not ported`: most are Fly points (`...FlypointCallback`), the rest decide which NPCs are present |

Why the 352 stubs are stubs (from `--reasons`): 71 depend on story state, 66 call a Crystal-only special, 43 are cutscenes, 37 give or check items, 27 are objects whose script Crystal assigns at run time, 23 are fruit trees, 17 read the clock or the day, 17 are static encounters, 10 give a Pokémon, 7 are shops, 6 are elevator buttons, 7 are radios, 4 are in-game trades, 2 are happiness checks, 1 a phone number, and a handful of oddities.

What the skeleton already placed (do not redo, adapt in place): a no-battle badge-giver in each of the eight gyms (`<Gym>_EventScript_<Leader>`), a stand-in HM09 Whirlpool giver in Mahogany Town (comment says to move it to Lance), HM10 Rock Climb handed out in the Dragon Shrine, four stand-in rocks in `IcePathB2FMahoganySide`, the League gate's two guards in `VictoryRoadGate` (seven Kanto badges for Route 26, the Hoenn league for Route 28), and the railway attendant in `GoldenrodMagnetTrainStation`. Crystal's NPC sprites are stand-ins (`tools/ditto/crystal_gfx_map.py`). The groundwork task builds the Johto town map and Fly; each area then finishes its own `FlypointCallback` stubs.

Per area (the same counts the area sections quote; area 3b's row is taken from `list_johto_stubs.py --map` for its four maps and subtracted from area 3):

| Area | Maps | Stubs | Triggers | Scene scripts | Callbacks |
|---|---:|---:|---:|---:|---:|
| 1 Arrival, New Bark to Violet | 36 | 59 | 19 | 20 | 8 |
| 2 Ruins of Alph, Union Cave, Azalea, Ilex Forest | 33 | 52 | 8 | 21 | 12 |
| 3 Goldenrod, Day-Care, Sudowoodo | 26 | 64 | 6 | 5 | 11 |
| 3b National Park and the Bug-Catching Contest | 4 | 17 | 0 | 6 | 4 |
| 4 Ecruteak, Burned Tower, Routes 37–39 | 18 | 33 | 5 | 13 | 6 |
| 5 Olivine, Cianwood, Routes 40–41 | 27 | 26 | 4 | 7 | 3 |
| 6 Mahogany, Rocket base, Lake of Rage | 20 | 35 | 45 | 19 | 9 |
| 7 Radio Tower takeover, Goldenrod Underground | 8 | 23 | 4 | 5 | 6 |
| 8 Ice Path, Blackthorn, Dragon's Den | 20 | 19 | 1 | 4 | 6 |
| 9 Tin Tower, Whirl Islands, legendaries | 18 | 6 | 0 | 2 | 4 |
| Postgame (not in this brief) | 19 | 18 | 4 | 14 | 4 |
| League gate (done) | 1 | 0 | 1 | 2 | 0 |
| **Total** | **230** | **352** | **97** | **118** | **73** |

## What the player holds when they arrive

From route.md and the field-move table in `include/constants/ditto_field_moves.h`. A player who walks in through the League gate has:

- Hoenn badges 1–5 and Kanto badges 1–7. No Johto badge.
- Usable in the field: **Cut** (Hoenn 1), **Rock Smash** (Hoenn 3), **Surf** (Hoenn 5), **Flash** (Kanto 1), **Fly** (Kanto 3), **Strength** (Kanto 5), **Waterfall** (Kanto 7), plus both bikes, running shoes, a Pokédex covering Kanto, a full team around level 50–55 (`johto_levels.py` "arrival" stage: wild 51–54, trainers 52–55).
- Not yet: Headbutt (a move, works at headbutt trees, no HM), **Whirlpool** (HM09, needs Johto badge 7, Pryce's), **Rock Climb** (HM10, Johto badge 8, Clair's), Dig (Kanto return), Dive (Hoenn return).

Crystal's player starts with none of these. Crystal hands out Cut (Ilex Forest), Flash (Sprout Tower), Surf (Dance Theater), Strength (Olivine Café), Fly (Cianwood), Rock Smash (a TM on Route 36), Whirlpool (Rocket base, Lance) and puts a Waterfall HM on Ice Path 1F (the importer dropped that item ball; this game gives Waterfall in Kanto). So every one of Crystal's HM-giving scenes now gives something the player already has, and every HM gate in Crystal's order is a gate the player already passes.

## Crystal's gates against this game's arrival state

How this table was made: `tools/ditto/check_johto_reach.py` is a cut-down use of `check_kanto_gates.py`'s search over Johto's maps: collision, elevation, one-sided cliff edges (`MB_IMPASSABLE_*`), the converted ledges, water, warps (with the door-arrival rule below), connections, whirlpools (walls until HM09) and every object standing in its tile unless its hide flag is set. Hide flags are only the real new-game ones (`data/scripts/ditto_johto_events.inc`); no story flag is assumed (an earlier version assumed `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE`, which nothing sets). It does **not** model anything done by a coordinate trigger or a script (none are placed yet), Fly, Dig, Ice Path's sliding (ice is walked on, so Ice Path results over-approximate), wandering NPCs (ignored) or trainer sight, so a Crystal gate built from a trigger looks open to it and a gate built from a standing object shows as closed. Its header lists every limit. **Two errors found and fixed on 2026-12-20, both from real walks:** (1) the search left the player *on* the door tile after a warp, but the game walks them one step south (`SetUpWarpExitTask` in `src/field_screen_effect.c`: every Johto cave mouth, building door and gate door is `MB_NON_ANIMATED_DOOR`, and the arrival direction is south), so a player leaving the Dark Cave stands at Route 46 (14,6), not on the door (14,5), and the door tile is a step warp back into the cave; (2) the Route 30 hide flag. Kanto's search has the same door-arrival simplification but its reach is unchanged by the fix (same maps in all 17 story states), so Kanto keeps its rule. Every statement below is marked **walked** (an in-game test, `tools/ditto/test/tests/`, does it with real inputs) or **search only** (the corrected search says so; treat "does not hold" as a candidate to confirm in the game, as in Kanto). `python3 tools/ditto/check_johto_reach.py --self-check` reproduces every fact the `jbypass_*`, `johto_*` and `kjlink_*` tests prove (41 checks, including these numbers); `--table` prints the table below.

Findings (starting at New Bark Town, or at the Route 26 arrival (7,5) from the League gate; the three player-held sets are none, the six arrival moves, and the arrival moves plus Johto badge 7's Whirlpool and badge 8's Rock Climb; all search only unless marked):

| Field moves | From New Bark Town | From the Route 26 arrival |
|---|---|---|
| none | 18 of 230 maps | 5 |
| the six arrival moves (Cut, Surf, Rock Smash, Strength, Flash, Waterfall) | 102 | 102 |

Update 2026-12-21: these counts were taken before the areas landed. Route 30's back road is now shut until Elm has the egg (area 1), and Goldenrod's lift now reaches the Department Store basement, so `--self-check` reports 103 / 187 / 195 with the Route 30 flag set. Run the tool for current numbers.
| + Whirlpool (Johto badge 7) | 102 | 102 |
| + Rock Climb (Johto badge 8) | 102 | 102 |
| six + Whirlpool + Rock Climb, **if Sudowoodo were cleared** (hypothetical) | 194 (186 without Whirlpool) | |

- **No field moves** (Crystal's own start, search only): 18 maps: New Bark Town and its houses, Route 29, the Route 29–46 gate, Route 46's south half, Cherrygrove and its houses, the south part of Route 30 with the Berry house and Mr. Pokémon's house. Violet is not reached: Route 30 north is shut by Joey and his Zigzagoons and by one cut tree (below). From Route 26 only Route 26, Route 27, the gate and two small houses.
- **With the six arrival field moves: 102 of 230 maps are reached** (search only), the same from either start (Route 26 reaches New Bark Town over Tohjo Falls with Surf and Waterfall). Reached: New Bark to Violet, Sprout Tower, Ruins of Alph, Union Cave, Azalea and Ilex Forest, Goldenrod (city, Department Store 1F–6F and roof, Underground, Radio Tower 1F–2F, National Park) and Routes 26, 27, 29–36, 45 (its south-west pocket) and 46. Per move: Cut alone reaches 83 maps and without Cut only 25 (nothing past Azalea's door, Violet, or Goldenrod); without Surf 84; without Strength 99 (the Omanyte chamber of Ruins of Alph); without Waterfall 97 (the whole Route 26 side and the gate: Route 27's ledge at (30,8) lets the player go from Kanto to New Bark with Surf alone, but going back needs the falls); without Rock Smash 101 (only Route 45's pocket); Flash matters nowhere (Dark Cave is merely dark).
- **The 128 not reached with the arrival moves** (search only): everything east of Route 36 (Routes 37–44, Ecruteak and its Tin and Burned Towers, Olivine, Cianwood, Mahogany, Lake of Rage, Blackthorn, Ice Path, Mt. Mortar, the Whirl Islands, the Battle Tower, Dragon's Den and Shrine) because Sudowoodo shuts Route 36; and behind object gates or places the search cannot enter: the Azalea Gym and Slowpoke Well (Rocket objects at (10,16) and (31,9)), the Radio Tower from 3F up (black belts), Goldenrod's warehouse and basement (the search cannot enter them: a switch or hidden door), the Rocket base, the Fast Ship, Mt. Silver and Route 28 (the League gate guard), and the Battle Tower rooms.
- **The Dark Cave does not open the way east (walked, `jbypass_1`, `jbypass_6`; the search used to say it did).** Route 31 → Dark Cave (Violet side, one Rock Smash rock at (16,14)) → the cave's south-east stairs → Route 46 at (14,6). That strip of Route 46 runs east onto a pocket of Route 45's south-west corner (x 0–5, y 76–87, `jbypass_6`), and nothing else: the ledges at (12..15,11) drop south only, and Route 45's ledges block the way north. The cave's other stairs, (17,1), lead into a sealed pocket of the Blackthorn-side cave (cliff edges all round; its hops only drop into it). And Route 46's door is out of reach from Route 29: the player coming up from Route 29 is on the south half, which cannot climb the ledges (`jbypass_1`, walked at (13,12); the search says the door is unreachable from there) — so in Crystal's order the cave is a one-way trip from Blackthorn to Violet, and from the Route 29 side Violet needs Cut (Route 30, `jbypass_5`), which the search confirms is the only way (search only).
- **Cut alone** reaches Goldenrod (via Ilex Forest, walked, `jbypass_3`). The Farfetch'd puzzle that exists only to reach the Charcoal Master, and his HM, are optional today; area 2 closes this with a blocker (decided).
- **Once in Ecruteak** (here: outside the Route 38 gate), Olivine and, with Surf round the whirlpools, Cianwood are open with no Johto badge (walked, `jbypass_2`).
- Strength matters in one place (the Omanyte chamber of Ruins of Alph); Waterfall only for the Route 26/27 link; Flash nowhere (search only).

| Crystal gate | Holds on arrival? | Notes |
|---|---|---|
| League gate: seven Kanto badges, Route 26 | Holds (done, **walked** `kjlink_gate`) | `VictoryRoadGate`; Route 27's ledge from Kanto is decided as kept (search only: Route 26 reaches New Bark with Surf alone, the way back needs Waterfall) |
| Route 30 north of Cherrygrove | **Does not hold** (**walked** `jbypass_5`) | Joey and two Zigzagoons stand in the west corridor at (5,24)–(5,26) (`FLAG_JOHTO_HIDE_ROUTE_30_BATTLE` is clear at new game; nothing sets it yet), and the ledge row beside them drops south only, but Route 30 has a second road (x 12–15) that rejoins at (6..7,5..6); a cut tree at (8,6) closes its north end and the player has Cut. No coordinate trigger is placed, so the player never meets the scene. Talking to Joey shows "Go, RATTATA!" and nothing else. Crystal sets the flag in Elm's Lab (`maps/ElmsLab.asm` line 345); setting it there is still right, but it is not what opens the road. Cut is the only way past (search only: with Rock Smash the Dark Cave from Route 46 is not an alternative). **Decided: area 1 closes it** with a Crystal-style blocker (an NPC with a line, lifted by the scene) so the player cannot pass before the Mr. Pokémon errand |
| Dark Cave (Route 31 ↔ Route 46) as a back door east | **Holds** (**walked** `jbypass_1`, `jbypass_6`) | From Violet it leads only to Route 46's strip, Route 29, and a pocket of Route 45 (south-west, x 0–5, y 76–87); Blackthorn and the rest of Route 45 stay out of reach. Not reachable from Route 29 (**walked**: ledges (12..15,11); search only: the door itself is unreachable from the south half) |
| New Bark teacher / Elm's "can't leave" | Moot | Crystal stops a player with no Pokémon. This player has a team |
| Violet: Falkner, Sprout Tower (Flash) | Open; Flash moot (search only) | Crystal never gates Route 32 on the badge. It gates one gift: the Route 32 cooltrainer gives a Miracle Seed only with the Zephyr Badge and the Togepi egg |
| Route 32 cooltrainer, Union Cave, Ruins of Alph | Open (search only) | As Crystal |
| Slowpoke Well Rockets block the Azalea Gym | Holds (search only) | Rocket objects with hide flags (`FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS` at (10,16); `FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET` at (31,9) blocks the well's entrance) |
| Ilex Forest Cut tree, Charcoal Master's Cut | **Does not hold** (**walked** `jbypass_3`) | Azalea → forest → Route 34 → Goldenrod, one cut tree at (8,25); the Farfetch'd, apprentice, Charcoal Master, Kurt and lass start hidden. **Decided: area 2 closes it** with a Crystal-style blocker, so the cut tree is not passable until the Farfetch'd quest is done |
| Goldenrod, Whitney | Open with Cut (**walked** `jbypass_3`) | Crystal never gates Goldenrod on Azalea; without Cut the search cannot reach it |
| Sudowoodo (Route 36) shuts the way to Ecruteak; SquirtBottle | **Holds** (**walked** `jbypass_4` on Route 36; that nothing else leads to Ecruteak is search only) | The Sudowoodo object (35,9) plugs the one-tile corridor between Violet's half of Route 36 and the Route 37 exit; the Goldenrod half (Route 35, National Park gate) has no way to that exit. Talking to it shows "It's a weird tree. Use SQUIRTBOTTLE?" (a placeholder, no prompt, no battle); nothing moves it. **Decided: Sudowoodo stays the hard gate to Ecruteak and the east**; area 3 builds the real scene. With it cleared the search reaches 186 maps (the rows below that say "if cleared") |
| Radio Tower upper floors | Holds (search only) | Black belt object on 2F (hide flag `FLAG_JOHTO_HIDE_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS`); check Crystal's meaning of that flag in area 7 |
| Ecruteak: Tin Tower sage, Wise Trio room | **Open if Sudowoodo is cleared** (search only; triggers not placed) | The sages stop the player with coordinate triggers `(4,7)`, `(5,7)` and `(7,4)`; Crystal opens it only after the Clear Bell. Area 4 places them |
| Burned Tower beasts, Eusine | Scene not placed | |
| Olivine, Cianwood once in Ecruteak | **Open** (**walked** `jbypass_2`) | Routes 38 → 39 → Olivine → Route 40 → Route 41 (Surf, round the whirlpools) → Cianwood, no Johto badge. So these depend on whatever shuts Ecruteak |
| Olivine: Jasmine's gym empty until Amphy is cured | By script only | Secret Potion from the Cianwood Pharmacy needs Jasmine's explanation first (`EVENT_JASMINE_EXPLAINED_AMPHYS_SICKNESS`) |
| Fast Ship sailor | Holds (search only) | Hide flag `FLAG_JOHTO_HIDE_OLIVINE_PORT_SAILOR_AT_GANGWAY`; see postgame |
| Mahogany Gym blocked until the Rocket base is cleared | Holds (search only, if Sudowoodo is cleared) | Fisherman object |
| Mahogany's east exit and Route 43's toll gate (Rage Candy Bar scene, Rockets) | Triggers not placed | Terrain reaches Lake of Rage (if Sudowoodo is cleared) |
| Ice Path boulders | Moot | The player owns Strength; four stand-in rocks stop the slide on B2F (objects, search and `johto_ice_path`). Crystal's B1F puzzle is not ported. The search walks on the ice, so Ice Path results over-approximate |
| Blackthorn Gym blocked until the Radio Tower is cleared | Holds (search only, if Sudowoodo is cleared) | Nerd object |
| Dragon's Den (a grandfather blocks it until Clair allows it) | Holds (search only, if Sudowoodo is cleared) | The grandfather at (20,2) stands (his hide flag is clear; the "not blocking" twin at (21,2) is hidden at new game), and the search does not reach Dragon's Den 1F |
| Whirl Islands | Holds without HM09 (search only) | Whirlpool needs Johto badge 7; with it (and Sudowoodo cleared) the search reaches all eight Whirl Islands maps; the Route 27 whirlpool itself is **walked** (`johto_whirlpool`) |
| Mt. Silver, Route 28 | Holds (**walked** `kjlink_gate`: the guard speaks and Route 28's door cannot be reached) | Guard until the Hoenn league (`FLAG_SYS_GAME_CLEAR`); the search agrees and reaches Route 28 once the flag is set |


The gates that do not hold, in short: **the Route 30 road** (an eastern road past Joey; needs Cut; walked; area 1 closes it) and **the Ilex Forest Cut quest** (walked; area 2 closes it), both with Crystal-style blockers so gyms 1 to 3 run in Crystal's order, and every "HM from an NPC" scene (Sprout Tower's Flash, Ilex's Cut, Dance Theater's Surf, Olivine Café's Strength, Chuck's wife's Fly, the Route 36 Rock Smash TM), which are now optional gifts. The Dark Cave back door and the Sudowoodo block, which the search reported as open, both hold (walked). Once the player is past Sudowoodo, Olivine and Cianwood are open (walked) and everything else beyond is gated only by the objects above (search only).

### Trapped tiles (search only)

`python3 tools/ditto/check_johto_reach.py --trapped [--strict] [--start MAP,x,y] [--with ...]` lists tiles the player can reach but never leave (safe: the start tile, any Pokémon Center 1F, or leaving Johto; `--strict` drops the Centers). Run with no field moves, with `CUT,SURF,ROCK_SMASH`, with the six arrival moves, and with Flash added or dropped, from New Bark Town and from Route 26: **no trapped set in any of them, strict or not** (1,944 states with no field moves, 13,379 with the Kanto arrival three, 14,987 with all six, 15,026 with Whirlpool and Rock Climb; re-run on 2026-12-20 after the arrival-rule fix, which cut the earlier 6,912 / 32,590 / 34,554 because the player no longer stands on door tiles). This is terrain and objects only. There are no triggers or scripts placed yet, so a script that locks the player in (a one-way warp, a door that shuts behind them, an NPC that never steps aside) cannot show here, and whirlpool islands are unreached, not checked. Re-run it as the Johto scripts land. It needed two fixes to run at all after the Kanto doors were added (`DOORS` and the Seafoam fall tiles are cleared for Johto, and the world has an empty `groups`/`lift_entry`).

## Systems Crystal leans on

Each system below is decided (design.md, Decided table). "Groundwork" means it is built before the areas start (next section); otherwise the named area builds it.

| System | Where Crystal uses it | Decided, and who builds it |
|---|---|---|
| Pokégear, phone, radio | The first thing Elm gives; all calls; the radio; Elm's call about the theft and the egg; trainer rematch calls (63 rematch teams skipped); a `phone` stub in Bill's house | Dropped. No Pokégear item. Each call that matters becomes a meeting in person (areas draft the new line); the rest are dropped. Radio shows and radios in houses become text; Buena's password show is text only. Rematch teams stay out |
| Time of day | Morning, day, night NPC placement, Eusine, Kurt's schedule, wild tables (58 maps differ; only day tables are in) | Scripts can read it, so Crystal's timed events are kept as Crystal has them. Specials and the morning and night wild tables are groundwork; each area scripts its own timed NPCs |
| Day of the week | Seven siblings who give a gift on their day (Monica, Tuscany, Wesley, Arthur, Frieda, Santos, Sunny), Lucky Number, Goldenrod's Sunday sale, Union Cave's Lapras on Friday | Same: readable by scripts (groundwork), kept as Crystal has it. The clock is set once at the start and cannot be changed in the game |
| Apricorns, Kurt's balls, fruit trees | Kurt makes balls from Apricorns, 23 fruit-tree stubs | Come along. Groundwork adds the Apricorns, the seven Gen 2 balls (Level, Lure, Moon, Friend, Fast, Heavy, Love) and fruit trees that regrow daily. Kurt makes the ball instantly (area 2) |
| Bug-Catching Contest | National Park, 13 stubs in `Route36NationalParkGate` plus the Route 35 gate: ten contestants, a timer, a Bug-type party of one | Ported, playable on any day, once a day, with Crystal's prizes. Area 3b |
| Eggs | Mystery Egg (Elm's aide gives Togepi in Violet), the Day-Care man's Odd Egg, breeding on Route 34 | All three. The Togepi egg is area 1's, the Odd Egg and a working Day-Care (Emerald's day care engine) are area 3's |
| Friendship | Two Pokémon Center NPCs, the Happiness Rater, a Route 27 house, Goldenrod 5F (Return, Frustration TMs) | The mechanic stays; the friendship gifts and the Happiness Rater are built by the areas that own those maps |
| Name Rater, Magikarp length rater | Goldenrod, Lake of Rage | Both built (area 3, area 6) |
| Unown and the Ruins of Alph | Four sliding-tile puzzles, wall words, the Unown printer, the Research Center's Unown Dex | The four puzzles are built as in Crystal (area 2; real engine work, done last in the area). The printer is removed |
| Roamers and swarms | Raikou and Entei roam after the Burned Tower; swarms of Dunsparce and Yanma | Raikou and Entei do not roam and no roaming is built. The Burned Tower scene plays as in Crystal and the three beasts flee; Sasha will place Raikou and Entei on the map later (where is not decided, so no area places them). Swarms are not in design.md: leave any swarm stub as it is and list it in the report |
| Decorations, Bank of Mom | The player's room (console, dolls, poster, PC), Mom saves money | Console, dolls and poster stay as flavour text. No decoration system, no Bank of Mom (area 1) |
| Mobile Adapter | Mobile admin office, Battle Tower mobile, Pokéfans | The Goldenrod Pokécom Center and its office stay, with the Mobile staff turned into ordinary people with plain lines (area 3). Battle Tower is postgame |
| Game Corner | Goldenrod Game Corner: 13 stubs | Working slot machines reusing Emerald's (Goldenrod; Kanto's is a separate later task). Card flip stays a marked placeholder. Coin vendor and prize room as Kanto's (area 3) |
| In-game trades and gift Pokémon | Kyle (Violet), Mike (Goldenrod), Tim (Olivine), Emy (Blackthorn); every gift Pokémon | All built now, by the area that owns each map |
| Photo studio | Cianwood Photo Studio | Kept: the photo is shown on a framed picture screen (trainer beside the first party Pokémon), no printing, nothing saved (area 5; a small engine piece, done last in the area) |
| Fly and the Johto town map | 20-odd `FlypointCallback` stubs | Groundwork builds the Johto town map and region-limited Fly (Kanto's too if it is the same work); each town's Fly-point callback is then its area's to finish, as the Groundwork section says |

Gen 2 content with no Gen 3 form: Johto's gym TMs (Mud-Slap, Fury Cutter, Attract, Shadow Ball, DynamicPunch, Iron Tail, Icy Wind, DragonBreath) and key items (SquirtBottle, Secret Potion, Clear Bell, Silver Wing, Rainbow Wing, GS Ball, Mystery Egg and the rest) are all added as real items by the groundwork task. Areas use the constants it lists, never a substitute. (`ITEM_BASEMENT_KEY`, `ITEM_CARD_KEY` and `ITEM_COIN_CASE` already exist in Emerald.) The Radio Card, Expansion Card and the other Pokégear cards are not added: the Pokégear, phone and radio are dropped.

## Groundwork (built before the areas start)

The lead builds these and fills in each part when it merges. An area agent must use what is listed here and must not build its own version. Details filled in by the lead when each merges.

- **Johto (and Kanto) town map and region-limited Fly.** The Johto town map, Fly that works only within the region you are in, and how each town's Fly-point callback is finished.
  **Merged 2026-12-21.** Nothing for an area to do: visiting a town is recorded by the engine on every map load (`sVisitedFlags[]` in `src/region_map.c`, flags `FLAG_JOHTO_VISITED_*`), so **leave every `...FlypointCallback` comment alone and write no script for it**. Fly in Johto offers the ten towns and Silver Cave, visited ones only. In a test, a town counts as visited once the player has entered its outdoor map.
- **Time of day and weekday for scripts, and morning and night wild tables.** The specials (names, values, how a script branches on them), the morning, day and night wild encounter tables for Johto, and how to test a period.
  **Merged 2026-12-21.** Script macros (each puts its answer in `VAR_RESULT`): `gettimeofday` (`TIME_MORNING`, `TIME_DAY`, `TIME_NIGHT`), `getweekday` (`WEEKDAY_SUNDAY` = 0 … `WEEKDAY_SATURDAY` = 6), `gethour` (0–23); constants in `include/constants/ditto_clock.h`. Example: `getweekday` then `goto_if_ne VAR_RESULT, WEEKDAY_FRIDAY, Script_NoLapras`. For an object that is present only at some time of day, set or clear its hide flag from `gettimeofday` in the map's `OnTransition` script, using one of the map's temporary flags (`FLAG_TEMP_*`, cleared on map load) where the object has no hide flag of its own. Crystal's own per-object time field is used by only five Johto objects (Mom's three copies in `PlayersHouse1F`, the Game Corner pharmacist's two); the rest of its timed behaviour is `checktime`/`checkday` in scripts, which map onto these macros. Wild Pokémon: 59 Johto maps have morning or night tables and 7 a night fishing table; nothing for an area to do. In tests, pin the clock with `kclkSet(weekday, hour)` and release it with `kclkRelease()` (`helpers/kclk.lua`); **any test that meets wild Pokémon or a timed NPC must pin the clock**, or the real hour decides.
- **The new Johto TMs and key items.** Item constants for the new gym TMs and the key items, where each is given, and what room was left.
  **Merged 2026-12-21.** Gym TMs: Falkner `ITEM_TM51` (Mud-Slap), Bugsy `ITEM_TM52` (Fury Cutter), Whitney `ITEM_TM45` (Attract), Morty `ITEM_TM30` (Shadow Ball), Chuck `ITEM_TM53` (DynamicPunch), Jasmine `ITEM_TM23` (Iron Tail), Pryce `ITEM_TM54` (Icy Wind), Clair `ITEM_TM55` (DragonBreath). The Ilex Forest man gives `ITEM_TM56` (Headbutt). Other Crystal TM gifts: use the Emerald TM of the same move where one exists (check `include/constants/items.h` and `src/data/items.h`); where none exists (Sweet Scent, Nightmare, Snore, Endure, Swagger and the like), substitute by the HM-giver rule and list it. Key items: `ITEM_SQUIRT_BOTTLE`, `ITEM_SECRET_POTION`, `ITEM_CLEAR_BELL`, `ITEM_SILVER_WING`, `ITEM_RAINBOW_WING`, `ITEM_GS_BALL`, `ITEM_MYSTERY_EGG`, `ITEM_RED_SCALE`, `ITEM_LOST_ITEM`, `ITEM_MACHINE_PART`, `ITEM_BLUE_CARD`, `ITEM_PASS`; existing ones stand for Crystal's Coin Case, Itemfinder, rods, Card Key (`ITEM_CARD_KEY`), Basement Key (`ITEM_BASEMENT_KEY`) and S.S. Ticket. They have no use function: a script checks with `checkitem` and takes hand-in items back with `removeitem`. The key pocket has little spare room, so **always take back an item the story hands in** (Mystery Egg, Secret Potion, Lost Item, Machine Part, GS Ball when Crystal takes it). Never write `ITEM_TM01 + n`.
- **Apricorns, the seven Gen 2 balls and daily fruit trees.** Item constants, the tree script and its regrow rule, and the ball-making screen or script Kurt uses.
  **Merged 2026-12-21, trees included.** Apricorns: `ITEM_RED_APRICORN`, `ITEM_BLUE_APRICORN`, `ITEM_YELLOW_APRICORN`, `ITEM_GREEN_APRICORN`, `ITEM_WHITE_APRICORN`, `ITEM_BLACK_APRICORN`, `ITEM_PINK_APRICORN`. Balls: `ITEM_LEVEL_BALL` (red), `ITEM_LURE_BALL` (blue), `ITEM_MOON_BALL` (yellow), `ITEM_FRIEND_BALL` (green), `ITEM_FAST_BALL` (white), `ITEM_HEAVY_BALL` (black), `ITEM_LOVE_BALL` (pink); they work in battle. Kurt's script is area 2's: he takes one Apricorn and gives its ball at once. **All 23 fruit trees are built and generated by the importer** (one fruit a day, regrowing at midnight): do not touch them.

## Shared brief

Read first, fully: CLAUDE.md, docs/ditto/status.md, docs/ditto/route.md, the Decided table in docs/ditto/design.md, the "Groundwork" section above (the item constants and specials you must use), tools/ditto/test/README.md, `include/constants/ditto_johto_story.h` (see "Flags and vars"), and the Johto section of CLAUDE.md.

### The job

Johto's maps, NPCs, signs, items, ordinary trainers, Marts, Centers and wild Pokémon are in. What is missing is everything that needed a human: the stubs above, plus Crystal's coordinate triggers, scene scripts and map callbacks, which were NOT placed and are only listed as comments in each `scripts.inc`. Crystal's source is at `/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal` (reference: `maps/<Map>.asm` holds each map's scripts, text and events; `constants/event_flags.asm` and `constants/engine_flags.asm` the flags; `data/` the tables). You port your area's set pieces by hand into this engine's script language, faithful to Crystal in behaviour and text unless the rules below say otherwise.

How hand scripts fit the generated maps (CLAUDE.md, Johto section, and the docstring of `tools/ditto/import_crystal_events.py`):
- Generated scripts sit between `@ BEGIN ditto:import_crystal_events` and `@ END ditto:import_crystal_events` in each `scripts.inc`. Never edit inside.
- To take over an object's or sign's script, define its label OUTSIDE the block and re-run `python3 tools/ditto/import_crystal_events.py /Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal`: the importer then stops generating it and keeps the object. The label is Crystal's own with the map's name in front replaced by `<Map>_` (`NewBarkTownRivalScript` becomes `NewBarkTown_RivalScript`).
- Hand-written coordinate triggers (`coord_events`) and signs in `map.json` are kept if their script label is defined outside the block. A hand-written `<Map>_MapScripts` table outside the block replaces the importer's trivial one; **on a Pokémon Center map add `setrespawn` yourself** (the importer prints a note naming the map).
- `HAND_OVERRIDES` in the importer lists the exceptions: the eight gym leaders (`keep`, so the skeleton's hand-made leader stays where Crystal's would be unreachable) and the railway attendant. `DROP_OBJECTS` lists Crystal objects not placed. If you want a Crystal object dropped or moved, add it there and say so in your report.
- Check before relying on it that what you add survives a re-run; if something you need is not preserved, make the importer preserve it (small, careful change, described in your report) rather than working around it. After your work, a re-run of the importer must leave `git status` clean.

### Story rules for Johto in THIS game (they override Crystal where they differ)

- The player arrives from Kanto through the League gate or over Route 27, at about level 55, with the badges and field moves in "What the player holds". Nothing in Johto may assume a new trainer. Where Crystal gives something the player already has (Flash, Cut, Surf, Strength, Fly, Rock Smash TM, Waterfall, Old Rod or Good Rod if owned, a Bicycle, a Pokédex), keep the NPC and the scene but substitute a reward of similar worth, the same way Kanto did (a held item, a TM, a Rare Candy-class item; Kanto's accepted list is in status.md, "Substitute rewards"). List every substitution in your report. This is Kanto's rule, decided for Johto too (design.md, "Johto HM givers"): Sasha reviews the list.
- Field moves need the badges in `include/constants/ditto_field_moves.h`. Johto badges are `FLAG_BADGE_JOHTO_1_GET`..`8` in Crystal's order: 1 Zephyr (Falkner), 2 Hive (Bugsy), 3 Plain (Whitney), 4 Fog (Morty), 5 Storm (Chuck), 6 Mineral (Jasmine), 7 Glacier (Pryce, **Whirlpool**), 8 Rising (Clair, **Rock Climb**). HM09 is received once; `FLAG_DITTO_RECEIVED_HM09` and `FLAG_DITTO_RECEIVED_HM10` already exist and the skeleton's givers check the bag and PC before giving it again.
- Levels are fixed per area (`tools/ditto/johto_levels.py`, drafts accepted for now, tune by playing: wild 51–54 on arrival rising to 66–69 at Clair, gym aces 58, 60, 62, 64, 66, 68, 70, 72). Gift and static Pokémon use their stage's wild band unless they are legendary (keep Crystal's level if higher, else top of the band + 5). Only Gen 1–3 content (386 species); the Fairy type and Rock Climb are the only exceptions, and any other Gen 6 change is not yours to add.
- Gym leaders: replace the skeleton's badge-without-battle placeholder with a real battle (`trainerbattle_single` against `TRAINER_JOHTO_FALKNER1`, `_BUGSY1`, `_WHITNEY1`, `_MORTY1`, `_CHUCK1`, `_JASMINE1`, `_PRYCE1`, `_CLAIR1`; Crystal's text), set the badge flag, give the TM (an item constant from the Groundwork list, never a substitute), mark the gym's trainers defeated as Crystal does, keep Crystal's post-battle lines, and keep the gym guide, statue and sign scripts. Keep the label the skeleton gave the leader (`<Gym>_EventScript_<Leader>`). Leaders keep Crystal's 2–4 Pokémon; the drafts in `tools/ditto/johto_trainer_teams.py` are accepted for now (tune by playing).
- Battle music: Johto battles play Crystal's songs (the importer did it); where Crystal plays a song in a scene, use Crystal's song as it does.
- Rival: his name is fixed, **SILVER**; there is no naming screen and no saved name. Write SILVER in hand scripts. The importer writes SILVER for Crystal's `<RIVAL>` in generated text; do not edit generated text by hand. His four battles and the conversations stay as Crystal has them. His battles are `TRAINER_JOHTO_RIVAL1_1_*` to `_4_*` in three starter variants (`_CHIKORITA`, `_CYNDAQUIL`, `_TOTODILE`; check `johto_trainer_teams.py` for which team goes with which player choice).
- The Rocket plot runs as in Crystal, except where the through-line changes it (route.md, beat 3: Giovanni answers the radio call and the player faces him, as area 7 describes).
- Systems: the groundwork pieces (town map and Fly, time and weekday specials, new items, Apricorns and balls) are built before you start; use them and do not build your own. The systems your area section names (Day-Care, Bug-Catching Contest, slot machines, the Ruins of Alph puzzles, the photo studio screen) are yours to build. Beyond those, do not build new engine systems; small helpers (a special, a script macro) are fine. Where something is genuinely blocked, leave the stub, keep its marker, and say in your report what blocks it.
- Roadblocks are Crystal's own, restored faithfully. If one can be bypassed because the player arrives with HMs, say so with the exact bypass and re-run `check_johto_reach.py`; fix it only if the fix is small and obviously right (an extra blocker NPC with a line of dialogue), otherwise report it for a design decision. Two blockers are already decided: area 1 closes Route 30's cut-tree road and area 2 closes Ilex Forest's, and Sudowoodo stays the hard gate to Ecruteak.
- Flags and vars: Crystal's `EVENT_*` flags that a generated script already reads exist as `FLAG_JOHTO_*` in `include/constants/ditto_johto_flags.h` (generated: hide flags, item flags; never hand-edit). Crystal's story-state events (`EVENT_BEAT_FALKNER`, `EVENT_GOT_*`, `EVENT_CLEARED_ROCKET_HIDEOUT` and so on) and state Crystal kept in scene vars become flags or vars in YOUR slice of `include/constants/ditto_johto_story.h` (see below). Edit only inside your slice and keep within its numeric range. Report how many you used.
- Text: Crystal's wording as the importer converts it (`#` becomes POKé, `<PLAYER>` becomes `{PLAYER}`, lines re-flowed to the message box). Reuse the importer's conversion rather than retyping. Lines must fit the message box.
- Time-of-day and day-of-week conditions: keep Crystal's timed events as Crystal has them (morning, day and night NPCs, the seven weekday siblings, Friday's Lapras, the Sunday sale, Kurt, Eusine), using the specials from the Groundwork section; do not invent your own way to read the clock. The clock is set once at the start and cannot be changed in the game.
- New lines: wherever this brief or Crystal lacks the text (the New Bark relative, Elm's greeting, the changed cop-scene line, Giovanni at the Radio Tower, the Celebi scene, the Game Boy Advance joke, the Pokécom staff, the Silver Wing giver, in-person replacements for phone calls), draft it short, put `@ Project Ditto: NEW LINE for Sasha's review` on the line above it, and list every one in your report.
- Key items and TMs: every Gen 2 TM and key item this area gives is a real item from the Groundwork list. Use those constants.


### Flags and vars

`include/constants/ditto_johto_story.h` exists. Read it; do not recreate it. It holds `JOHTO_STORY_FLAG(n)` (`DITTO_JOHTO_FLAGS_START + DITTO_JOHTO_FLAGS_BUDGET - 1 - n`) and `JOHTO_STORY_VAR(n)` (`DITTO_VARS_START + n`). Story flags count down from the top of Johto's 1,024-flag budget so they never meet the generated ones, which count up from the bottom (391 used when the file was written; keep at least 150 free for what the importer will still generate). The slices of `n` are: shared 0–15, area 1 16–55, area 2 56–95, area 3 96–155, area 4 156–195, area 5 196–225, area 6 226–275, area 7 276–315, area 8 316–355, area 9 356–395, postgame reserved 396–440, groundwork 441–480 (town map and Fly 441–470, other systems 471–480). **Area 3b takes flags 481–500** (as the file's header comment says).

Vars: the 96 at `DITTO_VARS_START` are Kanto's first 32 (0–31) and Johto's 64 (32–95). First block: shared 32–33, area 1 34–36, area 2 37–39, area 3 40–43, area 4 44–46, area 5 47–48, area 6 49–52, area 7 53–55, area 8 56–58, area 9 59–61, area 3b 62–63. Second block (three more per area and a reserve): area 1 64–66, area 2 67–69, area 3 70–72, area 3b 73–75, area 4 76–78, area 5 79–81, area 6 82–84, area 7 85–87, area 8 88–90, area 9 91–93, reserve 94–95 (ask the lead). Prefer a flag to a var wherever Crystal used a simple yes/no.

Edit only inside your own slice's section of the file and keep within its numeric range. Every new flag and var costs save space only if it grows the block: flags inside the existing 2,048-flag block and vars inside the existing 96 cost nothing. Report the new `SaveBlock1` figure from the build with any change that adds one, and how many names you used.

Already defined in the file (shared, do not rename; all are new): flags `FLAG_JOHTO_STORY_GOT_STARTER` (area 1 sets), `FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO` (area 3 sets; areas 4 and 5 read), `FLAG_JOHTO_STORY_BEASTS_RELEASED` (area 4 sets; 6, 8 and 9 read), `FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED` (Crystal's `EVENT_CLEARED_ROCKET_HIDEOUT`; area 6 sets; 3 and 7 read), `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` (area 6 sets with the base, area 7 clears, area 3 reads), `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` (Crystal's `EVENT_CLEARED_RADIO_TOWER`; area 7 sets; 3, 8 and 9 read), `FLAG_JOHTO_STORY_GOT_CLEAR_BELL` (area 7 sets; 4 and 9 read); vars `VAR_JOHTO_STARTER` (area 1 sets: 0 none, else the species chosen; every rival battle reads) and `VAR_JOHTO_SUICUNE_CHASE` (each area writes its own step, area 9 reads). Area 1 also sets the generated `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE`.

### Verification (this matters as much as the scripts)

`make modern -j4` after every change (use -j4 when other agents are building). Then play your area in the headless harness: `export DITTO_MGBA=/Users/sashajohnson/projects/.ditto-tools/mgba/build/mgba-headless; python3 tools/ditto/test/run.py` (all existing tests must still pass; the existing Johto tests are `kj_*` and `kjt_*`; update ones your content legitimately changes, never by deleting content). Write new tests named with your area's prefix (`ja1_` … `ja9_`, and `ja3b_`, one `test()` per file, helpers in `tools/ditto/test/helpers/ja<N>.lua` with unique names; read the existing helper files first; battle start/win helpers are in `helpers/kanto_trainers.lua`, script running in `helpers/kanto_rival.lua`, walking, surfing and talking in `helpers/kanto.lua` and `hoenn.lua`). Johto-specific helpers already exist in `helpers/johto.lua`, `helpers/kj.lua` and `helpers/kjt.lua`. Johto trainer ids are 1469 and up, so use the second-range trainer-flag helper (`ktrFlag()` in `helpers/kanto_trainers.lua`), not `beaten()` in `helpers/hoenn.lua` (status.md, small known bugs). Use a strong lead, `repel()`, and mark route trainers beaten where a test just needs to walk. For every set piece: play it through with real inputs, assert the resulting flags, items, party and position, check it cannot be repeated or skipped, and take screenshots at each beat and LOOK at them (text overflow, wrong stand-in sprite, NPC in the wrong place, camera or movement glitches). For each roadblock: prove it blocks before its condition and opens after, and re-run `check_johto_reach.py` to see what it does to reachability. For each gym: walk in the door, beat the leader for real (level 100 lead), check badge, TM, and that anything that depends on it opens.

### Ground rules

- You own only the maps listed for your area. Do not edit another area's maps, `tools/ditto/test/lib.lua` or `run.py`, `johto_levels.py`, `johto_trainer_teams.py`, trainer or wild data, or engine files outside what a small helper needs (if you must touch a shared engine file, keep the change tiny and describe it). One agent edits a given map at a time (`map.json` and `map.bin` merge badly). Area 9 and area 2 share one shrine: see the notes there. When working as one of several parallel agents, leave CLAUDE.md and docs/ditto/status.md to whoever is coordinating and put what future sessions must know in your report.
- At most six agents work at once, Sonnet only (Sasha, 2026-12-21). Merge each area as it finishes: build, run all tests, look at its screenshots.
- Never commit .gba files or screenshots. Commit in logical commits on your worktree branch (one per set piece or town is ideal), each message ending with a Co-Authored-By line naming the model you actually are. Do not push or merge.
- Before your final report: merge the branch you started from (other work may have landed), rebuild, re-run `import_crystal_events.py` (must be a no-op) and the full test suite.

### Report

Branch name; a table of every set piece in your area: status (done / stub left, why, what blocks it), how it was verified; substitutions made; roadblocks and whether each can be bypassed in this game (with `check_johto_reach.py` evidence); flags and vars used; importer changes; test list and results; everything left as a stub in your maps (grep the marker) with a one-line reason each; every `@ Project Ditto: NEW LINE for Sasha's review` line you drafted; every HM-substitute reward; anything that needs a design decision.

## Areas

Each area lists: test prefix, helper file, its slice in `ditto_johto_story.h`, the maps it owns, and its set pieces in Crystal's order. "Stubs/triggers" are from `list_johto_stubs.py` today. Crystal labels are given so the agent can find the source (`maps/<Map>.asm`).

### Area 1: arrival, New Bark to Violet

Prefix `ja1_`, helpers `helpers/ja1.lua`, story flags 16–55, vars 34–36 and 64–66. Sets the shared `FLAG_JOHTO_STORY_GOT_STARTER`, `VAR_JOHTO_STARTER` and `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE`. 59 stubs, 19 triggers.

Maps: Route26, Route26HealHouse, Route27, Route27SandstormHouse, TohjoFalls, DayOfWeekSiblingsHouse, NewBarkTown, ElmsLab, ElmsHouse, PlayersHouse1F, PlayersHouse2F, PlayersNeighborsHouse, Route29, Route29Route46Gate, CherrygroveCity, CherrygroveEvolutionSpeechHouse, CherrygroveGymSpeechHouse, CherrygroveMart, CherrygrovePokecenter1F, GuideGentsHouse, Route30, Route30BerryHouse, MrPokemonsHouse, Route31, DarkCaveVioletEntrance, Route31VioletGate, VioletCity, VioletGym, VioletKylesHouse, VioletMart, VioletNicknameSpeechHouse, VioletPokecenter1F, SproutTower1F–3F, EarlsPokemonAcademy. (`VictoryRoadGate` is finished; keep its guards.)

1. **Coming over from Kanto.** Route 26 and 27: the arrival text in place of Crystal's "first step into Kanto" triggers on Route 27 `(18,10)`, `(19,10)` (Crystal fires them the other way; adapt), the heal house, the Sandstorm House woman (Crystal's happiness check, TM Sandstorm; friendship checks are built), the Day-of-Week Siblings' house (the siblings' gifts are on their weekdays; the weekday special is groundwork).
2. **Home.** The player's old house (`PlayersHouse1F` Mom scene `(8,4)`, `(9,4)`; the neighbour; the bedroom's console, dolls, PC, poster) and the neighbour's house. A relative looks after the house and offers a rest that heals the party; a blackout in Johto before any Johto Pokémon Center wakes the player here (`setrespawn` and a heal location, exactly as Pallet's aunt does it: CLAUDE.md, "The player's Kanto home"). Draft the relative's lines (new, short, marked for review). The console, dolls and poster are flavour text only. No decoration system and no Bank of Mom.
3. **Elm's lab.** Elm greets the player as a returning trainer (new greeting, marked for review) and keeps Crystal's first hour: the errand to Mr. Pokémon about a strange egg, the rival's theft and the Togepi egg. The three starter balls (`CyndaquilPokeBallScript` and the other two): the chosen starter is given at **level 40 in its middle form** (Bayleef, Quilava or Croconaw). The third ball stays in the lab and cannot be taken. (The third starter comes from Elm when Johto is closed, after Clair: area 8's "Closing Johto". The rival's starter egg comes after the last battle with him, which is on the Kanto return and not in this brief.) The theft and the cop scene (`CopScript`, triggers `(4,5)`, `(5,5)`) keep their shape but do not ask for a name: the rival is fixed as SILVER, so draft the changed line, marked for review. The aide's Potion and Poké Ball gifts (substitute), the "can't leave" triggers `(4,6)`, `(5,6)`. Crystal's phone call from Elm that sends the player back for the egg becomes an in-person beat (new line, marked for review). **Set `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE` when the starter is taken**, as Crystal does.
4. **Cherrygrove.** The rival battle triggers `(33,6)`, `(33,7)` (`TRAINER_JOHTO_RIVAL1_1_*`), the Guide Gent's tour and map card (the player has a Town Map in Hoenn; substitute), the Mystic Water man, the old man's shop sign. Route 29: the catching tutorial dude (static encounter stub; skip the tutorial battle unless cheap), Tuscany of Tuesday (the weekday special).
5. **Route 30, Mr. Pokémon, Route 31.** Joey's scene (`YoungsterJoey_ImportantBattleScript`, the object's script is assigned at run time), the Berry house, Mr. Pokémon's house (Oak's cameo and the Red Scale gift; the Pokédex upgrade Crystal gives is already done in Kanto, so substitute), the mail recipient on Route 31 (TM Nightmare). **Area 1 owns the Route 30 blocker.** Route 30's second road ends at a cut tree at (8,6) that the player can cut before the Mr. Pokémon errand; the scene must be unavoidable. Choose the smallest faithful Crystal-style blocker (an NPC with a line, lifted by the scene), and prove it with `check_johto_reach.py` and a walked test that the player cannot get past Route 30 before the errand and can after it.
6. **Violet.** The Elm's aide with the Togepi egg in the Pokémon Center (`giveegg`), Earl's Pokémon Academy, Kyle's house trade (built), Sprout Tower (trainers are placed; Sage Li's Flash HM is a substitute; the rival's conversation on 3F `(11,9)`, no battle), the gym guide, statue, and **Falkner's real battle** (Mud-Slap TM from the groundwork list; Zephyr Badge).
7. **Rival.** The rival's name is SILVER everywhere in your maps. The four battles and the conversations stay as Crystal has them.
8. **Flags handed on.** Starter, the Route 30 flag, the egg state, Zephyr Badge (area 2's Route 32 cooltrainer reads it and the egg), and the `VAR_JOHTO_STARTER` that every rival battle in later areas reads.

Gate out: Route 32 (open; one gift gated as above). Gate in: the League gate (done).

### Area 2: Ruins of Alph, Union Cave, Azalea, Ilex Forest

Prefix `ja2_`, helpers `helpers/ja2.lua`, story flags 56–95, vars 37–39 and 67–69. 52 stubs, 8 triggers.

Maps: Route32, Route32Pokecenter1F, Route32RuinsOfAlphGate, RuinsOfAlphOutside, RuinsOfAlphResearchCenter, RuinsOfAlphInnerChamber, and the Aerodactyl, HoOh, Kabuto and Omanyte Chamber, ItemRoom and WordRoom maps, UnionCave1F, UnionCaveB1F, UnionCaveB2F, Route33, AzaleaTown, AzaleaGym, AzaleaMart, AzaleaPokecenter1F, CharcoalKiln, KurtsHouse, SlowpokeWellB1F, SlowpokeWellB2F, IlexForest, IlexForestAzaleaGate, Route34IlexForestGate.

1. **Route 32.** The cooltrainer who gives the Miracle Seed (reads Zephyr Badge and the egg; trigger `(18,8)`), the Slowpoke Tail salesman (trigger `(7,71)`; it ties to Azalea's Rockets), the Roar TM guy (substitute TM), Frieda of Friday (weekday special), the Pokémon Center's fishing guru (Old Rod: substitute if owned).
2. **Ruins of Alph.** The scientist and the Unown Dex scene (triggers `(11,14)`, `(10,15)`), the Research Center (computer, scientists: Unown Dex; the Unown printer is removed), the four sliding-tile puzzles that open the chambers and the word rooms, the Strength rock in the Omanyte chamber, and the item rooms. All 26 Unown must stay obtainable. The puzzles are real engine work: do them **last**, after everything else in the area is done and committed.
3. **Union Cave.** The Friday Lapras on B2F (static, weekday special); trainers are placed.
4. **Azalea.** The rival battle triggers `(5,10)`, `(5,11)` (`TRAINER_JOHTO_RIVAL1_2_*`), the Slowpoke Well Rockets (`FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS`, `FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET`), the Slowpoke well B1F–B2F (the Slowpoke with mail, the gym guide's TM), Kurt (rescued, then in his house: he makes the Apricorn ball instantly, using the groundwork balls and Apricorns), the Charcoal Kiln, the white Apricorn tree, **Bugsy's real battle** (TM Fury Cutter; Hive Badge). Trigger `(9,6)` (Kurt returns the GS Ball) belongs to the Celebi event; leave it for area 9 (see below).
5. **Ilex Forest.** **Area 2 owns the Ilex blocker.** The cut tree at (8,25) must not be passable until the Farfetch'd quest is done: restore the Farfetch'd puzzle and the charcoal apprentice, and give the player a Crystal-style blocker (an NPC with a line, lifted by the quest). Choose the smallest faithful one and prove it with `check_johto_reach.py` and a walked test (`jbypass_3` walks the current bypass; update it). Then the Charcoal Master's Cut (substitute), the Headbutt TM guy (`TM Headbutt`; Headbutt trees already work), the shrine (area 9 owns the Celebi event; area 2 leaves the script a marked stub). `Route34IlexForestGate` (the teacher's "forest is restless" check belongs to Celebi too).

Gates: the Ilex quest now gates Goldenrod from the Azalea side, so gyms 1 to 3 run in Crystal's order. Gate out: Azalea Gym (Rocket objects; they hold). Flags handed on: Crystal's gym-beaten events (new flags in the slice; Kurt, Goldenrod and the Burned Tower read them), the Slowpoke Well cleared.

**Shared-map note with area 9:** `IlexForest`, `KurtsHouse`, `AzaleaTown`, `Route34IlexForestGate` and `GoldenrodPokecenter1F` also carry the Celebi/GS Ball chain (route.md). Area 9 runs last and edits only those labelled scripts, after areas 2 and 3 have merged.

### Area 3: Goldenrod, Day-Care, Sudowoodo

Prefix `ja3_`, helpers `helpers/ja3.lua`, story flags 96–155, vars 40–43 and 70–72. 64 stubs, 6 triggers (the National Park and the Bug-Catching Contest are area 3b's).

Maps: Route34, DayCare, Route35, Route35GoldenrodGate, Route36RuinsOfAlphGate, Route36, GoldenrodCity, GoldenrodGym, GoldenrodBikeShop, GoldenrodDeptStore1F–6F, GoldenrodDeptStoreB1F, GoldenrodDeptStoreElevator, GoldenrodDeptStoreRoof, GoldenrodFlowerShop, GoldenrodGameCorner, GoldenrodHappinessRater, GoldenrodMagnetTrainStation (railway attendant is finished, keep), GoldenrodNameRater, GoldenrodPPSpeechHouse, GoldenrodPokecenter1F, PokecomCenterAdminOfficeMobile (the Mobile staff become ordinary people with plain lines; the Center and office stay).

1. **Route 34 and the Day-Care.** The man outside and the two Pokémon in the yard, the counter inside (a working Day-Care on Emerald's day care engine, pointed at Crystal's house), the Odd Egg (a special to give it), Officer Keith (a trainer with a scripted outcome), the gate teacher's TM Sweet Scent.
2. **Goldenrod.** The Rocket scout (a story-state talker that matters for area 7), the city's callbacks (Fly point, takeover civilians: read `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` and `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` set by areas 6 and 7), the cooltrainers' hints, the Move Tutor (coin tutor).
3. **Whitney.** `WhitneyCriesScript` (trigger `(8,5)`), then **Whitney's real battle** (Miltank; TM Attract; Plain Badge), gym guide, statue.
4. **Department Store.** Elevator and floor signs (reuse Kanto's elevator script), 5F's trade (Mike, built), 5F's receptionist (Return and Frustration TMs, from the friendship check), vending machines on 6F, the rooftop's clerk (Sunday sale), B1F bargain, the bike shop (the player owns bikes; substitute). The Game Boy people are kept with the joke reworded for a Game Boy Advance (new lines, marked for review).
5. **Game Corner.** Working slot machines reusing Emerald's, the coin vendor and prize room as Kanto's, card flip a marked placeholder. Name Rater (Emerald has one), Happiness Rater (built), flower shop (Floria and the SquirtBottle from the groundwork list, needed for Sudowoodo).
6. **Pokémon Center.** The GS Ball scene triggers `(3,7)`, `(4,7)` are area 9's; the Pokéfan F's item.
7. **Radio Tower, Underground and the rest of the takeover** are area 7's maps; this area only reads `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` and `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` to decide which Goldenrod NPCs stand where.
8. **Routes 35 and 36.** Randy's gift Pokémon on Route 35 (`RandyScript`), Officer Dirk, the Route 36 Sudowoodo (a static battle, level by the shared rule, and the SquirtBottle fetch; **Sudowoodo is the hard gate to Ecruteak and the east**), the Route 36 Rock Smash TM guy (substitute), Arthur of Thursday (weekday special), the Suicune scene on Route 36 (triggers `(20,7)`, `(22,7)`, `FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36`; sets a step of `VAR_JOHTO_SUICUNE_CHASE`).

Gates in: none (open). Gate out: Sudowoodo (holds). Flags handed on: Plain Badge, Sudowoodo fought, SquirtBottle, Suicune step.

### Area 3b: National Park and the Bug-Catching Contest

Prefix `ja3b_`, helpers `helpers/ja3b.lua`, story flags 481–500, vars 62–63 and 73–75. 17 stubs, 0 triggers, 6 scene scripts, 4 callbacks (from `list_johto_stubs.py` for the four maps). Parallel with areas 2 to 6. Its maps were area 3's, so it must not start until told which maps are its own: they are exactly the four below.

Maps: NationalPark, NationalParkBugContest, Route35NationalParkGate, Route36NationalParkGate.

1. **The Bug-Catching Contest.** Ported: playable on any day, once a day, with Crystal's prizes. Ten contestants, a timer, a Bug-type party of one, the judging. Emerald's Safari Zone engine is the nearest relative. The officers' scripts (`Route35OfficerScriptContest`, `Route36NationalParkGateOfficerScript`), the contestants, the explanation sign, and the scene scripts and callbacks that start and end a contest.
2. **National Park.** The remaining stubs: the teacher's item and the Game Boy kid (reworded for a Game Boy Advance; new line, marked for review).

Gates in: none (open). Flags handed on: the contest's once-a-day state. The park's two gates connect Route 35 and Route 36; keep both walkable at all times.

### Area 4: Ecruteak, Burned Tower, Routes 37–39

Prefix `ja4_`, helpers `helpers/ja4.lua`, story flags 156–195, vars 44–46 and 76–78. 33 stubs, 5 triggers.

Maps: Route37, EcruteakCity, EcruteakGym, EcruteakItemfinderHouse, EcruteakLugiaSpeechHouse, EcruteakMart, EcruteakPokecenter1F, EcruteakTinTowerEntrance, WiseTriosRoom, DanceTheater, BillsFamilysHouse, BurnedTower1F, BurnedTowerB1F, Route38, Route38EcruteakGate, Route39, Route39Barn, Route39Farmhouse.

1. **Ecruteak.** The Pokémon Center's Bill and his house (Bill and the Eevee gift: every gift Pokémon is built, so keep it), the Itemfinder man (substitute if owned), the history book, Lugia speech house (its radio becomes text), the callbacks (Fly point, grandpa objects).
2. **Burned Tower.** The rival battle on 1F `(11,9)` (`TRAINER_JOHTO_RIVAL1_3_*`; the object is scripted), Eusine (clock-dependent; kept as Crystal has it), the fall to B1F, `ReleaseTheBeasts` trigger `(10,6)`: the scene plays as in Crystal and the three beasts flee; sets `FLAG_JOHTO_STORY_BEASTS_RELEASED`. Raikou and Entei do not roam and nothing is built for them: they are simply gone for now. Do not place them anywhere; Sasha will decide where later.
3. **Dance Theater.** The five kimono girls' battles and Surf (substitute), the Tin Tower sage who blocks the stairs (triggers `(4,7)`, `(5,7)` in `EcruteakTinTowerEntrance`) until the Clear Bell is rung, and the Wise Trio (`WiseTriosRoom`, trigger `(7,4)`).
4. **Morty.** The gym guide, statue (the invisible floor is the map), **Morty's real battle** (Ghost; TM Shadow Ball; Fog Badge).
5. **Routes 37–39.** Sunny of Sunday (weekday special), the fruit trees (groundwork), Moomoo Farm: the twins and Miltank (`MoomooScript`, `PlaySlowCry`), the dairy farmer's milk (`PlaceMoneyTopRight`), the Snore TM (substitute).

Gate in: Sudowoodo (area 3; the hard gate). Gate out: the Tin Tower sages, which reopen with the Clear Bell (area 7). Flags handed on: Fog Badge, beasts released, Eusine met.

### Area 5: Olivine, Cianwood, Routes 40–41

Prefix `ja5_`, helpers `helpers/ja5.lua`, story flags 196–225, vars 47–48 and 79–81. 26 stubs, 4 triggers.

Maps: OlivineCity, OlivineCafe, OlivineGoodRodHouse, OlivineGym, OlivineHouseBeta, OlivineLighthouse1F–6F, OlivineMart, OlivinePokecenter1F, OlivinePort, OlivinePortPassage, OlivinePunishmentSpeechHouse, OlivineTimsHouse, Route40, Route41, CianwoodCity, CianwoodGym, CianwoodLugiaSpeechHouse, CianwoodPharmacy, CianwoodPhotoStudio, CianwoodPokecenter1F, ManiasHouse, PokeSeersHouse.

1. **Olivine.** The rival scene `(13,12)`, `(13,13)` (a talk in Crystal), the Café sailor and Strength (substitute), the Good Rod guru (substitute), Tim's trade (built), the Pokémon Center's happiness NPC (built), the port (the Fast Ship stays shut: the sailors and the walk-up trigger `(7,15)` stay as they are, marked).
2. **Lighthouse and Cianwood's Pharmacy.** Climb to 6F, Jasmine explains Amphy (`EVENT_JASMINE_EXPLAINED_AMPHYS_SICKNESS`), the Pharmacy gives the Secret Potion (key item from the groundwork list), cure Amphy (`PlaySlowCry`), Jasmine returns to her gym. Crystal has Jasmine fight only after this: **Jasmine's real battle** (Steel; TM Iron Tail; Mineral Badge; ace 68).
3. **Silver Wing.** An NPC in Cianwood or Olivine, which you choose, gives the Silver Wing after Jasmine's badge (new short line, marked for review). Area 9's Whirl Islands read it.
4. **Cianwood.** The Suicune-and-Eusine scene `(11,16)`, **Chuck's real battle** (TM DynamicPunch; Storm Badge), the gym guide in the Pokémon Center, the Photo Studio (the framed-picture screen described in the systems table; a small engine piece, **do it last in the area**), the Pokéseer (not covered by a decision: port it if it needs no new engine, otherwise leave a marked stub and list it), Mania's Shuckle, Chuck's wife and Fly (substitute).
5. **Routes 40–41.** Monica of Monday (weekday special), the swimmers, the Route 40 gate to the Battle Tower (postgame). Whirl Islands entrances are area 9's maps; Route 41's whirlpools are the gate.

Gate in: open (Surf is held; Ecruteak's gate is Sudowoodo). Flags handed on: Storm and Mineral Badges, Secret Potion, Silver Wing, Suicune step.

### Area 6: Mahogany, Rocket base, Lake of Rage

Prefix `ja6_`, helpers `helpers/ja6.lua`, story flags 226–275, vars 49–52 and 82–84. 35 stubs, **45 triggers** (the base's 22 exploding-trap tiles and its cameras).

Maps: Route42, Route42EcruteakGate, MountMortar1FInside, MountMortar1FOutside, MountMortar2FInside, MountMortarB1F, MahoganyTown, MahoganyGym, MahoganyMart1F, MahoganyPokecenter1F, MahoganyRedGyaradosSpeechHouse, TeamRocketBaseB1F, TeamRocketBaseB2F, TeamRocketBaseB3F, LakeOfRage, LakeOfRageHiddenPowerHouse, LakeOfRageMagikarpHouse, Route43, Route43Gate, Route43MahoganyGate.

1. **Route 42 and Mt. Mortar.** The Suicune scene `(24,14)`, the fruit trees, Mt. Mortar's Karate King's Tyrogue (`MountMortarB1F`, `givepoke`), Mortar's internal waterfalls and rocks (Waterfall, Strength and Rock Smash are held).
2. **Lake of Rage.** Lance's scene (the Red Gyarados is a static encounter, hidden from the player's first visit by the fisherman's story; Crystal Lv 30, here band + 5), Wesley of Wednesday (weekday special), the Magikarp length rater (built, with its prize), the Hidden Power house (TM Hidden Power, Emerald's TM10).
3. **Mahogany Town.** The Rage Candy Bar scene `(19,8)`, `(19,9)`, the Mart's secret door to the base (`MahoganyMart1F`: the owners, Lance and Dragonite appear), the fisherman who blocks the gym until the base is cleared (`FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM`, `_EAST`), the Whirlpool giver stand-in **moves to Lance** in the base (`TeamRocketBaseB2F`, HM09; keep the bag-and-PC check and `FLAG_DITTO_RECEIVED_HM09`).
4. **Team Rocket's base.** Entrance switch, B1F cameras and traps (30 triggers; ported as scripts, a scripted fight each), B2F: the three Electrodes (static), the transmitter, the executive, Lance heals, the locked doors and passwords from B3F, the rival's scene on B3F `(8,10)` (a conversation in Crystal, no battle), Murkrow's story flag. Beating the base sets `FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED` and starts the takeover (`FLAG_JOHTO_STORY_ROCKET_TAKEOVER`).
5. **Pryce.** **Real battle** (Ice; TM Icy Wind; Glacier Badge, which Whirlpool needs). The gym guide and statue.
6. **Route 43 and its gates.** The Rocket toll gate and the Sludge Bomb officer (substitute TM), the Mahogany gate, the Route 43 fruit tree.

Gate in: Ecruteak, which is behind Sudowoodo; the Dark Cave back door holds (walked `jbypass_1`, `jbypass_6`). Gate out: Mahogany Gym until the base falls; the Radio Tower takeover starts when the base is cleared. Flags handed on: base cleared, Glacier Badge, Whirlpool received, Red Gyarados, Lance's story.

### Area 7: Radio Tower takeover, Goldenrod Underground

Prefix `ja7_`, helpers `helpers/ja7.lua`, story flags 276–315, vars 53–55 and 85–87. 23 stubs, 4 triggers. Starts after area 6 sets its flag and after area 3 has merged.

Maps: RadioTower1F–5F, GoldenrodUnderground, GoldenrodUndergroundSwitchRoomEntrances, GoldenrodUndergroundWarehouse.

1. **Before the takeover.** 1F: the receptionist, the Lucky Number man (weekday special; no radio, so the number is text), the Radio Card woman (radio is dropped: drop her gift or make it plain text and report which); 2F: Buena and her password show (text only), her prize receptionist; 3F: gym guide, the cooltrainer F's gift, the card-key slot; 4F: DJ Mary's gift; the black belt who blocks the 2F stairs (check Crystal's meaning of `FLAG_JOHTO_HIDE_RADIO_TOWER_BLACKBELT_BLOCKS_STAIRS`).
2. **Takeover.** Rockets swap with civilians in Goldenrod City and the tower on `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` (hide-flag swaps in areas 3 and 7's maps are set by this area's script), the Underground: the haircut brothers (money specials), merchants, the basement door and key, the three switches and the emergency switch, the rival battle at `(19,4)`, `(19,5)` (the Underground rival), the warehouse's Director.
3. **Top of the tower.** The fake director `(0,3)`, the Rocket boss `(16,5)`, the Director's Clear Bell (key item from the groundwork list; sets `FLAG_JOHTO_STORY_GOT_CLEAR_BELL`). **The through-line:** Giovanni is the boss fight in the tower's top office and escapes afterwards; Viridian Gym stays locked until the Kanto return. He uses a Kanto Giovanni trainer entry re-levelled for Johto. Propose the team in your report for Sasha's review; do not invent more detail than that. His lines are new: draft them short from route.md's outline, marked for review. Beating the tower sets `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED`, which opens Blackthorn Gym.
4. Elevator buttons, the card key.

Flags handed on: tower cleared, Clear Bell, takeover state.

### Area 8: Ice Path, Blackthorn, Dragon's Den

Prefix `ja8_`, helpers `helpers/ja8.lua`, story flags 316–355, vars 56–58 and 88–90. 19 stubs, 1 trigger.

Maps: Route44, IcePath1F, IcePathB1F, IcePathB2FMahoganySide, IcePathB2FBlackthornSide, IcePathB3F, BlackthornCity, BlackthornGym1F, BlackthornGym2F, BlackthornMart, BlackthornPokecenter1F, BlackthornDragonSpeechHouse, BlackthornEmysHouse, MoveDeletersHouse, DragonsDen1F, DragonsDenB1F, DragonShrine, Route45, Route46, DarkCaveBlackthornEntrance.

1. **Route 44 and the Ice Path.** Boulders are already placeholders; Crystal's B1F puzzle is not ported (CLAUDE.md). The player owns Strength, so it stays optional; report if you port it.
2. **Blackthorn.** The nerds who block the gym until the Radio Tower is cleared, the black belt, Santos of Saturday (Spell Tag; weekday special), Emy's trade (built), the Move Deleter (a special Kanto already ported), the two grandfathers at the Den, the callbacks (Fly point, gym blockers).
3. **Clair.** The gym (the pits need boulders, not placed: status.md, small known bugs), **Clair's real battle** (Dragon; Rising Badge; ace 72) and the TM DragonBreath. Crystal sends the player to the Dragon's Den for a test before Clair gives the badge; keep it.
4. **Dragon's Den.** The elder's quiz in the Dragon Shrine (Dratini gift: `DragonShrineElder1Script`), the water pool and rival scene (`DragonsDenB1FRivalScript`, a conversation in Crystal), the Dragon Fang, Clair's TM scene `(19,30)`, **HM10 Rock Climb** from the elder with the eighth badge (already placeholder-given; make it Crystal-faithful in the shrine; keep the bag-and-PC check and `FLAG_DITTO_RECEIVED_HM10`).
5. **Routes 45–46 and Dark Cave** (Blackthorn entrance): the pharmacist's gift, Route 45's Camper, Route 46's trees. Route 46 ↔ Route 29 gate stays the one-way shortcut.
6. **Closing Johto.** Crystal has no scene here. This game does: after Clair, Elm gives the third starter (level and form by the same rule as the first, area 1; propose where Elm stands in your report; if it means editing `ElmsLab`, area 1's map, do it as a labelled script after area 1 has merged and one agent at a time). The rival's starter egg is NOT part of this brief: it comes after the last battle with him, on the Kanto return.

Flags handed on: Rising Badge, Rock Climb received, Johto closed.

### Area 9: Tin Tower, Whirl Islands, the legendaries

Prefix `ja9_`, helpers `helpers/ja9.lua`, story flags 356–395, vars 59–61 and 91–93. 6 stubs, 0 triggers, 4 callbacks. Starts after areas 2, 3, 4, 5, 6, 7 and 8 have merged (it needs the flags and edits their maps last).

Maps: TinTower1F–9F, TinTowerRoof, WhirlIslandB1F, WhirlIslandB2F, WhirlIslandCave, WhirlIslandLugiaChamber, WhirlIslandNE, WhirlIslandNW, WhirlIslandSE, WhirlIslandSW. Plus these labelled scripts in other areas' maps (only after those areas merged, one agent at a time): `IlexForest` shrine, `KurtsHouse`, `AzaleaTown` trigger `(9,6)`, `Route34IlexForestGate` check, `GoldenrodPokecenter1F` triggers `(3,7)`, `(4,7)`.

1. **Tin Tower.** `TinTower1FSuicuneBattleScript`, the beasts on 1F (Suicune; Raikou and Entei's objects are not placed here, see item 3), the Wise Trio's sages, the **Rainbow Wing** (after the eighth badge, once all three beasts have been met, caught or not; key item from the groundwork list), the stairs, Ho-Oh on the roof (static; `TinTowerHoOh`).
2. **Whirl Islands.** Four islands, the cave and the pit floors (Whirlpool, Johto badge 7), Lugia's chamber, which reads the **Silver Wing** that area 5 hands out.
3. **Raikou, Entei, Suicune.** Suicune is Crystal's chase: Route 36 (area 3), Cianwood (area 5), Route 42 (area 6), Tin Tower; the meeting at the tower is unchanged. Raikou and Entei do not roam, and where they will be placed is not decided: do not place them or invent a spot, and list them in your report as waiting on that decision.
4. **Celebi.** The GS Ball appears at Goldenrod's Pokémon Center once the Radio Tower is cleared (`FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED`); Kurt checks it and opens the shrine in Ilex Forest; the scene from the past (Giovanni leaving his son) is new text written from route.md's one-line brief, short, marked for review; then the catch.
5. Levels: Suicune and Ho-Oh keep Crystal's if higher, else top of band + 5, at the Clair stage. Raikou and Entei's levels wait on where they are placed.

**The one open point (needs Sasha's confirmation):** the Rainbow Wing needs all three beasts "met". Raikou and Entei count as met at the Burned Tower scene unless Sasha says otherwise. Script it that way and list it in the report.

Out of this brief: Route 28, Mt. Silver, the Fast Ship and the Battle Tower (see below).

### Dependency order

- **Groundwork first (the lead):** the town map and Fly, the time and weekday specials with the morning and night wild tables, the new TMs and key items, and Apricorns, balls and fruit trees. The Groundwork section is filled in as each merges.
- **Step 1:** area 1 alone, or alongside areas 2, 3, 4 (they do not read area 1's flags except the starter var, which exists).
- **Step 2 (parallel, up to six at once):** areas 2, 3, 3b, 4, 5, 6. Area 3b is parallel with 2 to 6; it starts only when told its maps, which are the four listed above.
- **Step 3:** area 7 (needs area 6's base flag and area 3's maps merged).
- **Step 4:** area 8 (needs area 7's tower flag).
- **Step 5:** area 9 (needs every earlier flag; edits shared labels in areas 2, 3 and 4).
- Then the whole-Johto pass: re-run `check_johto_reach.py` with each badge state, play the leg end to end with a chained set of tests (as `ke2e_*` did for Kanto), merge to `main` by pull request.

Per-gate cross-checks to hand over between areas: the Route 30 flag and blocker (area 1), the Slowpoke Well, the Azalea Gym and the Ilex blocker (area 2), Sudowoodo and the SquirtBottle (area 3), the Clear Bell (area 7 to areas 4, 9), the beasts (area 4 to areas 6, 8, 9), the Radio Tower flag (area 7 to areas 8, 9), the Silver Wing (area 5 to area 9).

### Postgame, not in this brief

Route 28, Route28SteelWingHouse, SilverCave* (Outside, Pokecenter1F, Room1–3, ItemRooms; Red in `SilverCaveRoom3` is a level 100 static trainer), BattleTower* (Outside, 1F, Elevator, Hallway, BattleRoom), Route40BattleTowerGate, FastShip1F, FastShipB1F and the three cabin maps: 19 maps, 18 stubs, 4 triggers. The postgame gets its own plan after the Hoenn return. The League gate keeps Route 28 shut until the Hoenn league. The Fast Ship stays shut for now; its fate is decided then.

## Appendix: the busiest maps

From `python3 tools/ditto/list_johto_stubs.py`. Maps with 5 or more stubs, or 8 or more triggers, in the area that owns them: `GoldenrodGameCorner` 13 stubs (area 3), `Route36NationalParkGate` 13 (3b), `ElmsLab` 8 stubs and 8 triggers (1), `PlayersHouse2F` 7 (1), `Route36` 7 (3), `OlivinePort` 6 (5), `TeamRocketBaseB2F` 6 stubs and 9 triggers (6), `IlexForest` 6 (2), `TeamRocketBaseB1F` 2 stubs and 30 triggers (6), `GoldenrodDeptStore5F` 5 (3), `GoldenrodUnderground` 5 (7), `GoldenrodUndergroundSwitchRoomEntrances` 5 (7), `RuinsOfAlphResearchCenter` 5 (2), `KurtsHouse` 5 (2), `AzaleaTown` 5 (2), `EarlsPokemonAcademy` 5 (1), `CherrygroveCity` 5 (1), `Route30` 5 (1), `LakeOfRage` 5 (6). The full per-map list is the output of the tool; do not copy it here, it will go stale.
