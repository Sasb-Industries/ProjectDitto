# Johto: hand-scripting brief (DRAFT for Sasha to review)

Written 2026-12-20 as a draft. **Nothing here is decided except what design.md and route.md already say.** Everything else is a proposal, and every real choice is listed in "Questions for Sasha before this starts" at the end. Once those are answered, the answers go into design.md and route.md, the brief is edited to match, and one agent per area can start. [status.md](status.md) says which areas are done.

**Update 2026-12-20: Sasha has answered the questions at the end, except Q23 (32 more story variables), which was never asked.** The answers are in design.md's Decided table and win wherever this brief says otherwise. The body below has NOT been edited to match yet: do that first, and remove the question list, before any area agent is given this file.

This is the Johto counterpart of [kanto_scripting.md](kanto_scripting.md), which seven agents used to hand-script Kanto's first visit. Johto is split into nine areas so several can be scripted at once without two agents editing the same map. Each area has its own maps, its own slice of story flags and vars, and its own test prefix. The shared brief applies to every area; the area sections add the specifics. When starting an agent on an area, give it this file and name its area.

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

What the skeleton already placed (do not redo, adapt in place): a no-battle badge-giver in each of the eight gyms (`<Gym>_EventScript_<Leader>`), a stand-in HM09 Whirlpool giver in Mahogany Town (comment says to move it to Lance), HM10 Rock Climb handed out in the Dragon Shrine, four stand-in rocks in `IcePathB2FMahoganySide`, the League gate's two guards in `VictoryRoadGate` (seven Kanto badges for Route 26, the Hoenn league for Route 28), and the railway attendant in `GoldenrodMagnetTrainStation`. Crystal's NPC sprites are stand-ins (`tools/ditto/crystal_gfx_map.py`). Johto has no town map or Fly yet (status.md, known gaps), so every `FlypointCallback` stub is waiting on that.

Per area (the same counts the area sections quote):

| Area | Maps | Stubs | Triggers | Scene scripts | Callbacks |
|---|---:|---:|---:|---:|---:|
| 1 Arrival, New Bark to Violet | 36 | 59 | 19 | 20 | 8 |
| 2 Ruins of Alph, Union Cave, Azalea, Ilex Forest | 33 | 52 | 8 | 21 | 12 |
| 3 Goldenrod, Day-Care, National Park, Sudowoodo | 30 | 81 | 6 | 11 | 15 |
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
| + Whirlpool (Johto badge 7) | 102 | 102 |
| + Rock Climb (Johto badge 8) | 102 | 102 |
| six + Whirlpool + Rock Climb, **if Sudowoodo were cleared** (hypothetical) | 194 (186 without Whirlpool) | |

