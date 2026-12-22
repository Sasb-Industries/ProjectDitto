# Project Ditto — status and roadmap

Last updated: 2026-12-22.

This is the first file to read in a new session. It says where the project stands, what is in flight, and what to do next. Keep it current: update it in the same commit as any work that changes what is true here. Nothing important should live only in a chat.

Other files to read before working:

| File | What it holds |
|---|---|
| [CLAUDE.md](../../CLAUDE.md) | How to build, test and edit; hard rules; where things are; how each importer works |
| [design.md](design.md) | Every decision made, and the questions still open for the group |
| [route.md](route.md) | The story route, region links, gates, field moves, legendaries, level cap, build order |
| [kanto_scripting.md](kanto_scripting.md) | The brief for hand-scripting Kanto's set pieces: shared rules and seven areas. The current work |
| [johto_scripting.md](johto_scripting.md) | The brief for hand-scripting Johto's story: shared rules, groundwork, and ten areas (nine plus the Bug-Catching Contest). The current work |
| [agent_case_study.md](agent_case_study.md) | How Sonnet and Opus workers do on this project: ledger, levels, stop rules, findings |
| [agent_rules.md](agent_rules.md) | The rules every agent's brief points to |
| [next_steps.md](next_steps.md) | Unfinished steps with the detail a brief needs |
| [questions.md](questions.md) | What waits for Sasha |
| [ideas.md](ideas.md) | Ideas liked but not committed. Do not build from these |
| [tools/ditto/test/README.md](../../tools/ditto/test/README.md) | The in-game test harness: setup, helpers, how to write a test |

## Handoff, 2026-12-22 (read this first)

Sasha's usage was running out, so the running work was closed out. How to go on:

1. `git worktree list` and `git log --oneline -3 <branch>` for each branch below; look for uncommitted work in a worktree before removing it. Agents from the old session no longer run.
2. **`main` and `kanto-first-visit` hold everything finished.** Nothing waits to be merged except `retile-johto` and `retile`, which stay set aside on purpose.
3. **`merge16`** is merged, on `kanto-first-visit` and `main`: 439 of 442 passed, the other three were test faults, fixed and passing.
4. **`merge17`** is merged, on `kanto-first-visit` and `main`: physical/special split, Pokédex pages, trap checker, egg incubator, sleeping, Friday's Lapras, SILVER's rematches, Mewtwo, the Hoenn rival's last battle, the Fairy type and chart, cable trades and battles. 462 of 466 tests passed; the other four expected the old behaviour, were updated and pass, and the Kanto playthrough has a new part 15 (MEWTWO after the SAPPHIRE).
5. **Running since 2026-12-22 (second session)**, one agent each on the branch and worktree of the same name, based on `kanto-first-visit`; nothing of it is merged yet. If an agent was cut off, start a fresh one on its branch with "continue from the commits":

   | Branch | Piece | Numbers it was given |
   |---|---|---|
   | `fairy-moves` | The five Fairy moves, who learns them, TM62 Dazzling Gleam and TM63 Play Rough (changes saves) | |
   | `boss-moves` | Boss moves after the split; Light Ball | |
   | `latis` | The TV news and the roaming Lati at the start of the Hoenn return | flags 580-589 |
   | `small-fixes` | Move category in the Pokédex, no LV. 50 rule in cable battles, closed counters, gift eggs with a full party, Espeon and Umbreon by this game's clock | |
   | `fast-ship` | The Fast Ship, after the credits | flags 590-604, var 86 |
   | `jirachi` | The seven wishes | flags 540-579, vars 87-88 |

   **Then:** replace evolving by friendship (question 89), Johto's Battle Tower (flags 605-614), Trainer Tower (flags 525-539), the leftover quality-of-life items, Mew and Moonlight, the writing pass, a list for question 80. Johto's generated flags leave story slots up to about 624.
6. **How the lead works:** one agent per piece, each in its own worktree and branch, Sonnet at low effort, at most six; rules for them in [agent_rules.md](agent_rules.md). Merge each into a new `mergeN`, build, run its tests, look at the screenshots (`tools/ditto/lead/shots.py <dir> <out.png> <prefix>`), run the full suite, merge into `kanto-first-visit`, update docs, push. Ask Sasha before merging into `main`. **After every batch** run `python3 tools/ditto/lead/agent_cost.py --markdown > docs/ditto/agent_costs.md` and put each agent's cost in its case-study row: Sasha wants costs tracked, the lead's included. If it cannot be measured, tell Sasha.
7. **Sasha's first real playthrough has to wait** until `fairy-moves` and every other piece that changes the save is merged, and questions 79 and 80 have been discussed. Tell Sasha when it is safe.

## Where we are

**For the group:** [overview/README.md](overview/README.md) is a plain-language review document (written 2026-12-20) listing every decision and change with its build status, the story, the region links, and an overhead map of the whole route. Regenerate the map with `tools/ditto/render_world.py` and `render_route_map.py`; update the document when decisions change.

**Phase 1, the route skeleton, is done and on `main`.** The whole story route can be walked with placeholders: three regions joined on foot, every gate, the new HMs, placeholder gym leaders and HM givers, a placeholder railway, and 36 in-game tests.

**Phase 2, Kanto's first-visit content, is in progress.** The data and placement half is done and on `main` (merged from `kanto-content` on 2026-12-19). The hand-scripting half has not started.

### Done in phase 2

