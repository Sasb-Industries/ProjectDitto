# Project Ditto

A Game Boy Advance game built on the `pret/pokeemerald` decompilation. The goal is one game spanning Hoenn, Kanto (with the Sevii Islands) and Johto, with a single authored story route and all 386 Gen 1–3 Pokémon obtainable in one solo playthrough.

## Start here

Read [docs/ditto/status.md](docs/ditto/status.md) first in every new session. It says where the project stands, what was in flight, what to do next, and which decisions are waiting. Then read the files it lists.

The work in progress is hand-scripting Kanto; its brief is [docs/ditto/kanto_scripting.md](docs/ditto/kanto_scripting.md).

Keep the docs current as you work; nothing important may live only in a chat:

- When work lands that changes what status.md says (something finished, a new gap found, the next step changed), update status.md in the same commit.
- When Sasha decides something, record it in design.md or route.md in the same sitting. An idea Sasha likes but has not committed to goes in ideas.md.
- When a tool, importer or engine rule changes, update the matching section of this file.

## Design docs

Decisions made so far, and the questions still open for the group, live in [docs/ditto/design.md](docs/ditto/design.md). The story route, region links, field-move schedule and legendaries are detailed in [docs/ditto/route.md](docs/ditto/route.md); ideas that are liked but not committed are in [docs/ditto/ideas.md](docs/ditto/ideas.md). Read them before proposing design changes; do not treat an open question or an idea as decided.

## Build and run

Requires devkitARM (`DEVKITARM=/opt/devkitpro/devkitARM`) and libpng.

```bash
make modern -j$(sysctl -n hw.ncpu)   # builds pokeemerald_modern.gba
open -a mGBA pokeemerald_modern.gba  # play it
```

- Always use `make modern`. Plain `make` needs the legacy agbcc compiler and tries to match the original ROM byte-for-byte, which no longer applies once we change anything.
- A full build takes about 45 seconds; incremental builds are a few seconds.
- After changing a tileset or graphics file, if the result looks stale, run `make tidymodern` and rebuild.
- "It builds" is the minimum bar for every change. For anything visible, also load the ROM in mGBA and look.
- In-game tests play the built ROM in a headless emulator: `python3 tools/ditto/test/run.py` (setup and helpers in [tools/ditto/test/README.md](tools/ditto/test/README.md)). Run them after changing a gate, link, field move or placeholder, add a test for anything new on the story route, and look at the screenshots they save in `build/ditto-test/`.
- `DITTO_TEST_HOOKS` in `include/config.h` compiles in the hooks those tests drive. Comment it out for a release build.

## Hard rules

- Never commit ROM files (`*.gba`), saves or build output. `.gitignore` already covers them; do not override it.
- Only Gen 1–3 content: 386 species, no later-gen Pokémon, moves, abilities or Megas. The decided exceptions are the Fairy type and the move Rock Climb (HM10). Which Fairy moves and other Gen 6 type changes come with Fairy is still open in the design doc, so ask before adding any.
- Levels are fixed per area and authored along the story route. Do not add runtime level scaling.
- One person or agent edits a given map at a time. `map.json` and `map.bin` merge badly.
- Kanto and Sevii content is ported from `pret/pokefirered`, keeping FireRed tilesets for now. Johto is converted from `pret/pokecrystal`, keeping Crystal's own tiles for now. Port layouts faithfully; redesign comes later. The Sevii Islands are not imported yet.

## Save-file space

The build prints memory usage. `SaveBlock1` is 87% used (13852 of 15872 bytes, 2020 free), `SaveBlock2` 98% and `PokemonStorage` 94%. Every new flag, variable or saved struct costs save space, so report the new usage figures from the build output with any change to them. ROM space is not a concern (44% of 32 MB used).

- Mystery Gift, Wonder Cards/News, Mystery Events, ram scripts, the e-Reader (its Enigma Berry falls back to the default), external Colosseum/Box event data and the duplicate Pokédex seen flags were cut to make room, so saves from before the cut are invalid. Do not bring them back.
- New regions' flags come from `DITTO_FLAGS_START` (0xEE0, 2048 flags, to 0x16DF) in `include/constants/flags.h`. They are unnamed there: allocate in order from the start, naming them in a generated or per-region header, and check what is already taken first.
- Trainer ids may go up to `MAX_TRAINERS_COUNT - 1` (2271). Ids from 864 up get their flags from a second range after the daily flags; always use `TRAINER_FLAG(id)`, never `TRAINER_FLAGS_START + id`.
- Story vars: `DITTO_VARS_START` (0x4100, 64 vars) in `include/constants/vars.h`, allocated the same way. Emerald's unused flags and vars can still be reused too.

## Where things are