- **No field moves** (Crystal's own start, search only): 18 maps: New Bark Town and its houses, Route 29, the Route 29–46 gate, Route 46's south half, Cherrygrove and its houses, the south part of Route 30 with the Berry house and Mr. Pokémon's house. Violet is not reached: Route 30 north is shut by Joey and his Zigzagoons and by one cut tree (below). From Route 26 only Route 26, Route 27, the gate and two small houses.
- **With the six arrival field moves: 102 of 230 maps are reached** (search only), the same from either start (Route 26 reaches New Bark Town over Tohjo Falls with Surf and Waterfall). Reached: New Bark to Violet, Sprout Tower, Ruins of Alph, Union Cave, Azalea and Ilex Forest, Goldenrod (city, Department Store 1F–6F and roof, Underground, Radio Tower 1F–2F, National Park) and Routes 26, 27, 29–36, 45 (its south-west pocket) and 46. Per move: Cut alone reaches 83 maps and without Cut only 25 (nothing past Azalea's door, Violet, or Goldenrod); without Surf 84; without Strength 99 (the Omanyte chamber of Ruins of Alph); without Waterfall 97 (the whole Route 26 side and the gate: Route 27's ledge at (30,8) lets the player go from Kanto to New Bark with Surf alone, but going back needs the falls); without Rock Smash 101 (only Route 45's pocket); Flash matters nowhere (Dark Cave is merely dark).
- **The 128 not reached with the arrival moves** (search only): everything east of Route 36 (Routes 37–44, Ecruteak and its Tin and Burned Towers, Olivine, Cianwood, Mahogany, Lake of Rage, Blackthorn, Ice Path, Mt. Mortar, the Whirl Islands, the Battle Tower, Dragon's Den and Shrine) because Sudowoodo shuts Route 36; and behind object gates or places the search cannot enter: the Azalea Gym and Slowpoke Well (Rocket objects at (10,16) and (31,9)), the Radio Tower from 3F up (black belts), Goldenrod's warehouse and basement (the search cannot enter them: a switch or hidden door), the Rocket base, the Fast Ship, Mt. Silver and Route 28 (the League gate guard), and the Battle Tower rooms.
- **The Dark Cave does not open the way east (walked, `jbypass_1`, `jbypass_6`; the search used to say it did).** Route 31 → Dark Cave (Violet side, one Rock Smash rock at (16,14)) → the cave's south-east stairs → Route 46 at (14,6). That strip of Route 46 runs east onto a pocket of Route 45's south-west corner (x 0–5, y 76–87, `jbypass_6`), and nothing else: the ledges at (12..15,11) drop south only, and Route 45's ledges block the way north. The cave's other stairs, (17,1), lead into a sealed pocket of the Blackthorn-side cave (cliff edges all round; its hops only drop into it). And Route 46's door is out of reach from Route 29: the player coming up from Route 29 is on the south half, which cannot climb the ledges (`jbypass_1`, walked at (13,12); the search says the door is unreachable from there) — so in Crystal's order the cave is a one-way trip from Blackthorn to Violet, and from the Route 29 side Violet needs Cut (Route 30, `jbypass_5`), which the search confirms is the only way (search only).
- **Cut alone** reaches Goldenrod (via Ilex Forest, walked, `jbypass_3`). The Farfetch'd puzzle that exists only to reach the Charcoal Master, and his HM, are optional now.
- **Once in Ecruteak** (here: outside the Route 38 gate), Olivine and, with Surf round the whirlpools, Cianwood are open with no Johto badge (walked, `jbypass_2`).
- Strength matters in one place (the Omanyte chamber of Ruins of Alph); Waterfall only for the Route 26/27 link; Flash nowhere (search only).

| Crystal gate | Holds on arrival? | Notes |
|---|---|---|
| League gate: seven Kanto badges, Route 26 | Holds (done, **walked** `kjlink_gate`) | `VictoryRoadGate`; Route 27's ledge from Kanto is decided as kept (search only: Route 26 reaches New Bark with Surf alone, the way back needs Waterfall) |
| Route 30 north of Cherrygrove | **Does not hold** (**walked** `jbypass_5`) | Joey and two Zigzagoons stand in the west corridor at (5,24)–(5,26) (`FLAG_JOHTO_HIDE_ROUTE_30_BATTLE` is clear at new game; nothing sets it yet), and the ledge row beside them drops south only, but Route 30 has a second road (x 12–15) that rejoins at (6..7,5..6); a cut tree at (8,6) closes its north end and the player has Cut. No coordinate trigger is placed, so the player never meets the scene. Talking to Joey shows "Go, RATTATA!" and nothing else. Crystal sets the flag in Elm's Lab (`maps/ElmsLab.asm` line 345); setting it there is still right, but it is not what opens the road. Cut is the only way past (search only: with Rock Smash the Dark Cave from Route 46 is not an alternative) |
| Dark Cave (Route 31 ↔ Route 46) as a back door east | **Holds** (**walked** `jbypass_1`, `jbypass_6`) | From Violet it leads only to Route 46's strip, Route 29, and a pocket of Route 45 (south-west, x 0–5, y 76–87); Blackthorn and the rest of Route 45 stay out of reach. Not reachable from Route 29 (**walked**: ledges (12..15,11); search only: the door itself is unreachable from the south half) |
| New Bark teacher / Elm's "can't leave" | Moot | Crystal stops a player with no Pokémon. This player has a team |
| Violet: Falkner, Sprout Tower (Flash) | Open; Flash moot (search only) | Crystal never gates Route 32 on the badge. It gates one gift: the Route 32 cooltrainer gives a Miracle Seed only with the Zephyr Badge and the Togepi egg |
| Route 32 cooltrainer, Union Cave, Ruins of Alph | Open (search only) | As Crystal |
| Slowpoke Well Rockets block the Azalea Gym | Holds (search only) | Rocket objects with hide flags (`FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS` at (10,16); `FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET` at (31,9) blocks the well's entrance) |
| Ilex Forest Cut tree, Charcoal Master's Cut | **Does not hold** (**walked** `jbypass_3`) | Azalea → forest → Route 34 → Goldenrod, one cut tree at (8,25); the Farfetch'd, apprentice, Charcoal Master, Kurt and lass start hidden |
| Goldenrod, Whitney | Open with Cut (**walked** `jbypass_3`) | Crystal never gates Goldenrod on Azalea; without Cut the search cannot reach it |
| Sudowoodo (Route 36) shuts the way to Ecruteak; SquirtBottle | **Holds** (**walked** `jbypass_4` on Route 36; that nothing else leads to Ecruteak is search only) | The Sudowoodo object (35,9) plugs the one-tile corridor between Violet's half of Route 36 and the Route 37 exit; the Goldenrod half (Route 35, National Park gate) has no way to that exit. Talking to it shows "It's a weird tree. Use SQUIRTBOTTLE?" (a placeholder, no prompt, no battle); nothing moves it. With it cleared the search reaches 186 maps (the rows below that say "if cleared") |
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


The gates that do not hold, in short: **the Route 30 road** (an eastern road past Joey; needs Cut; walked), **the Ilex Forest Cut quest** (walked), and every "HM from an NPC" scene (Sprout Tower's Flash, Ilex's Cut, Dance Theater's Surf, Olivine Café's Strength, Chuck's wife's Fly, the Route 36 Rock Smash TM), which are now optional gifts. The Dark Cave back door and the Sudowoodo block, which the search reported as open, both hold (walked). Once the player is past Sudowoodo, Olivine and Cianwood are open (walked) and everything else beyond is gated only by the objects above (search only).

### Trapped tiles (search only)

`python3 tools/ditto/check_johto_reach.py --trapped [--strict] [--start MAP,x,y] [--with ...]` lists tiles the player can reach but never leave (safe: the start tile, any Pokémon Center 1F, or leaving Johto; `--strict` drops the Centers). Run with no field moves, with `CUT,SURF,ROCK_SMASH`, with the six arrival moves, and with Flash added or dropped, from New Bark Town and from Route 26: **no trapped set in any of them, strict or not** (1,944 states with no field moves, 13,379 with the Kanto arrival three, 14,987 with all six, 15,026 with Whirlpool and Rock Climb; re-run on 2026-12-20 after the arrival-rule fix, which cut the earlier 6,912 / 32,590 / 34,554 because the player no longer stands on door tiles). This is terrain and objects only. There are no triggers or scripts placed yet, so a script that locks the player in (a one-way warp, a door that shuts behind them, an NPC that never steps aside) cannot show here, and whirlpool islands are unreached, not checked. Re-run it as the Johto scripts land. It needed two fixes to run at all after the Kanto doors were added (`DOORS` and the Seafoam fall tiles are cleared for Johto, and the world has an empty `groups`/`lift_entry`).

## Systems Crystal leans on that this game lacks or has not decided

Each of these is a question further down (numbers in brackets). Until Sasha answers, the matching stubs stay stubs.

| System | Where Crystal uses it | What this game has | What it would need |
|---|---|---|---|
| Pokégear: clock, map, radio, phone [Q12] | The first thing Elm gives; all calls; the radio | Nothing: no item, no menu | A key item and a start-menu entry; or drop it |
| Phone calls and rematches [Q12] | Elm's call that sends the player back for the egg, trainers who call to rematch (63 rematch teams skipped), gift calls (a `phone` stub in Bill's house) | Nothing | Phone engine, or each call turned into an in-person scene |
| Radio and the Radio Card [Q12] | Radio Tower, seven radio stubs in houses, Buena's Password, the Poké Flute channel | Nothing | Radio engine, or text-only |
| Time of day [Q13] | Morning, day, night NPC placement, Eusine, Kurt's schedule, wild tables (58 maps differ; only day tables are in) | `src/day_night.c` knows the period in C; **no script command reads it** | A `getTimeOfDay`-style special |
| Day of the week [Q13] | Seven siblings who give a gift on their day (Monica, Tuscany, Wesley, Arthur, Frieda, Santos, Sunny), the Bug-Catching Contest (Tue, Thu, Sat), Lucky Number, Goldenrod's Sunday sale, Union Cave's Lapras on Friday | The RTC chip is read for time; no weekday reaches scripts (verify) | A weekday special, and a decision on whether the player can set the clock (design.md open item 16) |
| Apricorns, Kurt's balls, fruit trees [Q14] | Kurt makes balls from Apricorns (one day each), 23 fruit-tree stubs (berries and Apricorns that regrow daily) | Berries only; no Apricorn items, no Gen 2 balls (Level, Lure, Moon, Friend, Fast, Heavy, Love), design.md says Apricorns and Kurt come along | New items, a ball-making screen, tree script with a regrow timer |
| Bug-Catching Contest [Q15] | National Park, 13 stubs in `Route36NationalParkGate` plus the Route 35 gate: ten contestants, a timer, a Bug-type party of one | Emerald's Safari Zone engine is the nearest relative | Contest mode: swap the party, count steps or time, judge, prizes |
| Eggs [Q16] | Mystery Egg (Elm's aide gives Togepi in Violet), the Day-Care man's Odd Egg, breeding on Route 34 | Emerald's day care and eggs work; no Odd Egg special; the incubator is a design item | `special GiveOddEgg`, the day-care counter pointed at Crystal's house |
| Happiness checks [Q18] | Two Pokémon Center NPCs, the Happiness Rater, a Route 27 house, Goldenrod 5F (Return, Frustration TMs) | A friendship value exists | A "first Pokémon's friendship" special |
| Unown [Q17] | Four sliding-tile puzzles, wall words, the Unown printer, the Research Center's Unown Dex | Wild Unown forms exist | Puzzle screens (engine work), or doors that open by walking in |
| Roamers and swarms [Q9] | Raikou and Entei roam after the Burned Tower; swarms of Dunsparce and Yanma | One roamer (Latias/Latios) and Emerald's mass outbreaks | A second roamer slot, or a different design |
| Decorations, Bank of Mom [Q4, Q20] | The player's room (console, dolls, poster, PC), Mom saves money | Emerald's secret-base decorations are a separate system | Mostly cut or text-only |
| Mobile Adapter [Q20] | Mobile admin office, Battle Tower mobile, Pokéfans | Cut | Remove |
| Game Corner, slots, card flip, coin tutors [Q18] | Goldenrod Game Corner: 13 stubs | Kanto's Game Corner sells coins and works as a prize room; slots are stubs | Reuse Kanto's |
| In-game trades [Q19] | Kyle (Violet), Mike (Goldenrod), Tim (Olivine), Emy (Blackthorn) | Emerald's trade script exists; Kanto left its trades as stubs | Per-trade data |
| Fly and the Johto town map [Q22] | 20-odd `FlypointCallback` stubs | Fly shows Hoenn only | Engine work, not part of this brief |

Gen 2 content with no Gen 3 item or TM form (design.md and status.md already ask about the items): Johto's gym TMs (Mud-Slap, Fury Cutter, Attract, Shadow Ball, DynamicPunch, Iron Tail, Icy Wind, DragonBreath) and key items (SquirtBottle, Secret Potion, Clear Bell, Silver Wing, Rainbow Wing, GS Ball, Mystery Egg, Radio Card, Expansion Card, Basement Key) are mostly new items (`ITEM_BASEMENT_KEY`, `ITEM_CARD_KEY` and `ITEM_COIN_CASE` exist in Emerald; the rest do not). [Q7, Q8]

## Shared brief

Read first, fully: CLAUDE.md, docs/ditto/status.md, docs/ditto/route.md, the Decided table in docs/ditto/design.md, this file's "Questions" section **with Sasha's recorded answers**, tools/ditto/test/README.md, `include/constants/ditto_johto_story.h` (new, see "Flags and vars"), and the Johto section of CLAUDE.md.

### The job

Johto's maps, NPCs, signs, items, ordinary trainers, Marts, Centers and wild Pokémon are in. What is missing is everything that needed a human: the stubs above, plus Crystal's coordinate triggers, scene scripts and map callbacks, which were NOT placed and are only listed as comments in each `scripts.inc`. Crystal's source is at `/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal` (reference: `maps/<Map>.asm` holds each map's scripts, text and events; `constants/event_flags.asm` and `constants/engine_flags.asm` the flags; `data/` the tables). You port your area's set pieces by hand into this engine's script language, faithful to Crystal in behaviour and text unless the rules below say otherwise.

How hand scripts fit the generated maps (CLAUDE.md, Johto section, and the docstring of `tools/ditto/import_crystal_events.py`):
- Generated scripts sit between `@ BEGIN ditto:import_crystal_events` and `@ END ditto:import_crystal_events` in each `scripts.inc`. Never edit inside.
- To take over an object's or sign's script, define its label OUTSIDE the block and re-run `python3 tools/ditto/import_crystal_events.py /Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal`: the importer then stops generating it and keeps the object. The label is Crystal's own with the map's name in front replaced by `<Map>_` (`NewBarkTownRivalScript` becomes `NewBarkTown_RivalScript`).
- Hand-written coordinate triggers (`coord_events`) and signs in `map.json` are kept if their script label is defined outside the block. A hand-written `<Map>_MapScripts` table outside the block replaces the importer's trivial one; **on a Pokémon Center map add `setrespawn` yourself** (the importer prints a note naming the map).
- `HAND_OVERRIDES` in the importer lists the exceptions: the eight gym leaders (`keep`, so the skeleton's hand-made leader stays where Crystal's would be unreachable) and the railway attendant. `DROP_OBJECTS` lists Crystal objects not placed. If you want a Crystal object dropped or moved, add it there and say so in your report.
- Check before relying on it that what you add survives a re-run; if something you need is not preserved, make the importer preserve it (small, careful change, described in your report) rather than working around it. After your work, a re-run of the importer must leave `git status` clean.

### Story rules for Johto in THIS game (they override Crystal where they differ)

- The player arrives from Kanto through the League gate or over Route 27, at about level 55, with the badges and field moves in "What the player holds". Nothing in Johto may assume a new trainer. Where Crystal gives something the player already has (Flash, Cut, Surf, Strength, Fly, Rock Smash TM, Waterfall, Old Rod or Good Rod if owned, a Bicycle, a Pokédex), keep the NPC and the scene but substitute a reward of similar worth, the same way Kanto did (a held item, a TM, a Rare Candy-class item; Kanto's accepted list is in status.md, "Substitute rewards"). List every substitution in your report. The substitution rule is itself Question 6.
- Field moves need the badges in `include/constants/ditto_field_moves.h`. Johto badges are `FLAG_BADGE_JOHTO_1_GET`..`8` in Crystal's order: 1 Zephyr (Falkner), 2 Hive (Bugsy), 3 Plain (Whitney), 4 Fog (Morty), 5 Storm (Chuck), 6 Mineral (Jasmine), 7 Glacier (Pryce, **Whirlpool**), 8 Rising (Clair, **Rock Climb**). HM09 is received once; `FLAG_DITTO_RECEIVED_HM09` and `FLAG_DITTO_RECEIVED_HM10` already exist and the skeleton's givers check the bag and PC before giving it again.
- Levels are fixed per area (`tools/ditto/johto_levels.py`, still a draft: wild 51–54 on arrival rising to 66–69 at Clair, gym aces 58, 60, 62, 64, 66, 68, 70, 72). Gift and static Pokémon use their stage's wild band unless they are legendary (keep Crystal's level if higher, else top of the band + 5). Only Gen 1–3 content (386 species); the Fairy type and Rock Climb are the only exceptions, and any other Gen 6 change is not yours to add.
- Gym leaders: replace the skeleton's badge-without-battle placeholder with a real battle (`trainerbattle_single` against `TRAINER_JOHTO_FALKNER1`, `_BUGSY1`, `_WHITNEY1`, `_MORTY1`, `_CHUCK1`, `_JASMINE1`, `_PRYCE1`, `_CLAIR1`; Crystal's text), set the badge flag, give the TM (see Question 7), mark the gym's trainers defeated as Crystal does, keep Crystal's post-battle lines, and keep the gym guide, statue and sign scripts. Keep the label the skeleton gave the leader (`<Gym>_EventScript_<Leader>`). Leaders and rival teams are first drafts in `tools/ditto/johto_trainer_teams.py`.
- Battle music: Johto battles play Crystal's songs (the importer did it); where Crystal plays a song in a scene, use Crystal's song as it does.
- Rival: text shows `???` today. Until Question 3 is answered, write the rival's lines exactly as the importer generates them and do not invent a placeholder; the rival's battles are `TRAINER_JOHTO_RIVAL1_1_*` to `_4_*` in three starter variants (`_CHIKORITA`, `_CYNDAQUIL`, `_TOTODILE`; check `johto_trainer_teams.py` for which team goes with which player choice).
- The Rocket plot runs as in Crystal, except where the through-line changes it (route.md, beat 3: Giovanni answers the radio call and the player faces him). Question 11.
- Systems that are not built (the table above) stay stubs unless your area section and an answered question say otherwise. Do not build new engine systems; small helpers (a special, a script macro) are fine. Where an unanswered question blocks a piece, leave the stub, keep its marker, and say in your report which question blocks it.
- Roadblocks are Crystal's own, restored faithfully. If one can be bypassed because the player arrives with HMs, say so with the exact bypass and re-run `check_johto_reach.py`; fix it only if the fix is small and obviously right (an extra blocker NPC with a line of dialogue), otherwise report it for a design decision (Question 5).
- Flags and vars: Crystal's `EVENT_*` flags that a generated script already reads exist as `FLAG_JOHTO_*` in `include/constants/ditto_johto_flags.h` (generated: hide flags, item flags; never hand-edit). Crystal's story-state events (`EVENT_BEAT_FALKNER`, `EVENT_GOT_*`, `EVENT_CLEARED_ROCKET_HIDEOUT` and so on) and state Crystal kept in scene vars become flags or vars in YOUR slice of the new `include/constants/ditto_johto_story.h` (see below). Edit only inside your slice and keep within its numeric range. Report how many you used.
- Text: Crystal's wording as the importer converts it (`#` becomes POKé, `<PLAYER>` becomes `{PLAYER}`, lines re-flowed to the message box). Reuse the importer's conversion rather than retyping. Lines must fit the message box.
- Time-of-day and day-of-week conditions in Crystal's scripts: do NOT invent a way to read them. Keep Crystal's condition in a comment, make the script behave as if the condition were always satisfied only if Question 13's answer says so, and otherwise leave it a stub.

### Flags and vars

One agent (or Sasha) creates `include/constants/ditto_johto_story.h` before area 1 starts, modelled on `ditto_kanto_story.h`: `#define JOHTO_STORY_FLAG(n) (DITTO_JOHTO_FLAGS_START + DITTO_JOHTO_FLAGS_BUDGET - 1 - (n))`, counting down from the top of Johto's 1,024-flag budget so story flags never meet the generated ones that count up from the bottom (391 are used today, so 633 are free; keep at least 150 free for what the importer will still generate). Proposed slices of `n`: shared 0–15, area 1 16–55, area 2 56–95, area 3 96–155, area 4 156–195, area 5 196–225, area 6 226–275, area 7 276–315, area 8 316–355, area 9 356–395, postgame reserved 396–440 (441 in all). Vars: the 64 at `DITTO_VARS_START` are Kanto's first 32 (0–31) and Johto's last 32: shared 32–33 (`VAR_JOHTO_STARTER`, `VAR_JOHTO_SUICUNE_CHASE`), area 1 34–36, area 2 37–39, area 3 40–43, area 4 44–46, area 5 47–48, area 6 49–52, area 7 53–55, area 8 56–58, area 9 59–61, spare 62–63 (Question 23 asks whether to add more). Prefer a flag to a var wherever Crystal used a simple yes/no. Every new flag and var costs save space: report the new `SaveBlock1` figure from the build with any change that adds one (adding flags inside the existing 2,048-flag block costs nothing; vars are inside the existing 64).

Shared names, set by the area the comment implies and read by others (do not rename): `FLAG_JOHTO_STORY_GOT_STARTER` (area 1); `VAR_JOHTO_STARTER` (area 1); `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` (Crystal's `EVENT_CLEARED_RADIO_TOWER`, set by area 7, read by areas 8 and 9); `FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED` (Crystal's `EVENT_CLEARED_ROCKET_HIDEOUT`, set by area 6, read by areas 3, 6 and 7); `FLAG_JOHTO_STORY_GOT_CLEAR_BELL` (area 7, read by area 4 and 9); `FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO` (area 3, read by areas 4, 5); `VAR_JOHTO_SUICUNE_CHASE` (each area writes its own step, area 9 reads); `FLAG_JOHTO_STORY_BEASTS_RELEASED` (area 4, read by areas 6, 8 and 9). All are new.

### Verification (this matters as much as the scripts)

`make modern -j4` after every change (use -j4 when other agents are building). Then play your area in the headless harness: `export DITTO_MGBA=/Users/sashajohnson/projects/.ditto-tools/mgba/build/mgba-headless; python3 tools/ditto/test/run.py` (all existing tests must still pass; the existing Johto tests are `kj_*` and `kjt_*`; update ones your content legitimately changes, never by deleting content). Write new tests named with your area's prefix (`ja1_` … `ja9_`, one `test()` per file, helpers in `tools/ditto/test/helpers/ja<N>.lua` with unique names; read the existing helper files first; battle start/win helpers are in `helpers/kanto_trainers.lua`, script running in `helpers/kanto_rival.lua`, walking, surfing and talking in `helpers/kanto.lua` and `hoenn.lua`). Johto-specific helpers already exist in `helpers/johto.lua`, `helpers/kj.lua` and `helpers/kjt.lua`. Johto trainer ids are 1469 and up, so use the second-range trainer-flag helper (`ktrFlag()` in `helpers/kanto_trainers.lua`), not `beaten()` in `helpers/hoenn.lua` (status.md, small known bugs). Use a strong lead, `repel()`, and mark route trainers beaten where a test just needs to walk. For every set piece: play it through with real inputs, assert the resulting flags, items, party and position, check it cannot be repeated or skipped, and take screenshots at each beat and LOOK at them (text overflow, wrong stand-in sprite, NPC in the wrong place, camera or movement glitches). For each roadblock: prove it blocks before its condition and opens after, and re-run `check_johto_reach.py` to see what it does to reachability. For each gym: walk in the door, beat the leader for real (level 100 lead), check badge, TM, and that anything that depends on it opens.

### Ground rules

- You own only the maps listed for your area. Do not edit another area's maps, `tools/ditto/test/lib.lua` or `run.py`, `johto_levels.py`, `johto_trainer_teams.py`, trainer or wild data, or engine files outside what a small helper needs (if you must touch a shared engine file, keep the change tiny and describe it). One agent edits a given map at a time (`map.json` and `map.bin` merge badly). Area 9 and area 2 share one shrine: see the notes there. When working as one of several parallel agents, leave CLAUDE.md and docs/ditto/status.md to whoever is coordinating and put what future sessions must know in your report.
- At most five agents work at once (Sasha's machine). Merge each area as it finishes: build, run all tests, look at its screenshots.
- Never commit .gba files or screenshots. Commit in logical commits on your worktree branch (one per set piece or town is ideal), each message ending with a Co-Authored-By line naming the model you actually are. Do not push or merge.
- Before your final report: merge the branch you started from (other work may have landed), rebuild, re-run `import_crystal_events.py` (must be a no-op) and the full test suite.

### Report

Branch name; a table of every set piece in your area: status (done / stub left, why, which question blocks it), how it was verified; substitutions made; roadblocks and whether each can be bypassed in this game (with `check_johto_reach.py` evidence); flags and vars used; importer changes; test list and results; everything left as a stub in your maps (grep the marker) with a one-line reason each; anything that needs a design decision.

## Areas

Each area lists: test prefix, helper file, its slice in `ditto_johto_story.h`, the maps it owns, and its set pieces in Crystal's order. "Stubs/triggers" are from `list_johto_stubs.py` today. Crystal labels are given so the agent can find the source (`maps/<Map>.asm`).

### Area 1: arrival, New Bark to Violet

Prefix `ja1_`, helpers `helpers/ja1.lua`, story flags 16–55, vars 34–36. Sets the shared `FLAG_JOHTO_STORY_GOT_STARTER`, `VAR_JOHTO_STARTER` and `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE`. 59 stubs, 19 triggers.

Maps: Route26, Route26HealHouse, Route27, Route27SandstormHouse, TohjoFalls, DayOfWeekSiblingsHouse, NewBarkTown, ElmsLab, ElmsHouse, PlayersHouse1F, PlayersHouse2F, PlayersNeighborsHouse, Route29, Route29Route46Gate, CherrygroveCity, CherrygroveEvolutionSpeechHouse, CherrygroveGymSpeechHouse, CherrygroveMart, CherrygrovePokecenter1F, GuideGentsHouse, Route30, Route30BerryHouse, MrPokemonsHouse, Route31, DarkCaveVioletEntrance, Route31VioletGate, VioletCity, VioletGym, VioletKylesHouse, VioletMart, VioletNicknameSpeechHouse, VioletPokecenter1F, SproutTower1F–3F, EarlsPokemonAcademy. (`VictoryRoadGate` is finished; keep its guards.)

1. **Coming over from Kanto.** Route 26 and 27: the arrival text in place of Crystal's "first step into Kanto" triggers on Route 27 `(18,10)`, `(19,10)` (Crystal fires them the other way; adapt, Question 1), the heal house, the Sandstorm House woman (Crystal's happiness check, TM Sandstorm; Question 18), the Day-of-Week Siblings' house.
2. **Home.** The player's old house (`PlayersHouse1F` Mom scene `(8,4)`, `(9,4)`; the neighbour; the bedroom's console, dolls, PC, poster) and the neighbour's house. Who is at home is Question 4; the Pallet precedent is a placeholder stand-in that heals the party and sets the blackout respawn.
3. **Elm's lab.** The opening (Question 1), the three starter balls (`CyndaquilPokeBallScript` and the other two) with the level and form of Question 2, the rival's theft and the cop who asks his name (`CopScript`, `special NameRival`; triggers `(4,5)`, `(5,5)`; Question 3), the aide's Potion and Poké Ball gifts (substitute), the "can't leave" triggers `(4,6)`, `(5,6)`, the Elm's call that Crystal sends over the phone (Question 12), the Mystery Egg errand. **Set `FLAG_JOHTO_HIDE_ROUTE_30_BATTLE` when the starter is taken**, as Crystal does, or Route 30 stays shut. The third ball stays and cannot be taken (route.md: the remaining starter comes from the professor when the region is closed; Question 2 asks when).
4. **Cherrygrove.** The rival battle triggers `(33,6)`, `(33,7)` (`TRAINER_JOHTO_RIVAL1_1_*`), the Guide Gent's tour and map card (the player has a Town Map in Hoenn; substitute), the Mystic Water man, the old man's shop sign. Route 29: the catching tutorial dude (static encounter stub; skip the tutorial battle unless cheap), Tuscany of Tuesday (Question 13).
5. **Route 30, Mr. Pokémon, Route 31.** Joey's scene (`YoungsterJoey_ImportantBattleScript`, the object's script is assigned at run time), the Berry house, Mr. Pokémon's house (Oak's cameo and the Red Scale gift; the Pokédex upgrade Crystal gives is already done in Kanto, so substitute), the mail recipient on Route 31 (TM Nightmare).
6. **Violet.** The Elm's aide with the Togepi egg in the Pokémon Center (`giveegg`; Question 16), Earl's Pokémon Academy, Kyle's house trade (stub, Question 19), Sprout Tower (trainers are placed; Sage Li's Flash HM is a substitute; the rival's conversation on 3F `(11,9)`, no battle), the gym guide, statue, and **Falkner's real battle** (Crystal's Mud-Slap TM, Question 7; Zephyr Badge).
7. **Flags handed on.** Starter, the Route 30 flag, the egg state, Zephyr Badge (area 2's Route 32 cooltrainer reads it and the egg), the rival's name state, and the `VAR_JOHTO_STARTER` that every rival battle in later areas reads.

Gate out: Route 32 (open; one gift gated as above). Gate in: the League gate (done).

### Area 2: Ruins of Alph, Union Cave, Azalea, Ilex Forest

Prefix `ja2_`, helpers `helpers/ja2.lua`, story flags 56–95, vars 37–39. 52 stubs, 8 triggers.

Maps: Route32, Route32Pokecenter1F, Route32RuinsOfAlphGate, RuinsOfAlphOutside, RuinsOfAlphResearchCenter, RuinsOfAlphInnerChamber, and the Aerodactyl, HoOh, Kabuto and Omanyte Chamber, ItemRoom and WordRoom maps, UnionCave1F, UnionCaveB1F, UnionCaveB2F, Route33, AzaleaTown, AzaleaGym, AzaleaMart, AzaleaPokecenter1F, CharcoalKiln, KurtsHouse, SlowpokeWellB1F, SlowpokeWellB2F, IlexForest, IlexForestAzaleaGate, Route34IlexForestGate.

1. **Route 32.** The cooltrainer who gives the Miracle Seed (reads Zephyr Badge and the egg; trigger `(18,8)`), the Slowpoke Tail salesman (trigger `(7,71)`; it ties to Azalea's Rockets), the Roar TM guy (substitute TM), Frieda of Friday (Question 13), the Pokémon Center's fishing guru (Old Rod: substitute if owned).
2. **Ruins of Alph.** The scientist and the Unown Dex scene (triggers `(11,14)`, `(10,15)`), the Research Center (computer, printer, scientists: Unown Dex; Question 17), the four puzzle chambers and word rooms (stubs; Question 17 decides whether the puzzles are ported or the chambers simply open), the Strength rock in the Omanyte chamber, and the item rooms. All 26 Unown must stay obtainable.
3. **Union Cave.** The Friday Lapras on B2F (static, Question 13); trainers are placed.
4. **Azalea.** The rival battle triggers `(5,10)`, `(5,11)` (`TRAINER_JOHTO_RIVAL1_2_*`), the Slowpoke Well Rockets (`FLAG_JOHTO_HIDE_SLOWPOKE_WELL_ROCKETS`, `FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET`), the Slowpoke well B1F–B2F (the Slowpoke with mail, the gym guide's TM), Kurt (rescued, then in his house: Apricorn balls, Question 14; a placeholder that makes no ball is fine until then), the Charcoal Kiln, the white Apricorn tree, **Bugsy's real battle** (TM Fury Cutter, Question 7; Hive Badge). Trigger `(9,6)` (Kurt returns the GS Ball) belongs to the Celebi event; leave it for area 9 (see below).
5. **Ilex Forest.** The Farfetch'd puzzle and the charcoal apprentice (optional now: the player can Cut straight through, Question 5/6), the Charcoal Master's Cut (substitute), the Headbutt TM guy (`TM Headbutt`; Headbutt trees already work), the shrine (area 9 owns the Celebi event; area 2 leaves the script a marked stub). `Route34IlexForestGate` (the teacher's "forest is restless" check belongs to Celebi too).

Gates: nothing is gated on Cut here any more; say what it does to Goldenrod's order. Gates out: Goldenrod (open), Azalea Gym (Rocket objects; they hold). Flags handed on: Crystal's gym-beaten events (new flags in the slice; Kurt, Goldenrod and the Burned Tower read them), the Slowpoke Well cleared.

**Shared-map note with area 9:** `IlexForest`, `KurtsHouse`, `AzaleaTown`, `Route34IlexForestGate` and `GoldenrodPokecenter1F` also carry the Celebi/GS Ball chain (route.md). Area 9 runs last and edits only those labelled scripts, after areas 2 and 3 have merged.

### Area 3: Goldenrod, Day-Care, National Park, Sudowoodo

Prefix `ja3_`, helpers `helpers/ja3.lua`, story flags 96–155, vars 40–43. 81 stubs, 6 triggers. The biggest area; if it is too large, split the National Park and Bug-Catching Contest (about 20 stubs) into an area of its own.

Maps: Route34, DayCare, Route35, Route35GoldenrodGate, Route35NationalParkGate, NationalPark, NationalParkBugContest, Route36NationalParkGate, Route36RuinsOfAlphGate, Route36, GoldenrodCity, GoldenrodGym, GoldenrodBikeShop, GoldenrodDeptStore1F–6F, GoldenrodDeptStoreB1F, GoldenrodDeptStoreElevator, GoldenrodDeptStoreRoof, GoldenrodFlowerShop, GoldenrodGameCorner, GoldenrodHappinessRater, GoldenrodMagnetTrainStation (railway attendant is finished, keep), GoldenrodNameRater, GoldenrodPPSpeechHouse, GoldenrodPokecenter1F, PokecomCenterAdminOfficeMobile (Question 20: probably remove).

1. **Route 34 and the Day-Care.** The man outside and the two Pokémon in the yard, the counter inside, the Odd Egg (Question 16), Officer Keith (a trainer with a scripted outcome), the gate teacher's TM Sweet Scent.
2. **Goldenrod.** The Rocket scout (a story-state talker that matters for area 7), the city's callbacks (Fly point, takeover civilians: read `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` and `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` set by area 7), the cooltrainers' hints, the Move Tutor (coin tutor, Question 18).
3. **Whitney.** `WhitneyCriesScript` (trigger `(8,5)`), then **Whitney's real battle** (Miltank; TM Attract; Plain Badge), gym guide, statue.
4. **Department Store.** Elevator and floor signs (reuse Kanto's elevator script, area 4 of Kanto), 5F's trade (Mike), 5F's receptionist (Return and Frustration TMs; Question 18), vending machines on 6F, the rooftop's clerk (Sunday sale: Question 13), B1F bargain, the bike shop (the player owns bikes; substitute).
5. **Game Corner** (reuse Kanto's coin vendor and prize room; slots and card flip stay stubs; Question 18), Name Rater (Emerald has one), Happiness Rater (Question 18), flower shop (Floria and the SquirtBottle, which is now only needed for Sudowoodo).
6. **Pokémon Center.** The GS Ball scene triggers `(3,7)`, `(4,7)` are area 9's; the Pokéfan F's item.
7. **Radio Tower, Underground and the rest of the takeover** are area 7's maps; this area only reads `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED` and `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` (new) to decide which Goldenrod NPCs stand where.
8. **Routes 35 and 36.** Randy's gift Pokémon on Route 35 (`RandyScript`), Officer Dirk, the National Park gates and the **Bug-Catching Contest** (Question 15), the Route 36 Sudowoodo (a static battle, level by the shared rule, and the SquirtBottle fetch; Question 5 says whether it still gates anything), the Route 36 Rock Smash TM guy (substitute), Arthur of Thursday (Question 13), the Suicune scene on Route 36 (triggers `(20,7)`, `(22,7)`, `FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36`; sets a step of `VAR_JOHTO_SUICUNE_CHASE`).

Gates in: none (open). Gate out: Sudowoodo (does not hold if Question 5 keeps the open world). Flags handed on: Plain Badge, Sudowoodo fought, SquirtBottle, Suicune step.

### Area 4: Ecruteak, Burned Tower, Routes 37–39

Prefix `ja4_`, helpers `helpers/ja4.lua`, story flags 156–195, vars 44–46. 33 stubs, 5 triggers.

Maps: Route37, EcruteakCity, EcruteakGym, EcruteakItemfinderHouse, EcruteakLugiaSpeechHouse, EcruteakMart, EcruteakPokecenter1F, EcruteakTinTowerEntrance, WiseTriosRoom, DanceTheater, BillsFamilysHouse, BurnedTower1F, BurnedTowerB1F, Route38, Route38EcruteakGate, Route39, Route39Barn, Route39Farmhouse.

1. **Ecruteak.** The Pokémon Center's Bill and his house (Bill and the Eevee gift: Kanto already gives an Eevee, so Question 19's "extra source" applies), the Itemfinder man (substitute if owned), the history book, Lugia speech house (a radio, Question 12), the callbacks (Fly point, grandpa objects).
2. **Burned Tower.** The rival battle on 1F `(11,9)` (`TRAINER_JOHTO_RIVAL1_3_*`; the object is scripted), Eusine (clock-dependent; Question 13), the fall to B1F, `ReleaseTheBeasts` trigger `(10,6)`: Raikou and Entei flee and roam (Question 9), sets `FLAG_JOHTO_STORY_BEASTS_RELEASED`.
3. **Dance Theater.** The five kimono girls' battles and Surf (substitute; Question 6), the Tin Tower sage who blocks the stairs (triggers `(4,7)`, `(5,7)` in `EcruteakTinTowerEntrance`) until the Clear Bell is rung, and the Wise Trio (`WiseTriosRoom`, trigger `(7,4)`).
4. **Morty.** The gym guide, statue (the invisible floor is the map), **Morty's real battle** (Ghost; TM Shadow Ball; Fog Badge).
5. **Routes 37–39.** Sunny of Sunday (Question 13), the fruit trees (Question 14), Moomoo Farm: the twins and Miltank (`MoomooScript`, `PlaySlowCry`), the dairy farmer's milk (`PlaceMoneyTopRight`), the Snore TM (substitute).

Gate in: Sudowoodo (see area 3 and Question 5). Gate out: the Tin Tower sages, which reopen with the Clear Bell (area 7). Flags handed on: Fog Badge, beasts released, Eusine met.

### Area 5: Olivine, Cianwood, Routes 40–41

Prefix `ja5_`, helpers `helpers/ja5.lua`, story flags 196–225, vars 47–48. 26 stubs, 4 triggers.

Maps: OlivineCity, OlivineCafe, OlivineGoodRodHouse, OlivineGym, OlivineHouseBeta, OlivineLighthouse1F–6F, OlivineMart, OlivinePokecenter1F, OlivinePort, OlivinePortPassage, OlivinePunishmentSpeechHouse, OlivineTimsHouse, Route40, Route41, CianwoodCity, CianwoodGym, CianwoodLugiaSpeechHouse, CianwoodPharmacy, CianwoodPhotoStudio, CianwoodPokecenter1F, ManiasHouse, PokeSeersHouse.

1. **Olivine.** The rival scene `(13,12)`, `(13,13)` (a talk in Crystal), the Café sailor and Strength (substitute), the Good Rod guru (substitute), Tim's trade (Question 19), the Pokémon Center's happiness NPC (Question 18), the port (the Fast Ship is postgame; the sailors and the walk-up trigger `(7,15)` stay stubs).
2. **Lighthouse and Cianwood's Pharmacy.** Climb to 6F, Jasmine explains Amphy (`EVENT_JASMINE_EXPLAINED_AMPHYS_SICKNESS`), the Pharmacy gives the Secret Potion (new key item), cure Amphy (`PlaySlowCry`), Jasmine returns to her gym. Crystal has Jasmine fight only after this: **Jasmine's real battle** (Steel; TM Iron Tail, Question 7; Mineral Badge; ace 68).
3. **Cianwood.** The Suicune-and-Eusine scene `(11,16)`, **Chuck's real battle** (TM DynamicPunch, Question 7; Storm Badge), the gym guide in the Pokémon Center, the Photo Studio and Pokéseer (specials, Question 18/20), Mania's Shuckle, Chuck's wife and Fly (substitute).
4. **Routes 40–41.** Monica of Monday (Question 13), the swimmers, the Route 40 gate to the Battle Tower (postgame). Whirl Islands entrances are area 9's maps; Route 41's whirlpools are the gate.

Gate in: open (Surf is held). Flags handed on: Storm and Mineral Badges, Secret Potion, Suicune step.

### Area 6: Mahogany, Rocket base, Lake of Rage

Prefix `ja6_`, helpers `helpers/ja6.lua`, story flags 226–275, vars 49–52. 35 stubs, **45 triggers** (the base's 22 exploding-trap tiles and its cameras).

Maps: Route42, Route42EcruteakGate, MountMortar1FInside, MountMortar1FOutside, MountMortar2FInside, MountMortarB1F, MahoganyTown, MahoganyGym, MahoganyMart1F, MahoganyPokecenter1F, MahoganyRedGyaradosSpeechHouse, TeamRocketBaseB1F, TeamRocketBaseB2F, TeamRocketBaseB3F, LakeOfRage, LakeOfRageHiddenPowerHouse, LakeOfRageMagikarpHouse, Route43, Route43Gate, Route43MahoganyGate.

1. **Route 42 and Mt. Mortar.** The Suicune scene `(24,14)`, the fruit trees, Mt. Mortar's Karate King's Tyrogue (`MountMortarB1F`, `givepoke`), Mortar's internal waterfalls and rocks (Waterfall, Strength and Rock Smash are held).
2. **Lake of Rage.** Lance's scene (the Red Gyarados is a static encounter, hidden from the player's first visit by the fisherman's story; Crystal Lv 30, here band + 5), Wesley of Wednesday (Question 13), the Magikarp length rater (a special), the Hidden Power house (TM Hidden Power, Emerald's TM10).
3. **Mahogany Town.** The Rage Candy Bar scene `(19,8)`, `(19,9)`, the Mart's secret door to the base (`MahoganyMart1F`: the owners, Lance and Dragonite appear), the fisherman who blocks the gym until the base is cleared (`FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM`, `_EAST`), the Whirlpool giver stand-in **moves to Lance** in the base (`TeamRocketBaseB2F`, HM09; keep the bag-and-PC check and `FLAG_DITTO_RECEIVED_HM09`).
4. **Team Rocket's base.** Entrance switch, B1F cameras and traps (30 triggers, Question 21), B2F: the three Electrodes (static), the transmitter, the executive, Lance heals, the locked doors and passwords from B3F, the rival's scene on B3F `(8,10)` (a conversation in Crystal, no battle), Murkrow's story flag. Beating the base sets `FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED` and starts the takeover (Question 11).
5. **Pryce.** **Real battle** (Ice; TM Icy Wind, Question 7; Glacier Badge, which Whirlpool needs). The gym guide and statue.
6. **Route 43 and its gates.** The Rocket toll gate and the Sludge Bomb officer (substitute TM), the Mahogany gate, the Route 43 fruit tree.

Gate in: the Dark Cave back door (Question 5). Gate out: Mahogany Gym until the base falls; the Radio Tower takeover starts when the base is cleared. Flags handed on: base cleared, Glacier Badge, Whirlpool received, Red Gyarados, Lance's story.

### Area 7: Radio Tower takeover, Goldenrod Underground

Prefix `ja7_`, helpers `helpers/ja7.lua`, story flags 276–315, vars 53–55. 23 stubs, 4 triggers. Starts after area 6 sets its flag and after area 3 has merged.

Maps: RadioTower1F–5F, GoldenrodUnderground, GoldenrodUndergroundSwitchRoomEntrances, GoldenrodUndergroundWarehouse.

1. **Before the takeover.** 1F: the receptionist, the Lucky Number man (Question 13), the Radio Card woman (Question 12); 2F: Buena and her password show, her prize receptionist (Question 12); 3F: gym guide, the cooltrainer F's gift, the card-key slot; 4F: DJ Mary's gift; the black belt who blocks the 2F stairs.
2. **Takeover.** Rockets swap with civilians in Goldenrod City and the tower on `FLAG_JOHTO_STORY_ROCKET_TAKEOVER` (new; hide-flag swaps in areas 3 and 7's maps are set by this area's script), the Underground: the haircut brothers (money specials), merchants, the basement door and key, the three switches and the emergency switch, the rival battle at `(19,4)`, `(19,5)` (the Underground rival), the warehouse's Director.
3. **Top of the tower.** The fake director `(0,3)`, the Rocket boss `(16,5)`, the Director's Clear Bell (new key item; sets `FLAG_JOHTO_STORY_GOT_CLEAR_BELL`). **The through-line**: Giovanni answers the radio call and the player faces him (route.md, beat 3; Question 11). Beating the tower sets `FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED`, which opens Blackthorn Gym.
4. Elevator buttons, the card key.

Flags handed on: tower cleared, Clear Bell, takeover state.

### Area 8: Ice Path, Blackthorn, Dragon's Den

Prefix `ja8_`, helpers `helpers/ja8.lua`, story flags 316–355, vars 56–58. 19 stubs, 1 trigger.

Maps: Route44, IcePath1F, IcePathB1F, IcePathB2FMahoganySide, IcePathB2FBlackthornSide, IcePathB3F, BlackthornCity, BlackthornGym1F, BlackthornGym2F, BlackthornMart, BlackthornPokecenter1F, BlackthornDragonSpeechHouse, BlackthornEmysHouse, MoveDeletersHouse, DragonsDen1F, DragonsDenB1F, DragonShrine, Route45, Route46, DarkCaveBlackthornEntrance.

1. **Route 44 and the Ice Path.** Boulders are already placeholders; Crystal's B1F puzzle is not ported (CLAUDE.md). Decide with the importer's author whether to port it; the player owns Strength so it is optional.
2. **Blackthorn.** The nerds who block the gym until the Radio Tower is cleared, the black belt, Santos of Saturday (Spell Tag; Question 13), Emy's trade (Question 19), the Move Deleter (a special Kanto already ported), the two grandfathers at the Den, the callbacks (Fly point, gym blockers).
3. **Clair.** The gym (the pits need boulders, not placed: status.md, small known bugs), **Clair's real battle** (Dragon; Rising Badge; ace 72) and the TM DragonBreath. Crystal sends the player to the Dragon's Den for a test before Clair gives the badge; keep it.
4. **Dragon's Den.** The elder's quiz in the Dragon Shrine (Dratini gift: `DragonShrineElder1Script`), the water pool and rival scene (`DragonsDenB1FRivalScript`, a conversation in Crystal, Question 3), the Dragon Fang, Clair's TM scene `(19,30)`, **HM10 Rock Climb** from the elder with the eighth badge (already placeholder-given; make it Crystal-faithful in the shrine; keep the bag-and-PC check and `FLAG_DITTO_RECEIVED_HM10`).
5. **Routes 45–46 and Dark Cave** (Blackthorn entrance): the pharmacist's gift, Route 45's Camper, Route 46's trees. Route 46 ↔ Route 29 gate stays the one-way shortcut.
6. **Closing Johto.** Crystal has no scene here. This game does: the third starter from Elm, the rival's egg, and any "Johto is closed" beat are Question 2's.

Flags handed on: Rising Badge, Rock Climb received, Johto closed.

### Area 9: Tin Tower, Whirl Islands, the legendaries

Prefix `ja9_`, helpers `helpers/ja9.lua`, story flags 356–395, vars 59–61. 6 stubs, 0 triggers, 4 callbacks. Starts after areas 2, 3, 4, 5, 6, 7 and 8 have merged (it needs the flags and edits their maps last).

Maps: TinTower1F–9F, TinTowerRoof, WhirlIslandB1F, WhirlIslandB2F, WhirlIslandCave, WhirlIslandLugiaChamber, WhirlIslandNE, WhirlIslandNW, WhirlIslandSE, WhirlIslandSW. Plus these labelled scripts in other areas' maps (only after those areas merged, one agent at a time): `IlexForest` shrine, `KurtsHouse`, `AzaleaTown` trigger `(9,6)`, `Route34IlexForestGate` check, `GoldenrodPokecenter1F` triggers `(3,7)`, `(4,7)`.

1. **Tin Tower.** `TinTower1FSuicuneBattleScript`, the beasts on 1F (Raikou, Entei, Suicune: hide-flags `FLAG_JOHTO_HIDE_TIN_TOWER_1F_*`), the Wise Trio's sages, **Rainbow Wing** (Crystal: after the Elite Four and the three beasts; Question 8), the stairs, Ho-Oh on the roof (static; `TinTowerHoOh`).
2. **Whirl Islands.** Four islands, the cave and the pit floors (Whirlpool, Johto badge 7), Lugia's chamber and **Silver Wing** (Crystal gives it in Pewter City; Question 8).
3. **Raikou, Entei, Suicune.** The roam (Question 9) and the chase: Route 36 (area 3), Cianwood (area 5), Route 42 (area 6), Tin Tower. The final catch.
4. **Celebi.** The GS Ball (Goldenrod Pokécenter; Crystal's delivery is a Mobile Adapter event, so this is new design, Question 10), Kurt's check, the shrine in Ilex Forest, the scene from the past (Giovanni leaving his son; new text written to route.md's one-line brief), then the catch. Question 10.
5. Raikou, Entei and Suicune levels: keep Crystal's if higher, else top of band + 5; all three at the Clair stage.

Out of this brief: Route 28, Mt. Silver, the Fast Ship and the Battle Tower (see below).

### Dependency order

- **Step 0 (one agent, before anything):** create `ditto_johto_story.h`; answer Questions 1–4 (area 1 needs them); decide Question 22 if Fly is wanted during the first visit.
- **Step 1:** area 1 alone, or alongside areas 2, 3, 4 (they do not read area 1's flags except the starter var, which exists from step 0).
- **Step 2 (parallel, up to five):** areas 2, 3, 4, 5, 6.
- **Step 3:** area 7 (needs area 6's base flag and area 3's maps merged).
- **Step 4:** area 8 (needs area 7's tower flag).
- **Step 5:** area 9 (needs every earlier flag; edits shared labels in areas 2, 3 and 4).
- Then the whole-Johto pass: re-run `check_johto_reach.py` with each badge state, play the leg end to end with a chained set of tests (as `ke2e_*` did for Kanto), merge to `main` by pull request.

Per-gate cross-checks to hand over between areas: the Route 30 flag (area 1), the Slowpoke Well and the Azalea Gym (area 2), the Sudowoodo and SquirtBottle (area 3), the Clear Bell (area 7 to areas 4, 9), the beasts (area 4 to areas 6, 8, 9), the Radio Tower flag (area 7 to areas 8, 9).

### Postgame, not in this brief

Route 28, Route28SteelWingHouse, SilverCave* (Outside, Pokecenter1F, Room1–3, ItemRooms; Red in `SilverCaveRoom3` is a level 100 static trainer), BattleTower* (Outside, 1F, Elevator, Hallway, BattleRoom), Route40BattleTowerGate, FastShip1F, FastShipB1F and the three cabin maps: 19 maps, 18 stubs, 4 triggers. The League gate keeps Route 28 shut until the Hoenn league. The Fast Ship runs to Vermilion in Crystal and design says "no boat or cutscene travel between regions" (Question 21 asks what to do).

## Questions for Sasha before this starts

Each question has options and a recommendation. Everything not already in design.md or route.md is here; nothing below is a rule until answered. "Johto" means this game's first visit to Johto.

**A. The story at the start**

1. **How does Johto begin?** In Crystal a player with a new starter errands for Elm: take the Mystery Egg to Mr. Pokémon. This player is a veteran coming home: route.md says their family came from Johto, and Kanto's opening was Oak greeting them as Norman's child.
   - (a) Elm greets them the same way (Norman or Oak sent word), asks them to look into a theft and a strange egg, and the Mr. Pokémon trip stays as the first task. *(recommendation: keeps Crystal's first hour and its Togepi egg)*
   - (b) Elm gives the starter and the trip is dropped; the egg arrives at Violet as in Crystal.
   - (c) A shorter homecoming scene, no errand, the rival scene moves to Cherrygrove.
2. **The Johto starter and the egg.** Kanto's starter came at level 30 in its middle form. Johto's players arrive at about 55.
   - (a) Final form at level 55 (Meganium, Typhlosion, Feraligatr), a strong gift that makes early Johto easy.
   - (b) Middle form at level 40 and it evolves soon after (Bayleef, Quilava, Croconaw). *(recommendation: matches Kanto's "middle form" decision)*
   - (c) Lowest form at a high level, which makes it lag.
   Also: when does the rival's starter-egg and the professor's third starter arrive: after the last Silver battle, after Clair, or when the player returns to Kanto? *(recommendation: the third starter from Elm when the player leaves Johto for the last time, after Clair; the egg after the last rival fight)*
3. **The Johto rival.** Crystal's rival is named by the player ("what is the thief's name?") and is Giovanni's son, and he is the Johto rival (design.md: each region's rival stays in their region). The text shows `???` today (status.md open question).
   - (a) Named by the player, like Kanto's, at the cop scene in Elm's lab (needs a second saved name, 8 bytes; save usage is SaveBlock2 98%, so this needs checking). *(recommendation, if the bytes fit)*
   - (b) A fixed name, "Silver", as in Gold and Silver, no save cost.
   - (c) A fixed name of Sasha's choosing.
   Do the rival's scenes stay as Crystal has them: four battles (Cherrygrove, Azalea, Burned Tower, Goldenrod Underground: `TRAINER_JOHTO_RIVAL1_1` to `_4`) and conversations at New Bark, Sprout Tower, Olivine, the Rocket base and the Dragon's Den? His later fights (Victory Road, and Crystal's Mt. Moon and Indigo ones, `RIVAL1_5`, `RIVAL2_*`) belong to the Kanto return. *(recommendation: yes)*
4. **The player's old house in New Bark.** Route.md says the family moved to Littleroot. Who is at home?
   - (a) An empty house with a keepsake and the bed as the blackout respawn, like Pallet's stand-in. *(recommendation)*
   - (b) Mom has come back for a visit and heals the party (Crystal's Mom, with the bank dropped).
   - (c) A relative or neighbour lives there.
   Should the bedroom's console, dolls and poster stay (flavour only)? *(recommendation: keep as text, drop the decoration system)*

**B. The order of Johto**

5. **The open back doors.** *(Corrected 2026-12-20, twice: the terrain search first said Rock Smash opens the Dark Cave route from Route 31 to Ecruteak, Olivine, Mahogany, Lake of Rage and Blackthorn. Real walks (`tests/jbypass_*.lua`) refuted that and the search was fixed (the game walks the player one step south of a door they arrive on). What holds now, **walked**: the Dark Cave leads only to Route 46's strip, Route 29 and a pocket of Route 45 (`jbypass_1`, `jbypass_6`), and Sudowoodo holds (`jbypass_4`). What is open on arrival, **walked**: Route 30's east road with one Cut (`jbypass_5`), the Ilex Forest to Goldenrod with one Cut (`jbypass_3`), and, once in Ecruteak, Olivine and Cianwood with Surf (`jbypass_2`). **Search only**: with the six arrival moves 102 of 230 maps are reached (none east of Route 36); with Sudowoodo cleared, 186 (194 with Whirlpool). So the two blockers in (a) are not needed for the Dark Cave; whether to keep Sudowoodo as the one gate is still the question.)* Kanto closed its main gaps with FireRed-style blockers (design.md, "Kanto's story order").
   - (a) Put a Crystal-style blocker at the Violet end of the Dark Cave (a man guarding the way, with a line explaining it, lifting after the second or third Johto badge) and keep the Sudowoodo block on Route 36. *(recommendation: same approach as Kanto, one gate for both back doors)*
   - (b) Leave Johto open and rely on the levels (the "soft wall" in design.md). Gym order becomes the player's choice.
   - (c) Block only the way into Ecruteak (a story reason, such as the Burned Tower closed).
   Whichever is chosen, the Ilex Forest Cut quest and the Sudowoodo scene become optional unless something else stops the player.
6. **What the NPCs give instead of an HM the player already has.** Cut (Ilex Charcoal Master), Flash (Sage Li), Surf (Kimono girls), Strength (Olivine Café sailor), Fly (Chuck's wife), Rock Smash (a TM from Route 36), and Waterfall (Crystal's Ice Path ball, not placed).
   - (a) Same rule as Kanto (a held item or TM of similar worth; the list is in status.md). *(recommendation)*
   - (b) Each NPC gives a TM or move-tutor offer for a move the HM teaches.
   - (c) They say the move needs its badge and give nothing.
7. **Gym TMs and Johto's key items that Gen 3 lacks.** Johto's gym TMs are Mud-Slap, Fury Cutter, Attract, Shadow Ball, DynamicPunch, Iron Tail, Icy Wind and DragonBreath. Several have no TM in Emerald's list, and the key items (SquirtBottle, Secret Potion, Clear Bell, Silver Wing, Rainbow Wing, GS Ball, Radio Card, Expansion Card) do not exist yet.
   - (a) Add new TM and key items for all of them. *(recommendation: all are Gen 2 content, which the game allows; needs a free-slot check)*
   - (b) Give each leader the nearest existing TM and describe it in the leader's text.
   - (c) Make the missing moves move-tutor moves instead.

**C. Legendaries and the plot**

8. **Silver Wing and Rainbow Wing.** Both are to be handed out inside Johto (route.md). In Crystal the Silver Wing is a gift in Pewter City, and the Rainbow Wing comes only after the Elite Four and after catching Raikou, Entei and Suicune.
   - (a) Silver Wing from a Cianwood or Olivine NPC after Jasmine's badge; Rainbow Wing after the eighth badge and meeting all three beasts (caught or not). *(recommendation)*
   - (b) Both come from the Wise Trio / Tin Tower sages, Silver Wing as the reward for the Tin Tower climb, the other after Clair.
   - (c) Both at Blackthorn after Clair, so Ho-Oh and Lugia are the end of the leg.
9. **Raikou and Entei roaming.** Emerald's roamer system carries one roamer (Latias/Latios).
   - (a) Add a second roamer slot and let both beasts roam Johto (and only Johto, Fly being region-limited). *(recommendation, most faithful)*
   - (b) Fixed places: one beast per route the player has not yet crossed, each catchable where it stands, no chase.
   - (c) Only one of them roams, the other waits in the Burned Tower.
10. **Celebi, the GS Ball and the shrine.** route.md: Kurt opens the shrine once Rocket is beaten in Johto; Celebi shows a scene about Giovanni and his son, then can be caught. In Crystal the GS Ball exists only through a Mobile Adapter event (`GS_BALL_AVAILABLE` in `maps/GoldenrodPokecenter1F.asm`), so its arrival here is new design.
   - (a) The GS Ball arrives at Goldenrod's Pokémon Center after the Radio Tower is cleared; Kurt and the shrine follow; the Celebi scene is written to route.md's one-line brief. *(recommendation)*
   - (b) Later, after the eighth badge.
   - (c) After the Kanto return, so Giovanni's scene lands near his last stand.
11. **Giovanni at the Radio Tower.** route.md says he "answers the radio call". In Crystal the boss is a Rocket executive's voice.
   - (a) Giovanni stands in the Radio Tower office on 5F as the boss fight, using Kanto's Giovanni team, and escapes at the end (Viridian Gym stays locked until the return). *(recommendation)*
   - (b) He is a voice on the radio and the executive is the fight.
   - (c) He is the Mahogany base's boss and the tower stays Crystal's.
   Who writes his lines: Sasha, or the area 7 agent from route.md's outline for approval?

**D. Systems Crystal depends on**

12. **Pokégear, phone and radio.** Crystal gives a Pokégear that phones the player and plays radio shows.
   - (a) Drop the phone and the radio. Each call's reward becomes an in-person scene or is dropped; the Pokégear is not given. The radio houses and the Radio Tower shows (Buena's password, the Poké Flute channel) become text. *(recommendation: smallest, and leaves the 63 trainer rematches out as today)*
   - (b) A Pokégear item with a clock and a map only (no phone, no radio).
   - (c) Port the phone (calls, rematches, gifts) and a radio with a few shows. A real engine job.
13. **Time of day and day of the week.** No script can read either today. Crystal uses them for morning/day/night NPCs, seven siblings' gifts, the contest, a Friday Lapras and a Sunday sale.
   - (a) Add scripts that read the period and the weekday, and keep the events. Needs design.md open item 16 (can the player set the clock). *(recommendation: day and night first; weekdays follow if the contest stays)*
   - (b) Keep the events but always on (the siblings each stand there every day, the Lapras always, the sale always).
   - (c) Drop time-based events.
   This also decides whether Johto's wild Pokémon get morning, day and night tables (an open question in status.md).
14. **Apricorns, Kurt and fruit trees.** design.md: they come along. 23 trees, seven balls, and one new item class.
   - (a) Port as Crystal: Apricorns are fruit-tree items that regrow daily, Kurt turns one into a ball in a day; add the seven Gen 2 balls.
   - (b) Same, but Kurt makes the ball instantly and the trees regrow every day. *(recommendation: matches design.md)*
   - (c) Trees give berries only; Kurt sells the balls.
   design.md already says Kurt makes balls instantly, so (b) is the recorded decision unless Sasha says otherwise.
15. **The Bug-Catching Contest.** About 20 stubs; Emerald's Safari engine is the nearest relative.
   - (a) Port it with a fixed prize list, runnable any day with a once-a-day cooldown. *(recommendation)*
   - (b) As Crystal, Tue, Thu and Sat only (needs Question 13a).
   - (c) Drop it; give the prizes (Sun Stone, Everstone, Gold Berry) somewhere else.
16. **Eggs.** Elm's aide gives Togepi's egg at Violet; the Day-Care man gives an Odd Egg; Route 34's Day-Care breeds.
   - (a) All three: Emerald's day care on Route 34, an Odd Egg gift (a random Gen 2 baby) and the Togepi egg; the incubator (design.md) is separate. *(recommendation)*
   - (b) Togepi only; the Odd Egg is dropped.
   - (c) Neither egg, a Togepi is given outright.
17. **The Ruins of Alph.** Four sliding-tile puzzles open the chambers; Unown words on the walls.
   - (a) Port the four puzzles, a real piece of engine work. Delivers the full Alph and the Unown Dex. *(recommendation only if there is engine time; otherwise b)*
   - (b) The chambers are open, the puzzles are skipped, the Unown Dex lists are filled by catching. The player loses the puzzles but not any Pokémon.
   - (c) Defer the puzzles after 1.0.
18. **Smaller Crystal systems.** Happiness checks (five NPCs, Return and Frustration TMs), the Game Corner (slots and card flip), coin tutors, the Name Rater, the Happiness Rater, the Pokéseer, the photo studio, the Magikarp rater, Mom's bank.
   - (a) Port the ones with a rewards (the happiness TMs, Magikarp's prize, the Name Rater) and leave slots, card flip and the photo studio as stubs, as Kanto did. *(recommendation)*
   - (b) Port all.
   - (c) Remove the useless ones (photo studio, Mom's bank, mobile office).
19. **In-game trades and one-off Pokémon gifts.** Kyle, Mike, Tim, Emy (trades); Eevee from Bill, a Shuckle, a Tyrogue, Dratini, Aerodactyl's research and so on. Kanto left trades as stubs and left "a later source" open for the second fossil and the second Hitmon.
   - (a) Keep every gift (they are obtainable Pokémon), port the four trades once the 386 checker says which are needed. *(recommendation)*
   - (b) Port the trades now.
   - (c) Leave the trades as stubs for 1.0.
20. **Cuts.** Mobile Adapter content (the Pokécom office, Battle Tower mobile), the Unown printer, the photo studio's printing, the Gameboy-check kids and Carrie's Gameboy Color question in the Department Store. Mystery Gift is already cut.
   - (a) Remove all of them from the maps (talkers become plain text). *(recommendation)*
   - (b) Leave the objects as flavour text.

**E. Scope and engine**

21. **The Rocket base's traps and cameras, and the postgame.** The base has 22 exploding-trap tiles and eight cameras; the postgame (Route 28, Silver Cave, Red, Battle Tower, Fast Ship) is 19 maps.
   - (a) Port the traps and cameras as scripts (a scripted fight each); leave the postgame for a separate brief after the Hoenn return. *(recommendation)*
   - (b) Simplify the base (traps off), same postgame.
   - (c) Include the postgame now.
   For the Fast Ship specifically: it sails Olivine to Vermilion, against "no boat travel between regions". Keep it as a postgame optional building, or cut it?
22. **Fly and the Johto town map.** Fly shows Hoenn only; every Johto Fly point stub waits for it. Fly is region-limited.
   - (a) Build the town map and Johto Fly before area 1 starts, so every town's callback can be finished. *(recommendation)*
   - (b) After the first visit; every Fly point stays a stub.
   - (c) Never; Fly stays Hoenn's (against design.md).
23. **More vars.** The 64 vars at `DITTO_VARS_START` leave Johto 32, tight for nine areas. Adding vars costs 2 bytes each of SaveBlock1 (2,020 free).
   - (a) Add 32 more (64 bytes). *(recommendation)*
   - (b) Stay at 32 and use flags wherever possible.
24. **Leaders' teams and levels.** `johto_levels.py` and `johto_trainer_teams.py` are drafts waiting from the previous review (status.md): accept as the base for this work, or change first? Gym aces 58–72 with Crystal's 2–4 Pokémon each. *(recommendation: accept and tune after the playthrough)*

## Appendix: the busiest maps

From `python3 tools/ditto/list_johto_stubs.py`. Maps with 5 or more stubs, or 8 or more triggers, in the area that owns them: `GoldenrodGameCorner` 13 stubs (area 3), `Route36NationalParkGate` 13 (3), `ElmsLab` 8 stubs and 8 triggers (1), `PlayersHouse2F` 7 (1), `Route36` 7 (3), `OlivinePort` 6 (5), `TeamRocketBaseB2F` 6 stubs and 9 triggers (6), `IlexForest` 6 (2), `TeamRocketBaseB1F` 2 stubs and 30 triggers (6), `GoldenrodDeptStore5F` 5 (3), `GoldenrodUnderground` 5 (7), `GoldenrodUndergroundSwitchRoomEntrances` 5 (7), `RuinsOfAlphResearchCenter` 5 (2), `KurtsHouse` 5 (2), `AzaleaTown` 5 (2), `EarlsPokemonAcademy` 5 (1), `CherrygroveCity` 5 (1), `Route30` 5 (1), `LakeOfRage` 5 (6). The full per-map list is the output of the tool; do not copy it here, it will go stale.