- **Save space freed.** Mystery Gift and e-Reader storage are cut. The main save block went from 99% to 87% full. There is room for 1,408 more trainers, a block of 2,048 content flags (`DITTO_FLAGS_START`) and 64 variables (`DITTO_VARS_START`).
- **Wild Pokémon.** All 66 Kanto mainland maps that had wild Pokémon in FireRed have them again, FireRed and LeafGreen merged. Tool: `tools/ditto/import_frlg_wild.py`.
- **The Kanto level table.** `tools/ditto/kanto_levels.py` maps all 256 Kanto maps to a stage with wild, trainer and gym-ace levels. Every Kanto tool reads it. Tune levels there, not in generated data.
- **FireRed's NPC sprites.** 132 ported as `OBJ_EVENT_GFX_KANTO_*`. Graphics ids are 16-bit now. Tool: `tools/ditto/port_frlg_sprites.py`; mapping in `tools/ditto/frlg_gfx_map.py`.
- **Trainers as data.** 468 Kanto mainland trainers (ids 864–1332, including the Elite Four, champion and rematch variants) and 136 Sevii trainers (1333–1468); 803 ids left for Johto. 19 FireRed trainer classes and 61 trainer pictures ported. Parties are re-levelled from `kanto_levels.py`. Tool: `tools/ditto/import_frlg_trainers.py`; hand-built teams for the leaders, Giovanni, the rival, the admins and the league are in `tools/ditto/kanto_trainer_teams.py`; mapping in `tools/ditto/frlg_trainer_map.py`. Two battles were fought and won in the game with the right party, flag and prize money.
- **The Kanto rival's name** is the player's choice: saved (8 bytes), default BLUE, text placeholder `{KANTO_RIVAL}`, shown in battle, set by `special NameKantoRival`. The Oak's lab scene that calls it is not written yet. Cosmetic: the naming screen shows an empty shadow where the player's icon would be.
- **NPCs, signs and items.** `tools/ditto/import_frlg_events.py` placed FireRed's events on all 256 maps: 1,121 objects (319 trainers, 296 talkers, 129 item balls, 14 Mart clerks, 12 nurses, cut trees, rocks, boulders), 260 signs and 112 hidden items, with generated scripts for all of those. Each Pokémon Center is a heal location. 371 of Kanto's 1,024 content flags are used (`include/constants/ditto_kanto_flags.h`, allocated by an append-only manifest); Johto allocates after Kanto's 1,024. Run the tool with `--check` for objects on walls, missing scripts and over-wide text.
- **What the events tool did not do.** 302 stub scripts (369 events) marked `@ Project Ditto placeholder: needs hand script`. Not placed at all: 159 coordinate triggers (listed as comments in each map's `scripts.inc`), 7 clone objects, Game Corner coin items. The seven gym leaders still use the skeleton's badge-without-battle script.
- **Importer fix.** Re-running `import_frlg.py` no longer reorders the map or layout lists.
- **Tests.** 46 of 46 pass, including a real save, reset and continue.

### In flight when this was written

Branch `kanto-first-visit` (off `main`) collects the hand-scripting work. **All seven Kanto areas are merged**, the end-to-end playthrough passes, and Johto has people, items, wild Pokémon and trainers. Nothing is running. As of 2026-12-20, 145 of 145 tests pass on `kanto-first-visit` (pushed, not merged to `main`). Kanto's first visit now waits only on Sasha's play-test before the PR to `main`; Johto's story scripting waits on the questions in johto_scripting.md. 113 tests (108 plus 5 bypass proofs) pass on `kanto-first-visit`.

Merged into `kanto-first-visit` so far (each built, importer re-run a no-op, full suite passing, screenshots checked):
- **Kanto battle music** (2026-12-19). Kanto trainers (ids 864–1469) and wild battles on Kanto maps play FireRed's songs, chosen as FireRed does; encounter music too. Test `kanto_music`. Not tested: encounter music when a trainer spots the player, the champion's song.
- **Area 3, Vermilion** (2026-12-19). Saffron gate guards on Routes 5/6 (`VAR_KANTO_STORY_SAFFRON_GATES`, `FLAG_KANTO_GOT_TEA`), the S.S. Anne ticket check, rival, captain and a simplified departure cutscene (`src/ditto_ss_anne.c`), Fan Club, fishing guru, Route 11 aide, Lt. Surge's trash-can puzzle (`src/ditto_vermilion_gym.c`) and real battle. Tests `ka3_*`. Stubs: three in-game trades, Vs. Seeker, link attendants, Seagallop, Route 5 daycare.
- **Area 2, Route 3 to Misty** (2026-12-19). Magikarp salesman, Miguel and the fossil choice, Cerulean rival, policeman, Rocket grunt (this game's TM28), Bike Shop (no bike), Nugget Bridge, Bill, Misty's real battle. A tile search showed Cerulean shut south and east until Bill's S.S. Ticket, as in FireRed. Tests `ka2_*`.
- **Area 4, Rock Tunnel to Erika** (2026-12-19). Tower rival, Mr. Fuji and the Poké Flute, tea and the Route 7/8 guards, Eevee, vending machines and thirsty girl, Game Corner (clerk sells coins; prize room works; slots are stubs), poster and Rocket Hideout (Lift Key, elevator, Giovanni, Silph Scope), Dept. Store elevator, Erika's real battle. Tests `ka4_*`.
- Merging areas 2–4 conflicted only in shared files (`import_frlg_events.py`, `script_menu.h`, `kanto_gyms.lua`); both sides were kept. The importer now has several hand-merge rules (`HAND_MERGES`, `MERGE_KEEP_FLAG`, `MERGE_KEEPS_HIDE_FLAG`, `HAND_BG`, and "label defined outside the block = hand-scripted in place"); they should be folded into one when Kanto's scripting is done.
- 69 of 69 tests pass after area 4.
- **Area 1, arrival to Brock** (2026-12-19). Oak's lab (Norman's child, rival naming, Lv 30 middle-form starter, the rival takes the strong one, the third ball stays), parcel and National Pokédex (`EnableNationalPokedex`; Birch's postgame upgrade becomes redundant), the old man lying across Viridian's road plus a new gardener NPC closing the Cut bypass round him, Route 22 rival and Boulder Badge guard, Pewter guide, museum and Old Amber, Brock's real battle, and the sea blockade on Route21_South row y=45 (boats at x=5, 8–11, 14, 15; grunts at 12, 13). Tests `ka1_*`. Running Shoes become 2 Rare Candies. Stubs: Pallet house and Mom, Daisy's Town Map, Viridian school, flavour NPCs, tutors, trades.
- **Area 5, Snorlax to Koga** (2026-12-19). Both Snorlax (Poké Flute; Lv 44, set by the lead to the stage's wild band), Route 12–16 aides and gifts, rod brothers, Move Deleter, Secret House (HM03 or 3 PP Ups), Koga's invisible walls and real battle (badge text names Strength, this game's move for badge 5). Safari Zone: walkable for free, the entrance explains the game is not ported. Cycling Road not forced. Tests `ka5_*`.
- **Spinner tiles** (2026-12-19). FireRed's `MB_SPIN_*`/`MB_STOP_SPINNING` ported; the importer maps them; Rocket Hideout B2F/B3F and Viridian Gym now slide. `tools/ditto/check_kanto_spinners.py` proves no endless slide or trapped position on all three maps and prints key-press routes. Tests `kspin_*`. The player's spin animation is not ported.
- 83 of 83 tests pass after these.
- **Area 6, Saffron and Silph Co.** (2026-12-19). Silph's door guard (moves once Mr. Fuji is rescued), Rocket/townsperson swap, card-key doors on 2F–11F, the elevator (scrolling floor menu), 7F rival and Lapras (Lv 47), Giovanni (sets `FLAG_KANTO_STORY_SILPH_CLEARED` and `FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE`), the president's Master Ball, Mr. Psychic, the Fighting Dojo (one Hitmon, Lv 47), Sabrina's real battle. Tests `ka6_*`.
- **Pokémon Tower ghosts** (2026-12-19). Without the Silph Scope a Tower wild battle is FireRed's unidentified GHOST (can't attack, balls dodged, run works); the 6F Marowak is the same fight and stays uncatchable when unmasked (`src/ditto_ghost.c`). The "heavy fog" was a screenshot taken mid-fade: the fog code and assets are FireRed's. Tests `kt_ghost_*`.
- **Early rival battle** (2026-12-19). FireRed's `trainerbattle_earlyrival` ported: losing the lab battle carries on (rival's win line, party healed); losing the early Route 22 battle blacks out and the scene replays, as in FireRed. Also fixed a soft reset when a trainer's win line was shown. Tests `krl_*`.
- 95 of 95 tests pass after these.
- **Kanto's order gaps closed** (2026-12-20). Six blockers (Route 2 ×2, Route 9, Route 12 pier and nets, Route 10 channel), each lifting where FireRed's own order opens that area. Reachable Kanto maps after Oak's parcel: 35 (was 173; FireRed's order gives 27), and every later state is within 9 maps of FireRed's, 7 of them the sea link to Hoenn. The checker also learned that a boat blocks Surf. The `kbypass_*` tests now assert each way is shut and opens at its point. 118 of 118 pass.
- **Johto's people, items and wild Pokémon, phase 1** (2026-12-20). `tools/ditto/import_crystal_events.py` and `import_crystal_wild.py` placed Crystal's events on all 230 Johto maps: 325 signs, 58 hidden items, 143 item balls, 246 talkers, 10 Mart clerks, 11 nurses (each center a heal location), rocks and boulders, and 596 marked stubs (245 trainers, the rest story scenes). Wild tables on 78 maps (day tables only) with levels from the new `tools/ditto/johto_levels.py`, a first draft. NPC sprites are stand-ins (`crystal_gfx_map.py`). 391 of Johto's 1,024 flags used; save usage unchanged. Tests `kj_*`; 125 of 125 pass.
- **End-to-end playthrough** (2026-12-20). Eight chained tests (`ke2e_1_pallet` … `ke2e_8_cinnabar`, each loading the previous one's save state) play the whole first visit in one game, Pallet arrival to Blaine's badge, with no story flag set by hand. No script bug found. Not walked: Seafoam and Routes 19/20, the Safari Zone, Cycling Road. The parts are timing-sensitive: a ROM change can shift a battle or scene and need a test-side fix.
- **Johto trainers, phase 2** (2026-12-20). `tools/ditto/import_crystal_trainers.py`: 292 `TRAINER_JOHTO_*` (ids 1469–1760, 511 left), Crystal's species re-levelled from `johto_levels.py`; 244 placed trainers are real battles. Leaders, rival, Rocket executives and Red are first drafts in `tools/ditto/johto_trainer_teams.py` (Crystal's teams re-levelled). Classes and pictures are stand-ins. Johto battles play Crystal's music. Gym leaders still hand over badges without a battle. All importers are now no-ops in any run order. Tests `kjt_*`; 136 of 136 pass.
- **Gate checker catch-up** (2026-12-20). `check_kanto_gates.py` now models Silph's card-key doors and door guard, the three elevators, the Rocket Hideout barriers and keyed lift, the Game Corner poster, the Mansion statue switches, Cinnabar Gym's lock and quiz doors, Seafoam's holes and stopped currents, and waterfalls pushing south; 17 story states, 57 self-checks. No new early bypass. The spinner checker treats item balls as blockers until taken. Rock Tunnel is not gated on Flash (it is only dark).
- **Trapped-tile scan** (2026-12-20). `check_kanto_gates.py --trapped` and `check_johto_reach.py --trapped` list places the player can enter and never leave. Kanto: only the Seafoam B3F current (below, in the questions). Johto: none (terrain and objects only; scripts and triggers not seen).
- **Seafoam's boulder puzzle** (2026-12-20). Strength boulders fall through the holes floor by floor (`src/ditto_boulders.c`); with both dam boulders down, B3F's and B4F's currents stop (FireRed's `CurrentStopped` layouts, imported by `import_frlg.py`), and the fall-in current rides work as in FireRed. Articuno stays a placeholder for the return visit. Tests `ksea_*`; 122 of 122 pass.
- **The player's Pallet home** (2026-12-20). FireRed's player house is the Kanto home: a placeholder stand-in for Mom heals the party, the TV and bedroom PC work. First arrival on the Tidal Isle sets the respawn to the house, so a blackout before any Kanto Pokémon Center wakes the player there; any Kanto center replaces it. Tests `kph_*`; 117 of 117 pass.
- **Area 7, the southern sea and Blaine** (2026-12-19). A second Rocket blockade on Route 19 row y=12 (3 boats, 6 grunts, same flags; `tools/ditto/check_kanto_sea.py` proves the southern sea shut from both sides until Silph); Seafoam crossable (boulder-and-current puzzle not ported, the route.md return visit); Mansion statue switches and Secret Key (`check_kanto_mansion.py`); Cinnabar Gym lock and quiz doors; Blaine's real battle; the fossil lab (one YES/NO per fossil, revival on re-entry, Lv 50); Power Plant Zapdos (Lv 55, FireRed's legendary music) and Electrode. Engine: Surf and fishing are refused onto a tile with an object (a boat could be surfed onto). The Mansion 3F landing bug could not be reproduced; three pad warps were retargeted defensively. `kanto_gyms.lua` removed, as every Kanto leader but Viridian's is a real battle. Tests `ka7_*`.
- **Kanto tileset animations** (2026-12-19). FireRed's water edges, currents, flowers, Celadon and Silph fountains, Celadon Gym flowers and Vermilion Gym's door, generated by `import_frlg.py` into `src/data/tilesets/kanto_anims.h`. Tests `kanim_*` read VRAM every frame and match each state, its order and timing against FireRed's frames. Mt. Ember steam waits for Sevii.