| What | Where |
|---|---|
| Map headers, events, connections, scripts | `data/maps/<MapName>/map.json`, `scripts.inc` |
| Map tile grids | `data/layouts/<LayoutName>/map.bin`, `border.bin`; index in `data/layouts/layouts.json` |
| Map list and groups | `data/maps/map_groups.json` |
| Tilesets | `data/tilesets/`, `src/data/tilesets/` |
| Wild encounters | `src/data/wild_encounters.json` |
| Trainers and their parties | `src/data/trainers.h`, `src/data/trainer_parties.h` |
| Species stats, evolutions | `src/data/pokemon/species_info.h`, `src/data/pokemon/evolution.h` |
| Moves | `src/data/battle_moves.h` |
| Flags and variables | `include/constants/flags.h`, `include/constants/vars.h` |
| Engine code | `src/`, headers in `include/` |

The `.inc` files beside each `map.json` (`header.inc`, `events.inc`, `connections.inc`) are generated by the build. Edit `map.json`, never those.

## Maps and Porymap

Humans edit maps in Porymap (open this folder as the project). Agents edit the same files directly: `map.json` is plain JSON, and `map.bin` is a grid of 16-bit little-endian values, one per tile, with the metatile id in the low 10 bits, collision in the next 2 and elevation in the top 4.

Our own tooling goes in `tools/ditto/` and is written in Python (needs Pillow).

- `render_map.py <MapName> out.png [--grid] [--collision] [--scale N]` draws a map as the game would, with warps in blue and NPCs in yellow. Use it to look at a map before and after editing it; `--grid` gives tile coordinates for placing events.
- `render_world.py <SeedMap> out.png [--px N] [--json f]` stitches a region's outdoor maps into one overhead picture by following map connections (seeds: `LittlerootTown`, `PalletTown`, `NewBarkTown`). `render_route_map.py` puts the three on one canvas and draws the story route, gyms, links and gates over them (`docs/ditto/overview/world_route.jpg`); its `LEGS`, `GYMS` and `GATES` tables are edited by hand when the route changes.
- `import_frlg.py <pokefirered checkout>` imports the Kanto mainland; `import_frlg_wild.py` adds its wild Pokémon. See below.
- `import_crystal.py <pokecrystal checkout>` imports Johto. See below.
- `convert_crystal_music.py <pokecrystal checkout>` converts Crystal's 102 songs to GBA songs (`MUS_GSC_*`, in `sound/songs/gsc/`) in their original Game Boy sound, and writes `crystal_music_map.json`. Run it before `import_crystal.py`, which reads that file.

`tools/ditto/test/` holds the in-game tests.

Still planned: a FireRed-to-Emerald retiler and a checker that every one of the 386 species has an obtainable source.

## Kanto

Kanto's 256 mainland maps (towns, routes, dungeons, interiors) and 51 tilesets were generated by `import_frlg.py`. Tileset symbols are `gTileset_Kanto*`, folders are `data/tilesets/*/kanto_*`, and map groups are `gMapGroup_Kanto*`. Two maps were renamed to avoid clashing with Hoenn: `Kanto_SafariZone_North` and `Kanto_VictoryRoad_1F`.

- `import_frlg.py` brings layouts, tilesets, warps and connections. People, signs, items and their scripts come from `import_frlg_events.py` (below).
- Events: `import_frlg_events.py <pokefirered checkout>` gives every Kanto map FireRed's objects, signs, hidden items and the scripts they need, translated pattern by pattern: item balls, hidden items, signs and plain talkers, trainers (`TRAINER_KANTO_*`, no Vs. Seeker rematches), talkers with a simple flag condition, nurses, marts, cut trees, Rock Smash rocks and boulders. FireRed's `{RIVAL}` becomes `{KANTO_RIVAL}`. Its docstring has the rules; `--check` reports objects in walls or water, objects on warps, undefined scripts, unknown constants and text too wide for the box.
  - Everything else (cutscenes, story-state talkers, gift Pokémon, trades, tutors, roadblocks, the Game Corner and so on) is a stub that shows FireRed's first line and is marked `@ Project Ditto placeholder: needs hand script (<reason>)`. FireRed's map scripts and coord triggers are listed as comments in each `scripts.inc`, not ported.
  - Generated scripts live between `@ BEGIN ditto:import_frlg_events` and `@ END ditto:import_frlg_events` in each `scripts.inc`; do not edit inside. To hand-script an object or sign, define its FireRed script label (renamed as the generated scripts are, usually the same) outside the block: the importer then stops generating it and keeps FireRed's place, sprite, movement, trainer type and hide flag. `HAND_OVERRIDES` in the tool lists the exceptions: a hand script with a different name (a skeleton gym leader or HM giver standing in for a FireRed NPC) and `keep_flag: False` to drop the hide flag. A hand-made object with no FireRed counterpart (script label defined outside the block) survives re-runs too.
  - Flags: Kanto's item, hidden-item and hide flags are `FLAG_KANTO_*` in `include/constants/ditto_kanto_flags.h` (generated), allocated from the start of the Project Ditto flag block. The first 1024 flags of that block are Kanto's (mainland and Sevii); `tools/ditto/import_frlg_events.flags.json` is the append-only allocation manifest, so values never move. A new game sets FireRed's initially hidden NPCs' flags (`data/scripts/ditto_kanto_events.inc`).
  - Re-running it is safe and leaves `git status` clean when nothing changed.