**Gate problems found** (for step 2, the cross-area gate check). `tools/ditto/check_kanto_gates.py` (merged 2026-12-19; report in [kanto_gates.md](kanto_gates.md)) models every Kanto map, blocker and scripted roadblock per story state, with this game's HMs and with FireRed's:
- Kanto's order held badly on arrival (173 maps open after Oak's parcel against FireRed's 27); closed on 2026-12-20, see "Merged so far".
- **Diglett's Cave skips Brock and Misty.** With Cut on arrival, Route 2's east strip (cut trees at (16,62) or (15,69), then (18,26)) leads to Diglett's Cave north entrance (17,11), which comes out on Route 11 by Vermilion. Not fixed: a decision for Sasha.
- **The Route 12 Snorlax can be surfed round** from the pier at (14,70) (open water at x=15, y=68–72). Route 16's Snorlax still needs the flute from the Celadon side.

## What to do next, in order

1. **Hand-script Kanto's first visit** from [kanto_scripting.md](kanto_scripting.md). Work on a new branch off `main`. Start areas 1–4 in parallel (one agent per area, each in its own worktree, given that file and its area name), then areas 5–7. `include/constants/ditto_kanto_story.h` already holds each area's slice of story flags and vars. Merge each area as it finishes: build, run all tests, look at its screenshots.
2. **Check the cross-area gates** once all seven are in: the Saffron guards' drink, the sea blockade from both sides, and every place the player's early Cut, Surf and bikes let them skip FireRed's order (each area reports these).
3. **Play-test the whole first visit** end to end, then merge to `main` by pull request.
4. **Sevii Islands 1–3** (not imported yet), which belong to this leg. Until then Waterfall is handed out on Cinnabar as a stand-in.
5. **Johto content**, then the Kanto return (Viridian Gym, Victory Road, Indigo, Sevii 4–7), then the Hoenn return. See the build order in route.md.

### Kanto set pieces that need hand scripts, in story order

1. Oak's lab: starter balls, Pokédex, rival battle, rival naming (`special NameKantoRival`). Oak in Pallet starts hidden.
2. Viridian: Mart parcel scene, the old man (placed standing at (21,6)), Route 22 rival trigger and BoulderBadge guard.
3. Pewter: the guide who leads you to the gym, museum, Old Amber, running-shoes aide.
4. Mt. Moon: Miguel and the fossil choice.
5. Cerulean: burgled house, policeman, Rocket grunt, Route 24 Rocket, Bill's cottage, Bike Shop, rival trigger.
6. Vermilion: S.S. Anne ticket check, captain, rival, Oak's aide, Fan Club chairman, gym trash cans.
7. Snorlax on Routes 12 and 16, and the Poké Flute.
8. Celadon: Game Corner Rocket and poster, Rocket Hideout (Lift Key, Silph Scope, Giovanni), tea, vending machines, Eevee.
9. Pokémon Tower 7F and Mr. Fuji.
10. Saffron: guards and Rockets swap on flags; Silph Co. doors and card keys, Lapras, Master Ball, Fighting Dojo.
11. Fuchsia: Safari Zone (Secret House gives Strength), fishing gurus.
12. Seafoam boulder puzzle and Articuno.
13. Cinnabar: Mansion (Secret Key), gym quiz doors.
14. Power Plant: Zapdos and the Electrodes.
15. Route 23 badge guards (the Volcano Badge guard was moved to (12,61) to clear the Rock Climb landing), Victory Road boulders.
16. Cerulean Cave guard and Mewtwo.

## Decisions waiting on Sasha

Open questions are listed in [questions.md](questions.md). **Answered 2026-12-21:** 28 questions; the answers are the design.md rows marked "decided 2026-12-21" and win over anything older below. Still to build from them (tick off here as they land):
- All of them are built and merged.

**Decided 2026-12-20, being built overnight:** close Kanto's main order gaps; a player home in Pallet (blackout respawn there; who stands in for Mom still open); Seafoam's boulder puzzle on the first visit; next big piece is Johto's people and items (Crystal's NPCs, signs, items, trainers, wild Pokémon). See design.md.