- Levels: `tools/ditto/kanto_levels.py` gives every Kanto map a story stage, and each stage its wild, trainer and gym-ace levels. Every Kanto content tool reads levels from it; tune levels there and re-run the tools. `python3 tools/ditto/kanto_levels.py` checks that all 256 maps have a stage.
- Wild encounters: `import_frlg_wild.py <pokefirered checkout>` writes Kanto's tables (66 maps) into `src/data/wild_encounters.json` as the `gKanto_*` entries at the end of `gWildMonHeaders`, merging FireRed's and LeafGreen's tables and evolving high-level slots. Its docstring has the rules. Re-run it rather than editing `gKanto_*` entries; `--summary` prints what each stage got.
- Trainers exist as data only (no NPCs place them yet): `import_frlg_trainers.py <pokefirered checkout>` generates every FireRed trainer used on a Kanto mainland map, the Elite Four, the champion and the Vs. Seeker rematch variants, then the Sevii Islands' trainers, as `TRAINER_KANTO_<FireRed name>` (ids from 864 in `include/constants/opponents_kanto.h`; parties in `src/data/trainers_kanto.h` and `trainer_parties_kanto.h`; `tools/ditto/frlg_trainer_map.py` maps FireRed's constants to ours). It also ports FireRed's trainer pictures (`TRAINER_PIC_KANTO_*`) and the classes Emerald lacks (`TRAINER_CLASS_KANTO_*`), reusing Emerald's class where the name matches. Beat flags use the second trainer-flag range, so no save space. Re-run it rather than editing the generated files or the blocks marked `ditto:import_frlg_trainers`; `--summary` lists every team, and its docstring has the rules.
- Ordinary trainers keep FireRed's species, evolved and moved to their stage's trainer levels. The gym leaders, Giovanni, the Rocket admins, the rival, the Elite Four and the champion are hand-made in `tools/ditto/kanto_trainer_teams.py`, levels given relative to `kanto_levels.py`; the importer refuses moves a species cannot learn in Gen 3. Viridian Gym, the Elite Four, the champion and the admins are first drafts. Battle music follows FireRed: Kanto and Sevii trainers (`IsKantoTrainerId`, ids 864 to `TRAINERS_SEVII_END`) play `MUS_RG_VS_CHAMPION` (champion), `MUS_RG_VS_GYM_LEADER` (leaders, Elite Four) or `MUS_RG_VS_TRAINER` (everyone else), their encounter music is FireRed's `MUS_RG_ENCOUNTER_*`, and wild battles on Kanto maps (map groups `gMapGroup_Kanto*`) play `MUS_RG_VS_WILD`; see `GetBattleBGM` in `src/pokemon.c`.
- Re-running the importer is safe. It rewrites layouts, tilesets, warps and the blocks marked `ditto:import_frlg` in `src/data/tilesets/*.h` and `data/event_scripts.s`, and keeps each map's `object_events`, `coord_events`, `bg_events` and `scripts.inc`. Do not edit inside the marked blocks, and do not hand-edit Kanto tilesets. A change to an imported `map.bin` or to imported warps must also go in `tools/ditto/map_overrides.py`, which both importers re-apply on every run; otherwise the next import loses it.
- A Kanto secondary tileset only works with the Kanto primary it was built for (`KantoGeneral` outdoors, `KantoBuilding` indoors), because its first 128 tiles and metatiles and its palette 6 are the overflow of that primary. Never pair a Kanto tileset with a Hoenn one.
- Tile animations: `import_frlg.py` ports FireRed's `src/tileset_anims.c` (shoreline, water current and flowers on `KantoGeneral`; fountains in Celadon City and Silph Co.; Celadon Gym's flowers; Vermilion Gym's motorized door) into `src/data/tilesets/kanto_anims.h` (included by `src/tileset_anims.c`), with the frame PNGs copied into each tileset's `anim/` folder and the `InitTilesetAnim_Kanto*` callbacks set in the tileset headers. FireRed's VRAM tile numbers carry over unchanged, because a Kanto secondary starts with the primary's 128 overflow tiles. Re-run the importer rather than editing them. The `kanim_*` tests compare VRAM against the frames, step by step. Mt. Ember's steam waits for the Sevii import.
- Not ported: FireRed door animations, the player's spinning sprite on spinner tiles (the player slides facing one way), and "press A" furniture descriptions.
- Spinner tiles (Rocket Hideout B2F/B3F, Viridian Gym) work as in FireRed: `MB_SPIN_RIGHT/LEFT/UP/DOWN` and `MB_STOP_SPINNING` use the behaviour ids 0x54–0x58 (formerly unused), `import_frlg.py` maps FireRed's to them, and `src/field_player_avatar.c` slides the player (`gPlayerAvatar.lastSpinTile`) until a stop tile, wall, object or warp. `python3 tools/ditto/check_kanto_spinners.py` checks every spinner map for endless slides and softlocks and prints key-press routes (`--map NAME --route sx,sy tx,ty`) for tests; `helpers/kspin.lua` plays them.
- Pokémon Tower ghosts: on `PokemonTower_1F`–`7F`, a wild battle without the Silph Scope is FireRed's unidentified GHOST (`src/ditto_ghost.c`, `include/ditto_ghost.h`): ghost picture and name, no Pokédex entry, the player's Pokémon is too scared to move, balls are dodged, Run always works. The Marowak on 6F (`special StartMarowakBattle`) is the same fight; with the scope it is unmasked as Marowak Lv 41 but still cannot be caught, and winning sets `FLAG_KANTO_STORY_MAROWAK_CALMED`. The state is two bytes in `gDittoGhostBattle`/`gDittoGhostRevealed`, not battle-type bits (Emerald uses FireRed's ghost bits for other things). Tests: `kt_ghost_wild.lua`, `kt_ghost_marowak.lua`, helpers in `helpers/kt_ghost.lua`.
- The player's Kanto home is FireRed's house in Pallet (`PalletTown_PlayersHouse_1F/2F`); a placeholder adult (`OBJ_EVENT_GFX_KANTO_WOMAN_1`, set through `HAND_OVERRIDES` in `import_frlg_events.py`) stands in for Mom, who heals the party. Respawn: the first arrival on `Route21_TidalIsle` (`FLAG_DITTO_SEA_LINK_VISITED` unset) does `setrespawn HEAL_LOCATION_PALLET_TOWN_PLAYERS_HOUSE`, a heal location on the house's 1F at (8, 5); every Kanto Pokémon Center sets its own on entry, replacing it. A blackout there runs `PalletTown_PlayersHouse_1F_OnFrame`, which has Mom say FireRed's line. Tests: `kph_*.lua`.
- Seafoam Islands' boulder puzzle works as in FireRed (`src/ditto_boulders.c`): a Strength boulder pushed onto a hole (a `MB_NON_ANIMATED_DOOR` tile whose warp leads to another Seafoam floor; FireRed's `MB_FALL_WARP` imports as that) falls and is removed, and clears the hide flag of its twin on the floor below. The table `sBoulderHoles` there lists every Seafoam boulder by map and start tile with the flag it reveals (FireRed keeps that flag in the boulder's trainer-type field, which this engine does not). With both boulders in B3F's or B4F's holes the map scripts set `FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT`/`_B4F_CURRENT` and switch to the `*_CURRENT_STOPPED` layouts (`EXTRA_LAYOUTS` in `import_frlg.py` imports them; `setmaplayoutindex`). Falling in from above is recognised by landing tile in the `OnWarp` scripts, because holes here have no fall animation. Route 20 resets the puzzle on each visit until the matching current is stopped. A departure from FireRed (decided 2026-12-20): surfing onto B3F's running current does not end in FireRed's inescapable pocket; stepping onto its last tiles (25..26,18) carries the player down to B4F (27,21) like a fall-in (`CurrentCarriesDown` coord events, tests `ksea_b3f_current_east`/`_west`). Articuno's script is still the placeholder. Tests: `ksea_*.lua`, helpers in `helpers/ksea.lua`.
- Hoenn and Kanto are joined on foot by the sea link: `Route135` (west of Route 106) leads into the cave `TidalHollow_East`/`_Hall`/`_West`, which comes out on `Route21_TidalIsle`, connected to Route 21 North. It needs only Surf. The Route 21 tile change and connection are re-applied by `TILE_PATCHES` and `EXTRA_CONNECTIONS` near the top of `import_frlg.py`.

- Gate checker: `python3 tools/ditto/check_kanto_gates.py` (about 25 s) searches every Kanto map's collision, elevation, ledges, water, currents (waterfalls push south), warps, connections and objects, plus the hand-scripted roadblocks in its `ROADBLOCKS` table and the run-time changes in `DOORS` (a `Door` is tiles that are walls until a trigger tile is reachable or a flag is set: Silph card-key doors, Rocket Hideout barriers, keyed lift and Game Corner poster, Cinnabar Gym lock and quiz doors). It also models MAP_DYNAMIC elevators (every floor the script offers), the Pokémon Mansion statue switch (each floor has an `#on` copy, toggled beside a statue) and Seafoam's stopped-current layouts (`#stopped`, needs Strength). It prints which maps are reachable in each of 17 story states (arrival, then after each Kanto badge in FireRed's order, with `card_key` and `secret_key` added), each gate's first-open state and every early bypass with its path, running each state twice (this game's HMs, FireRed's HM schedule). `--self-check` (69 checks) reproduces results the in-game tests prove, `--state S`, `--paths`, `--reach MAP`, `--list`, `--markdown` and hypothetical `--close-map` / `--close-tile` explore it, and `--trapped` lists tiles the player can enter but never leave (none in Kanto since Seafoam B3F's pocket was removed; the self-check asserts that). It does not model Fly, Teleport, Dig, NPC movement, trainer sight, the Vermilion Gym beams, or boulder pushing exactly (over-approximated); Rock Tunnel needs no Flash (nothing gates on it). Starting Surf onto a boat's tile is blocked. Add a rule to `ROADBLOCKS` (objects/triggers) or `DOORS` (tiles changed at run time) when you script a new roadblock, and re-run it (results in [docs/ditto/kanto_gates.md](docs/ditto/kanto_gates.md)) after changing Kanto maps, gates or the field-move schedule. `check_kanto_spinners.py` treats item balls as blockers until taken (`--ball-taken`). Seafoam B3F's current departs from FireRed (decided 2026-12-20): FireRed's inescapable pocket at (25..26,18..22) does not exist; while the current runs, stepping onto (25,18)/(26,18) (coord events running `SeafoamIslands_B3F_EventScript_CurrentCarriesDown`) carries the player to B4F (27,21) as a fall-in does; tests `ksea_b3f_current_east`/`_west`.

### Kanto NPC sprites

- Object event graphics ids are 16-bit (`graphicsId` in `ObjectEventTemplate` and `ObjectEvent`; both struct sizes are unchanged and static-asserted). Emerald's ids are 0–238, FireRed's ported sprites are `OBJ_EVENT_GFX_KANTO_*` from 239, and the VAR ids start at `OBJ_EVENT_GFX_VARS` (0x1000).
- `tools/ditto/port_frlg_sprites.py <pokefirered checkout>` ports them: PNGs and palettes in `graphics/object_events/{pics,palettes}/kanto/`, data in the blocks marked `ditto:kanto_*` in `src/data/object_events/*.h`, `include/constants/event_objects.h` and `src/event_object_movement.c`. Re-run it rather than editing those blocks. Item balls, cut trees, Rock Smash rocks and boulders always use Emerald's ids, because the engine keys behaviour off them.
- `tools/ditto/frlg_gfx_map.py` (generated by the same tool) maps each FireRed graphics id and movement type to ours. Use it when importing FireRed objects.
- Palettes: OBJ palette slots 2–9 are a pool shared by all NPC palettes, Emerald's and FireRed's, each loaded by tag when a sprite needs it (`AcquireNpcPaletteSlot`). Reflection palettes come from the same pool. At most 8 distinct NPC palettes, reflections included, can be on screen at once (6 on maps that reserve only 8 slots). A typical Kanto screen uses FireRed's 4 plus 1–2 of Emerald's. Past the limit, sprites draw with the wrong colours.

- The Kanto rival is named by the player. Write `{KANTO_RIVAL}` in Kanto text, never `{RIVAL}` (that is the Hoenn rival). A script opens the naming screen with `special NameKantoRival` then `waitstate`. Battles show the saved name for any trainer using a Kanto rival picture.

## Johto

Johto's 230 maps and 34 tilesets were generated by `import_crystal.py` from `pret/pokecrystal` (commit `9ce4c4e`). This covers every Johto town, route, dungeon and interior, plus Routes 26–28, Tohjo Falls, Mt. Silver and the Fast Ship. It does not cover Crystal's Kanto, Indigo Plateau, Victory Road or the cable club, because FireRed's versions are used instead. Tileset symbols are `gTileset_Johto*`, folders are `data/tilesets/*/johto_*`, and map groups are `gMapGroup_Johto*`. Map names are Crystal's (`NewBarkTown`, `ElmsLab`, `Route29Route46Gate`).

- The graphics are Crystal's Game Boy Color tiles in their four original colours, with Crystal's own morning, day and night palettes. They are placeholders until GBA-style Johto tilesets exist.
- Each Crystal block (32×32 px) becomes four metatiles, so Johto maps are twice Crystal's size in each direction. Event coordinates are already in steps and match Crystal's exactly.
- Crystal sets palettes and roof graphics per map, not per tileset. So each Johto primary tileset has one or more secondary "variants" (`gTileset_Johto<Tileset>_<Variant>`) holding the map palettes in slots 6–12, the per-town roof tiles at tile 512, and any metatiles past 512. Only pair a Johto secondary with its own primary.
- Same scope as Kanto: layouts, tilesets, warps and connections only, with empty `scripts.inc` files. Warps to Crystal's Kanto maps loop back onto themselves.
- Besides maps and tilesets, the importer generates:
  - `src/data/tilesets/johto_anims.h`: tile animations. It replays Crystal's animation scripts frame by frame (water, flowers, whirlpools, fountain, cave water, tower pillars, lava).
  - `src/data/tilesets/time_palettes.h`: the morning and night palettes the day/night engine uses for Johto.
  - `src/data/johto_map_names.h`: the name and pop-up frame shown on entering each Johto map.
  - `src/data/johto_field_moves.h`: whirlpool replacement metatiles and Crystal's headbutt tables.
  - The Johto entries in `src/data/region_map/region_map_sections.json`: one map section per town and route (31).
- Map sections double as a Pokémon's one-byte met location. Only 8 values are still free, so dungeons share their town's or route's section and get their own name from `johto_map_names.h` instead.
- Cliff edges: Crystal's one-sided walls (`COLL_UP_WALL` and the like) become `MB_IMPASSABLE_*`. Both engines block crossing that one edge of the tile, in either direction. Only `COLL_UP_WALL` is used, 1,702 tiles on 54 maps.
- Ledges are real Emerald ledges. Crystal puts the hop on the floor tile at the top of a ledge; Emerald puts it on the ledge itself. So the importer turns each hop tile into plain floor and gives the wall tile beside it, in the hop direction, a copy of its metatile with `MB_JUMP_*` (770 tiles). Start and landing tiles are the same as in Crystal. A diagonal hop tile (down-left, down-right) makes two ledges, one below it and one beside it.
- Crystal's own one-way ledge on Route 27, at (30, 8), lets a player coming from Kanto reach New Bark Town with Surf alone, skipping Tohjo Falls. Going from Johto to Kanto needs Waterfall.
- Ice Path: `IcePathB2FMahoganySide` has four fixed rocks at (11, 3), (4, 7), (3, 12) and (12, 13), where Crystal's Strength boulders land. They are placeholders that stop the slide so the ladder to B3F can be reached; the boulder puzzle on B1F is not ported. They use the fossil graphic because the engine lets Strength push anything drawn as `OBJ_EVENT_GFX_PUSHABLE_BOULDER` and Rock Smash break anything drawn as `OBJ_EVENT_GFX_BREAKABLE_ROCK`, whatever its script.
- Field obstacles: cut trees are Emerald cuttable-tree objects with temporary flags (they grow back). Whirlpools need HM09 Whirlpool (`src/ditto_field_moves.c`). Headbutt trees shake out wild Pokémon if a party Pokémon knows Headbutt.
- Music: Johto maps play the converted Gold/Silver songs. Stereo panning and pitch slides are dropped; vibrato and rising volume envelopes are approximated.
- Not ported: palette animations (water shimmer, cave-entrance flicker), a Johto town map (the town map and Fly still show Hoenn), and everything marked as a placeholder in the next section.
- Johto people, signs and items: `import_crystal_events.py <pokecrystal checkout>` is the Johto counterpart of `import_frlg_events.py`. It places Crystal's objects, signs and hidden items on the 230 Johto maps (coordinates already match) and translates simple patterns: item balls (`finditem`), hidden items, signs, plain talkers (`faceplayer`/`opentext`/`writetext`/`closetext`, `jumptext`, text-only standard scripts), Pokémon Center nurses (Emerald's nurse script, plus `setrespawn` at Crystal's spawn point and a `HEAL_LOCATION_JOHTO_*` entry), marts (Crystal's stock from `data/items/marts.asm`, items outside Gen 3 dropped and listed by the tool), Rock Smash rocks and Strength boulders. Cut trees stay the tiles' own objects from `import_crystal.py`. Its docstring has the rules; `--check` reports objects in walls or water, on warps, sharing a tile, undefined scripts, unknown constants and text too wide; `--stats` lists every stub.
  - Everything else is a stub that shows Crystal's first line and is marked `@ Project Ditto placeholder: needs hand script (<reason>)`: scripted trainer battles (Burned Tower's), cutscenes, story-state talkers, gifts and trades, fruit trees, static encounters, time-of-day objects, phone calls, Radio/elevator/Happiness standard scripts, and the standard marts whose stock depends on story state (Cherrygrove). Crystal's coord triggers and map callbacks are listed as comments, not ported.
  - Same block rules as Kanto: generated scripts sit between `@ BEGIN ditto:import_crystal_events` and `@ END`, a label defined outside the block is hand-scripted in place (the importer then keeps the object), and hand-made objects survive re-runs (`HAND_OVERRIDES` in the tool maps the eight gym leaders' Crystal scripts onto the existing placeholder labels). Re-running leaves `git status` clean. `DROP_OBJECTS` lists Crystal objects not placed because a hand-made design replaces them (the League gate's guards); an override with `"keep": True` leaves the hand-made object exactly as it is (the placeholder gym leaders and Goldenrod's rail attendant). A map's `LOCALID_*` numbers come from object order (`include/constants/map_event_ids.h`), and `data/event_scripts.s` does not depend on that header: after objects are reordered, `touch data/event_scripts.s` before building or hand scripts that use a `LOCALID_*` act on the wrong object.
  - Text: Crystal macros become Emerald strings, re-flowed to the 208 px box; Crystal's 2-line `para` pages are merged when they split a sentence. `<PLAYER>` becomes `{PLAYER}`, `#` becomes `POKé`, and `<RIVAL>` is the literal `SILVER`: the Johto rival's name is fixed, with no naming screen and no `{JOHTO_RIVAL}`. Hand scripts write SILVER too.
  - Sprites: `crystal_gfx_map.py` maps each Crystal `SPRITE_*` to the nearest existing graphics id and each movement type to Emerald's. It is a placeholder table; its `WORST` list names the poorest stand-ins (Pokémon with no overworld sprite, the rival, consoles). Keep the 8-palette limit in mind when adding any.
- Johto trainers: `import_crystal_trainers.py <pokecrystal checkout>` generates every Crystal trainer used on a Johto map (292; rematch variants after the first are skipped and listed) as `TRAINER_JOHTO_<CLASS>_<NAME>`, ids 1469 up (`TRAINERS_SEVII_END` to `TRAINERS_JOHTO_END`, 1761; 511 ids left to `MAX_TRAINERS_COUNT`), in `include/constants/opponents_johto.h`, `src/data/trainers_johto.h` and `trainer_parties_johto.h` (plus `tools/ditto/crystal_trainer_map.py`, the Crystal-to-ours table the events importer reads). Beat flags use `TRAINER_FLAG`, so no save space. Re-run it rather than editing generated files; its docstring has the rules, `--summary` lists every team.
  - Species come from Crystal, evolved and re-levelled into the map's stage trainer band from `johto_levels.py` by the Kanto tool's rules. Crystal's custom moves are kept only if Gen 3 can learn them, otherwise the default level-up moves. Classes and pictures are stand-ins in `CLASS_MAP` (10 new classes, no new art).
  - The gym leaders, rival (three starters, four fights each), Rocket executives and Red are in `tools/ditto/johto_trainer_teams.py`: Crystal's species and party size, levels relative to the stage's ace level (rival one above the trainer maximum, Red fixed at 100). All are FIRST DRAFTS for Sasha.
  - `import_crystal_events.py` turns each Crystal `trainer` object into `trainerbattle_single` with Crystal's sight range and texts (244 real, 1 scripted stub left). Time-of-day limits are ignored. Gym leaders stay the hand-made badge placeholders.
  - Music: `GetJohtoTrainerBattleBGM` and `IsOnJohtoMap` in `src/pokemon.c` play Crystal's trainer, leader, rival, Rocket and Red songs and the wild song (day or night) on Johto maps; `PlayTrainerEncounterMusic` maps encounter classes to Crystal's. `IsKantoTrainerId` was off by one (`<=`) and is now `<`.
  - Tests: `kjt_route_trainer`, `kjt_gym_trainer`, `kjt_music` (helpers `kjt.lua`). Tests that walk Johto and are not about trainers call `kjtBeatAll()` first.
  - Flags: `FLAG_JOHTO_*` in `include/constants/ditto_johto_flags.h` (generated) are allocated from the second 1,024 flags of the Project Ditto block (`DITTO_JOHTO_FLAGS_START`, after Kanto's), recorded in the append-only `tools/ditto/import_crystal_events.flags.json`. A new game hides Crystal's initially hidden objects and the extra objects stacked on one tile (`EventScript_DittoJohtoResetMapFlags` in `data/scripts/ditto_johto_events.inc`, called from `new_game.inc`). Rocks use the per-map `FLAG_TEMP_*`, after the cut trees'.
- Johto wild Pokémon: `import_crystal_wild.py <pokecrystal checkout>` writes the `gJohto_*` entries at the end of `gWildMonHeaders` (grass, surf and fishing; Routes 26–28 and Tohjo Falls come from Crystal's Kanto file). It uses Crystal's DAY table only (an engine decision on morning/day/night tables is open), maps Crystal's 7 grass and 3 water slots onto Emerald's 12 and 5 by cumulative chance, applies the Kanto evolution rule, and scales levels into the map's stage range. `johto_levels.py` is the single place Johto levels live (a **first draft** for Sasha to review: every map has a story stage from route.md's order, and each stage a wild band, trainer band and gym ace); `python3 tools/ditto/johto_levels.py` checks that all 230 maps have a stage. The headbutt tables in `src/data/johto_field_moves.h` are written by `import_crystal.py` from the same file. Re-run the tools rather than editing generated entries. Tests: `kj_johto_*.lua` with `helpers/kj.lua`.
- Johto inventory tools: `python3 tools/ditto/list_johto_stubs.py` (`--reasons`, `--map`, `--csv`) counts each map's placeholder stubs, unplaced coord triggers and unported scene scripts; `python3 tools/ditto/check_johto_reach.py` (`--with`, `--start`/`--arrive`, `--flag`, `--unreached`, `--reach`, `--minimal`, `--table`, `--trapped`: none found, `--self-check`: 41 checks reproducing the `jbypass_*`, `johto_*` and `kjlink_*` tests) runs the Kanto gate checker's search over Johto's terrain and objects only (no scripts or triggers), to see which of Crystal's gates hold with given field moves; it adds Johto's door-arrival rule (a warp that ends on a door tile walks the player one step south) and whirlpools (HM09), assumes no story flag unless `--flag` gives it, and its header lists what it does not model, so confirm any "does not hold" with a `jbypass_*` walk. The draft brief for hand-scripting Johto is [docs/ditto/johto_scripting.md](docs/ditto/johto_scripting.md).
- Re-running the importer is safe, with the same rules as Kanto: it rewrites the blocks marked `ditto:import_crystal` and keeps each map's events and `scripts.inc`. It reads both pokecrystal layouts of the tile-animation scripts (`data/tileset_anims.asm`, or `engine/tilesets/tileset_anims.asm`); the local checkout at `2ad961658` gives the same output as `9ce4c4e`.
- Kanto and Johto are joined on foot as in Gold/Silver: a FireRed gatehouse at the west end of Route 22's lower path (doorway at (7, 17)) leads into Crystal's League reception gate (`VictoryRoadGate`), which opens onto Route 26 and Route 28. Its north door, to Crystal's Victory Road, is walled off. A guard in the gate lets the player through to Route 26 only with seven Kanto badges, and another keeps Route 28 shut until the Hoenn league is beaten. The changes are in `tools/ditto/map_overrides.py`.

## Story route skeleton

The route in [docs/ditto/route.md](docs/ditto/route.md) is wired up end to end with placeholders, so its gates can be tested before real content exists.

- Badges: Hoenn's are `FLAG_BADGE01_GET`–`08`; Kanto's and Johto's are `FLAG_BADGE_KANTO_n_GET` and `FLAG_BADGE_JOHTO_n_GET`. Route gates use the `FLAG_DITTO_*` flags. All reuse formerly unused flags.
- Which badge each field move needs is set in one place, `include/constants/ditto_field_moves.h`.
- HM10 Rock Climb: mark a wall with a line in `src/data/ditto_rock_climb_spots.h` or the metatile behaviour `MB_ROCK_CLIMB_WALL`. HM11 Dig: link two soft-ground spots with a line in `src/data/ditto_dig_spots.h`. Both files explain their format. The code is in `src/ditto_field_moves.c`.
- Whirlpool, Rock Climb and Dig spots follow the no-HM-slave rule (HM in the bag, the badge, and a Pokémon that knows or could learn the move). The eight original HMs still need a Pokémon that knows the move.
- Placeholders are marked `@ Project Ditto placeholder:` in their scripts. Kanto's and Johto's gym leaders hand over badges without a battle, and Indigo's guard stands in for the Elite Four. Grep for the marker to find what still needs real content.
- The imports brought maps only, so every original roadblock and event in Kanto and Johto (Snorlax, the Saffron guards, Sudowoodo, the Ilex Forest Farfetch'd and so on) is missing. This is not intended: they all go back in with each region's content, faithful to the originals unless one conflicts with the new story.
- The ROUTE TESTER in Littleroot Town at (10, 17) is a development aid. It gives test Pokémon with the field moves and jumps to the end of any leg with that leg's badges and HMs. Remove it before 1.0.
- Adding HM11 shifted the item ids after it, so save files from before the skeleton are invalid.

## Day and night

`src/day_night.c` changes overworld palettes with the real-time clock. Periods follow Crystal: morning 4:00–9:59, day 10:00–17:59, night 18:00–3:59.

- Johto uses authored palettes from `gTilesetTimePalettes`.
- Hoenn and Kanto outdoor maps get a computed tint, set in `sTints` in `src/day_night.c`.
- To test a period without changing the clock, uncomment `DITTO_FORCE_TIME_OF_DAY` near the top of that file.
- It uses no save space.

## Git

- The repo began as a snapshot of `pret/pokeemerald` at commit `731ad5bfd`, without its history. We do not merge upstream updates; to see why a line of original engine code exists, look at pret's repository.
- No enforced workflow. Use a branch and pull request for large or risky changes; small fixes can go straight to `main`.