**Decided 2026-12-20 (morning), all built and merged:** Vermilion Gym waits for the S.S. Anne (a gym guide at its door until the captain's reward); Seafoam's B3F current carries the player down to B4F instead of trapping them (`--trapped` now finds nothing in Kanto); the adult in the Pallet home is an aunt, whose new lines Sasha still reviews. Also decided: the overnight blockers are good for now, the Flash and Super Rod houses stay open early, Strength at Seafoam is fine as is. See design.md. 145 of 145 tests pass.

- **Johto is under way (2026-12-20, evening).** Sasha's answers are in design.md. Done on `kanto-first-visit`: `include/constants/ditto_johto_story.h` (story flag and var slices per area; 32 more story vars, 96 in all, SaveBlock1 13916 of 15872 bytes, 1,956 free); the Johto rival is SILVER in generated text. Decided the same evening: Raikou and Entei will **not** roam (Sasha will place each on the map later; places not chosen), so no roamer work is built.
  - **Groundwork:** the brief (johto_scripting.md) is rewritten to the answers. All four pieces are merged (below).
  - **Merged 2026-12-21: `johto-clock`.** Scripts read the time of day, weekday and hour (`gettimeofday`, `getweekday`, `gethour`; no save space); 59 Johto maps have morning or night wild tables, 7 a night fishing table. 150 of 150 tests pass. Not verified: a player-set clock that differs from the console's real time, night fishing in play, Repel/Sweet Scent/Pokédex with a timed table. Open for Sasha: should the Pokédex area screen show a species only where it appears at the current time (today: anywhere at any time)?
  - **Merged 2026-12-21: `johto-townmap`.** Fly and the wall map show the region the player is in (Kanto: FireRed's picture; Johto: Crystal's, a placeholder look); Fly is region-limited with 11 Johto and 13 Kanto stops, visited ones only; no save space. 158 of 158 tests pass. Only four of the 24 landings were flown in tests. Open for Sasha: should the Town Map bag item open the map (it does nothing, as in Emerald); the wall-map message no longer names a region; Routes 26 and 27 are plain placeholder roads on the Johto map.
  - **Merged 2026-12-21: `johto-items`.** TM51–56 (Mud-Slap, Fury Cutter, DynamicPunch, Icy Wind, DragonBreath, Headbutt), twelve Johto key items, seven Apricorns, Kurt's seven balls with their catch rules. Pockets grew (TM/HM 67, balls 19, key items 49): 100 bytes, SaveBlock1 now 14016 of 15872 (1,856 free). 164 of 164 tests pass (one playthrough step made tolerant of a trainer spotting the player first). Not verified: catch multipliers by number, six of the seven throw animations, full key and ball pockets. Open for Sasha: Kurt's balls are remembered as plain Poké Balls on the summary screen (room for only three more ball types); Fast Ball uses base Speed 100+; key pocket 49 vs 51 (+8 bytes); Apricorns share the Items pocket; the Headbutt and DragonBreath learner lists are a rule-built draft.
  - **Merged 2026-12-21: `johto-fruit-trees`.** All 23 Johto fruit trees give Crystal's fruit (berries mapped to Gen 3's by effect, and the seven Apricorns) once a day, using Emerald's daily flags: no save space. 169 of 169 tests pass. Two trees were picked in play; the other 21 are covered by a static check. Open for Sasha: the trees use a stand-in picture that shows as a faint brown mound and are hard to see.
  - **Running again since 2026-12-21 (evening)**, Sonnet agents at low effort (see "How the work is done"). Worktrees under `.claude/worktrees/`; each agent commits after every set piece, so if one is cut off start a fresh Sonnet agent on its branch with the brief and "continue from the commits":
    - **Merged 2026-12-21 (night): Celebi and the GS Ball, the Sevii maps, `kanto-extras`, `trade-evolutions`, `level-cap`**, 287 of 287 tests. `run.py -j 4` now runs the suite four tests at a time.
    - **Merged 2026-12-21 (night): the Sevii story** (Seagallop ferry, Islands 1–7, Waterfall as the reward of 1–3, Moltres, Sevii's own map and Fly), 308 of 308 tests. Left: the island move tutors (`kanto-answers`), Trainer Tower, the Heracross size record.
    - **Merged 2026-12-21 (night): `kanto-return`** (Viridian Gym, Route 22 rival, Route 23, Victory Road, Indigo, Articuno, Mewtwo) **and `menus`** (Town Map item, times and regions on the Pokédex area screen, Kurt's balls keep their look), 320 of 320 tests. Left: Victory Road's Double-Edge tutor; battle balance is not judged (tests heal the lead).
    - **Merged 2026-12-21 (night): Sasha's answers** (`kanto-answers`, `johto-answers`), 335 of 335 tests.
    - **Merged 2026-12-21 (night): late Hoenn** (`hoenn-return`: levels 82–90, five families' wild spots, League doors check badges 6–8), **Deoxys and the second Lati** (`mythicals`) **and the route checkers** (`gate-check`), 355 of 355 tests. Confirmed and open: a player without Waterfall gets stuck in Johto (question 31).
    - **Merged 2026-12-21 (night): `starters`** (all nine obtainable), 365 of 365 tests. 380 of 386 now have a source; left: the Omanyte and Kabuto lines (Mt. Moon still gives only one of its two fossils, question 46), Mew, Jirachi.
    - **Merged 2026-12-21 (night): `sevii-ruby`** (Celio's Ruby and Sapphire; Islands 4–7 need the Ruby; the Trainer Tower lift has its way out; Kanto gift, prize and static levels in 5s; two more tutors), 368 of 368 tests.
    - **Merged 2026-12-22: `battle-ai`** (nine trainer AI faults fixed, switching, hail and sandstorm boosts) **and `leftovers`** (last Johto, Kanto and Sevii placeholders, berry trees that stay, Heracross record, BLUE SHARD), 380 of 380 tests. Still placeholders: Battle Tower, Fast Ship.
    - **`main` was brought up to date 2026-12-22** with everything on `kanto-first-visit` up to `merge13` (Sasha approved that one merge; ask again before the next).
    - **Merged 2026-12-22 (`merge13`, 391 tests: 390 passed, `kret_league_c` was a test fault, fixed and passing since):** `level-curve` (`tools/ditto/check_level_curve.py` and `level_curve.md`: does the player keep up; no levels changed; question 61), `kanto-e2e-2` (the chained Kanto playthrough now runs from Pallet to Celio's Sapphire, Ruby Path walked for real; `kret_league` split in three; Johto's badges and HM10 are given, not earned) and `postgame-red` (Route 28, Mt. Silver, Red with Crystal's team, credits after him; question 58). Still placeholders: Battle Tower, Fast Ship (question 59).
    - **Merged 2026-12-22 (`merge16`, 442 tests: 439 passed, three test faults fixed and passing):** `johto-e2e-2` (chained Johto playthrough to the eighth badge; four bugs fixed, three of them traps: Rocket base cameras, Radio Tower's Director on the stairs, the warehouse dead end, Burned Tower's black screen), `qol` (field moves need the HM in the bag, the badge and a Pokémon that can learn it; run indoors; Repel prompt; IVs/EVs page; faster text and saving; cut trees and rocks stay gone, `gen_cleared_obstacles.py`; shiny 1/4096; BUGFIX on), `tms-2` (TM58–61, Lilycove's TMs moved, tutors three times per move, Icicle Spear; SaveBlock1 14120) and `boxes-16` (16 boxes, Hall of Fame in sectors 30–31, recorded battles gone; PokemonStorage 38564 of 39680; the Frontier halls other than the Tower not played). **Saves from before are invalid.**
    - **Merged 2026-12-22 (`merge15`, 413 tests: 412 passed, `he2e_7_league` was a test fault, fixed and passing):** `answers-3` (Waterfall guard at the League gate, second fossil, evolution stones, Pokédex regions, Town Map from the parent, map weather, Articuno's ledge, levels and cap margin 15, Red's team at 100) and `hoenn-e2e` (seven chained tests `he2e_*`, truck to credits; no game bug found; gym puzzles, late travel and Dive are skipped by warp, levels and some party members are test aids).
    - **Merged 2026-12-22 (`merge14`, 397 tests: 395 passed, `ja3b_prizes` and `kans_daycare` were outdated tests, fixed and passing):** `moves-tms` (TM57 Nightmare; every TM in exactly one shop; `tools/ditto/check_moves.py` and `moves.md`; TM pocket 68 slots, SaveBlock1 14104, saves from before are invalid; questions 65–68) and `bag-and-curve` (START sorts a bag pocket; a full pocket overflows to the PC through `DittoGiveItem` / `DittoCanTakeItem`, scripts with a bare `additem` call `EventScript_DittoSayIfSentToPC`; 16-box study, question 62).
    - **Set aside:** `retile-johto` (contains `retile`): Johto keeps Crystal's tiles until Sasha has played it. Pictures and the script are on the branch. Do not merge.
    - **Next, as slots free up:** (1, started) Sasha's answers of 2026-12-21: League guard asks for Waterfall, Articuno 75, Steven 95, Routes 123/134, Pokédex hides unreached regions, museum fossil, Moon and Sun Stones, Town Map from the parent, Tabitha's AI, weather. (2) The physical/special split (started). (3, started) Every move obtainable: list moves of Crystal, FRLG and Emerald with no source, TM Nightmare, one shop per TM. (4) Sleeping in a bed (rules in design.md) and Friday's perfect Lapras. SILVER's days in the Dragon's Den. (5) The Hoenn rival's last battle, after Wally in Victory Road. (6) The Fast Ship, and Johto's Battle Tower leading to Emerald's. (7) Latios and Latias at the start of the Hoenn return. (8) Mewtwo's cave by FireRed's rule. (9, started) 16 boxes, and every trace of Frontier recording removed; before the first real playthrough. (10) Jirachi and the seven wishes (design.md). (11) Four more TMs, Lilycove's TMs moved, tutors three times, Icicle Spear, before the first real playthrough. (12) The advanced Pokédex. (13) A writing pass over every `NEW LINE` and the thread between the regions. (14) SILVER's rematches. (15) Fairy: the five moves, who learns them, TMs, the type changes; after `phys-split`. (16, started) The incubator, six eggs; before the first real playthrough. (17) Link battles and trades over the cable: open the counters in all three regions, refuse the original games (our version number is still Emerald's), new data (split, Fairy, new balls and TMs) on both sides; needs a test on two real consoles. (18) The type chart in the Pokédex, with (12). (19) Navel Rock, last. (20) Small quality-of-life leftovers: both bikes ownable, with one button to switch; FAST as the starting text speed; Rock Climb and Dig listed for Pokémon that could learn them. **Bring up with Sasha before the play-test:** Navel Rock and question 80.
    - **Merged with `merge17`, nothing is running.** Of these pieces only part was built; the rest is in [next_steps.md](next_steps.md): Fairy (only the type and chart), the Latis, the Fast Ship with Johto's Battle Tower, move categories in the Pokédex.
    - **Kanto's flag block is nearly full:** 534 generated plus story slots to 482, of 1,024. New story flags go in Johto's block (396–440 reserved for postgame; 501 up free).
  - **Merged 2026-12-21 (evening): areas 2, 3b, 4, 7, 8, 9a and playthrough parts 1–2**, 262 of 262 tests. This includes wild Pokémon on cave and tower floors.
  - **Merged 2026-12-21: `johto-area-5`** (Olivine, Cianwood; 175/175), **`johto-area-1`** (New Bark to Violet; 183/183), **`johto-area-3`** (Goldenrod, Day-Care, Sudowoodo; 195/195), **`johto-area-6`** (Mahogany, the Rocket base, Lake of Rage; 203/203). In-game trade ids: Tim 4, Kyle 5, Mike 6; Emy takes 7. What each left open is in "Johto areas: for Sasha's review" below.
  - **After the areas:** the whole-Johto pass (`check_johto_reach.py` per badge state, a chained playthrough like `ke2e_*`), then fold each area's notes into CLAUDE.md.
- **Where should these live?** Surskit (and Masquerain), Lunatone, Meditite (and Medicham), Roselia and Zangoose have no source anywhere: Ruby and Sapphire exclusives that Emerald lacks. Options: ordinary wild spots in Hoenn, or the Sevii Islands.
- **Sevii.** Levels, first draft: islands 1–3 wild 49–52, trainers 51–54; islands 4–7 wild 72–76, trainers 74–78. Flying from an island goes to Kanto's towns (FireRed has a Sevii map): fine? Unown chambers give any letter (FireRed: a set per chamber). Altering Cave has only Zubat.
- **Evolution items.** Up-Grade has no source yet (Sevii adds one, once) and only one of the two Deep Sea items can be had, although evolution items were decided to be buyable or farmable: where? Should high-level wild and trainer Graveler, Machoke, Haunter and Kadabra appear evolved (77 wild slots, 16 trainer Pokémon; today unchanged)? Six short item descriptions are new lines.
- **Kanto extras.** Route 5's Day-Care is still a placeholder: a third Day-Care needs about 140 of the 1,856 free bytes in the save. Build it, or make it a plain talker? Daisy gives a Soothe Bell (was the Town Map); her grooming is left out. Celadon's designer congratulates, no diploma. The mansion blackboard is about wireless play and stays a placeholder. When do the four hidden Fan Club members appear? New lines: Daisy, and the badge man, who lists this game's field moves.
- **Johto areas: for Sasha's review** (2026-12-21; every new line is marked `@ Project Ditto: NEW LINE for Sasha's review` in the map's `scripts.inc`: `grep -rn "NEW LINE for Sasha" data/maps`):
  - **Area 1.** The relative in the New Bark house is written as GRANDMA (Pallet's is an aunt): who is she? Rewards in place of things already owned: Oak's Pokédex → 2 Rare Candies, Sage Li's Flash → Spell Tag, the Guide Gent's map card → 3 Super Potions, Tuscany's Pink Bow → Silk Scarf. The Route 30 blocker is a hiker on the back road until Elm has the egg. Shortened or left out: the Guide Gent's tour, the catching tutorial, the Togepi hatching scene with Elm, Route 31's mail errand (still a placeholder; Randy's HP Up on Route 35 depends on it). The Togepi egg's aide appears in Violet's Center after Falkner. Oak still mentions his Goldenrod radio show.
  - **Area 3.** Coin Move Tutor (Flamethrower, Thunderbolt, Ice Beam): what opens it (Crystal: after the Elite Four)? Prize and gift Pokémon follow the level rule, so a 100-coin Abra is level 59: keep, or low-level prizes? Sunday rooftop sale sells at normal prices (discounts need a shop change). Rock Smash man → Focus Band; bike shop → Mach Bike only if no bike is owned. All six Goldenrod Rockets appear at once (Crystal: over two badges). Placeholders left: coin tutor, four Game Corner talkers, card flip, the Eon Mail woman. Not played through: leaving Pokémon at the Day-Care, Randy's Spearow, the Return TM branch.
  - **Area 5.** Chuck's wife → Scope Lens (was Fly); Café sailor → Black Belt (was Strength); rod guru → 10 Net Balls if a Good or Super Rod is owned. Silver Wing from the girl in Cianwood's Lugia house after Jasmine. Mania's house moved to the Cianwood level band (Shuckle Lv 63). The Pokéseer is a placeholder (needs new engine code): build or plain line? Port sailors say the Fast Ship is not sailing.
  - **Areas 3b, 4, 9a.** Contest: 1,500 steps instead of 20 minutes, catches scored at Crystal's levels, White Flute instead of a Sweet Scent TM: fine? Area 4's substitutes: Shell Bell, TM44 Rest, Quick Claw. Suicune, Ho-Oh and Lugia are Lv 74: right? If one is lost, does it come back (suggested: after the Hoenn league)?
  - **Area 7.** Giovanni's tower team is a first draft: Persian 66, Dugtrio 66, Nidoqueen 68, Nidoking 68, Rhydon 70. Tower and Underground trainers are Lv 57–62 (Whitney's stage) although the takeover follows Pryce (65–70): raise them? DJ Mary's Pink Bow is a Silk Scarf. Radio Card, Blue Card points and prizes are dropped, Buena only talks. New lines for Giovanni, Buena, the prize desk and the bargain shop. Not verified: a winning Lucky Number, the younger haircut brother, a real blackout.
  - **Area 8.** The Dratini is Lv 66 (area level): right? Substitutes: Rare Candy (was HM Waterfall), TM44 Rest, PP Max (was TM Snore). Elm gives the third starter where he stands, at level 40. SILVER is in the Dragon's Den on Tuesdays and Thursdays after badge 8 (Crystal: after a later Mt. Moon scene). Not verified: the ExtremeSpeed Dratini, full party and full bag there, the happiness rater.
  - **Area 6.** New lines: the gym statue (Kanto's wording) and Lance's "bag is full" line. The Red Gyarados is Lv 72 and always shiny. No placeholders left but three objects Crystal fills at run time.
- **Johto, from the phase 1 import** (2026-12-20):
  - **Levels.** `tools/ditto/johto_levels.py` is a draft: wild 51–54 on arrival rising to 66–69 at Clair, gym aces 58 to 72, postgame (Mt. Silver) 78–82. Accept, or change?
  - **Morning, day and night wild Pokémon.** Crystal's tables differ by time on 58 maps; only day tables are in. Add time-of-day encounters to the engine, or keep one table per map?
  - **The Johto rival's name.** Named by the player like Kanto's, or fixed? Text shows "???" until decided.
  - **Gen 2 items with no Gen 3 form.** 15 item balls were dropped (Gen 2 TMs such as Endure and Swagger, mail, RageCandyBar) and Crystal's berries. Replace them with something?
  - **Night-only NPCs** show all day for now.
  - **Boss teams.** Leaders keep Crystal's 2–4 Pokémon (Kanto's have 4–6): pad them? The rival's best is one level over the trainer band, Rocket executives sit at the gym-ace level, Red stays at Lv 100. All in `johto_trainer_teams.py`.
  - **Stand-in sprites.** Crystal's NPCs use the nearest existing sprite; Pokémon seen on the map (Gyarados, the starters and so on) are the worst fits.

- **Moonlight.** In the game for now; Sasha is raising it with the group.
- **Substitute rewards** for things the player already has from Hoenn (brief rule; review wanted): Soothe Bell for the Bike Voucher, Sea Incense for HM01 Cut, Quick Claw for the Itemfinder if owned, Mystic Water for the Old Rod if owned, Amulet Coin for the Coin Case if owned.
- **The second fossil.** Mt. Moon keeps FireRed's either/or; where does the other fossil come from later (design.md Completeness says both must be obtainable)?
- **Early cut trees.** The player arrives with Cut, so Vermilion Gym's tree, Route 9 and Celadon Gym are open early. Keep, or add a FireRed-faithful block?
- **Badge texts** still name FireRed's field moves (Misty's says it allows CUT); area 4 dropped Erika's Strength line. Reword all Kanto badge texts to this game's field-move table? (Likely yes; not done yet.)
- **Route 5 daycare** stays a stub unless Emerald's daycare is wanted there.
- **S.S. Anne departure** has no wake or smoke (needs FireRed graphics). Later art pass?
- **Diglett's Cave bypass** (above): block it before Brock and Misty, or leave it?
- **Route 12 Snorlax surf bypass** (above): close it with blockers, or leave it?
- **Daisy's Town Map:** keep (there is no Kanto town map yet), or give something else?
- **Running Shoes substitute:** 2 Rare Candies from Oak's aide. OK?
- **Safari Zone stand-in:** (A) reuse Emerald's own Safari mode (30 balls, step limit, Safari battle menu) with a small Kanto time-up script, (B) free walk-in as now, (C) a ¥500 fee and nothing else.
- **Strength and the Gold Teeth:** restore FireRed's fetch quest for the warden's HM04 (Kanto badge 5 still needed to use it), or keep the skeleton's direct gift?
- **Cycling Road:** force the bike as FireRed does (needs an engine rule), or leave it walkable?
- **Late Route 22 rival** (eight badges): belongs to the Kanto return; not scripted yet.
- **The second Hitmon.** The Dojo keeps FireRed's either/or; like the second fossil, the other needs a later source.

Answered 2026-12-19 and recorded in design.md and route.md: the railway waits for Indigo (built: Route 135 now also needs `FLAG_DITTO_INDIGO_CLEARED`); Route 27's ledge stays; the Kanto starter is level 30 in its middle form; Kanto battles, wild ones included, use FireRed's music; the hand-built Kanto teams are accepted for now.

## Known gaps and things not yet built

Content:
- Kanto has wild Pokémon and, once the in-flight work lands, NPCs and trainers. Its cutscenes, gyms, roadblocks and Rocket story are not scripted.
- Johto's gym leaders give badges without a battle, 63 rematch teams are skipped, and its story scenes, gift Pokémon, fruit trees, trades and 97 step triggers are placeholders (phase 2 of `import_crystal_events.py`). Morning and night wild tables, Rock Smash, swarms and roamers are not imported. `--check` still lists 49 placement findings, mostly Crystal's own (objects on counters).
- Indigo's Elite Four is a guard who checks badges. Kanto's and Johto's gym leaders hand over badges without a battle.
- Strength has no story gate and Kanto has no boulders placed by hand yet. Flash is not a real gate until Rock Tunnel's content is in.

Systems:
- The Pokédex area screen and the Pokénav map show only Hoenn. The Town Map bag item does nothing.
- Kanto's Safari Zone game, Game Corner, fossil revival, Vs. Seeker and other FireRed-only mechanics are not ported.
- 386 coverage: see [dex_coverage.md](dex_coverage.md) (regenerate after each merge). Without a source: the five Ruby and Sapphire families (`hoenn-return` is placing them); the checker does not count Islands 4–7 yet (`gate-check` is adding them).
- The in-game tests have no general battle helper.
- The Rock Climb learner list was written from memory and needs checking. TM28 is a Rock Slide placeholder.

Art and sound:
- Kanto uses FireRed's tilesets and Johto uses Crystal's Game Boy Color tiles. They stay that way (decided 2026-12-21).
- At most 8 NPC colour sets can be on screen at once.

Small known bugs:
- `beaten()` in `tools/ditto/test/helpers/hoenn.lua` sets the wrong flag for trainer ids from 864 up. Use `ktrFlag()` in `helpers/kanto_trainers.lua` for Kanto trainers.
- Sevii trainer levels are provisional (Islands 1–3 at 48–55, 4–7 at 72–80) and rematch levels are a guess; `kanto_levels.py` has no Sevii stages yet.
- Kanto trainers of classes shared with Emerald pay Emerald's prize money, not FireRed's.
- The Lilycove questionnaire still says it enables Mystery Gift.
- The Fossil Maniac's brother still mentions Dig the old way.
- Blackthorn Gym has no boulders, so its pits are open. The Mahogany Whirlpool giver uses Drake's sprite.

To remove before 1.0: the ROUTE TESTER in Littleroot Town, and `DITTO_TEST_HOOKS` in `include/config.h`.

## Playing on real hardware

Asked 2026-12-20; nothing bought or tested. The game fits a normal GBA cartridge (32 MB ROM, 128 KB flash save, real-time clock for day and night). For a Game Boy Advance SP the suggestion was an EverDrive GBA Mini with a microSD card, which holds the game file and its saves and can hold several builds. Before any cartridge build: comment out `DITTO_TEST_HOOKS` and remove the Littleroot route tester. It has never run on real hardware.

## Things outside the repo

These live beside the repo in `../.ditto-tools/` and are not committed. A new machine needs them again.

| What | Where | Why |
|---|---|---|
| mGBA built headless with Lua | `../.ditto-tools/mgba/build/mgba-headless` | Runs the in-game tests. Build steps and one needed source patch are in the test README |
| FireRed source (`pret/pokefirered`) | `../.ditto-tools/pokefirered` | Input to every `import_frlg*` and `port_frlg*` tool |
| Crystal source (`pret/pokecrystal`) | `/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal` | Input to `import_crystal.py` and the music converter |

## How the work is done

- Sasha decides design; anything Sasha has decided is in design.md or route.md. When a new design question comes up, ask, then record the answer in those files in the same sitting.
- Large pieces are handed to agents in separate git worktrees, at most six at a time (Sasha, 2026-12-21; it was five). Agents are Sonnet only, started at low effort; raise to medium or high only if results are poor, never xhigh. Each gets a narrow brief, files it owns, and files it must not touch. One agent edits a given map at a time.
- Every piece is verified in the running game with the headless tests, and someone looks at the screenshots. A model of the map data is not enough: the play-tests found bugs the models missed.
- Commit and push in chunks that each make sense on their own. Large work goes on a branch and merges by pull request.
