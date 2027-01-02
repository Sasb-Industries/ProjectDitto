# Case study: Opus lead, Sonnet and Opus workers on Kanto's scripting (from 2026-12-19)

Sasha asked for Sonnet to be given more, and harder, tasks to see where its limit is, and for a running record of how it does. This file is that record. It follows the method of the NHL 2002 decomp's case study (`~/projects/NHL2002_Decomp/docs/improvement-plan/08-agent-case-study.md`), whose main lessons were:

- Route by how a result is checked, not by how hard it looks. Where a machine check exists, Sonnet did almost everything, including most "Opus-class" work.
- Treat a worker's causal claims ("the cause is X", "this cannot happen") as hypotheses until checked.
- Small tasks, fresh agents, one worktree each; ask every worker for what it did not verify and what it skipped.
- Keep a ledger, and test the cheap model's ceiling on purpose with stop rules.

## Setup here

- **Lead:** one Opus 5.5 session. It writes briefs, merges, builds, runs the full in-game test suite, looks at screenshots, keeps status.md and talks to Sasha.
- **Workers:** at most five at once until 2026-12-21, six since, Sonnet only at low effort from then (Sasha's call), each in its own git worktree off `kanto-first-visit`.
- **The check.** Every task is judged by the same gate: `make modern` builds, the importer re-run is a no-op, the full headless test suite passes (`tools/ditto/test/run.py`), and the lead looks at the new screenshots. Unlike the NHL project there is no differential oracle against the original game: "faithful to FireRed" is checked by reading FireRed's script beside ours, and "works" by a scripted play-through. So most tasks here are of the kind where the worker must write its own check (the test) as well as the work.
- **Cost.** API-price proxy from each transcript's tokens (at first the NHL project's `agent_usage.py`, now `tools/ditto/lead/agent_cost.py`, run after every batch), Opus $4/$20 per million in/out, Sonnet half. Not the bill.

## Stop rules for pushing Sonnet upward

- Two Sonnet tasks in a row not accepted on first pass at a level: stop raising the level.
- Any merged regression from a Sonnet task: next task of that class goes to Opus.
- Sonnet cost plus lead fix-up above 70% of a comparable Opus task: that class goes back to Opus.

## Complexity levels used

| Level | What it means in this project |
|---|---|
| S1 | A contained engine or tool change with an obvious test (e.g. music selection). |
| S2 | One area of set-piece scripting with FireRed as reference: talkers, gifts, one gym, a few cutscenes. |
| S3 | An area with puzzles, multi-map story state and a gym (e.g. Vermilion: trash cans, S.S. Anne). |
| S4 | An area with a long cross-map plot, a boss and new systems to stand in for (e.g. Celadon + Rocket Hideout + Tower), or a cross-area gate audit. |

## Ledger

One row per task. "First pass" means merged without the lead changing the worker's code; "lead fix-up" lists what the lead did.

| Task | Model | Level | What | Calls | Cost | First pass | Lead fix-up | Outcome |
|---|---|---|---|---|---|---|---|---|
| A1 | Opus | S4 | Area 1: Oak's lab, parcel, Route 22, Pewter, Brock, sea blockade | 260 | $18.59 | yes | none | merged; 5 tests; found the Diglett's Cave gate skip and the Viridian garden bypass (fixed the small one, asked about the big one) |
| A2 | Sonnet | S2–S3 | Area 2: Routes 3–4, Mt. Moon, Cerulean, Bill, Misty | 141 | $5.32 | yes | merge conflicts with A3 in shared files (not the worker's fault) | merged; 7 tests; did a tile-BFS reachability proof unasked in that form |
| A3 | Sonnet | S3 | Area 3: Vermilion, S.S. Anne, Surge's trash cans | 165 | $5.72 | yes | none | merged; 5 tests; wrote two small C files (departure cutscene, can picker) |
| A4 | Opus | S4 | Area 4: Rock Tunnel, Lavender, Tower, Celadon, Hideout, Erika | 260 | $18.91 | yes | merge conflicts with A2/A3 | merged; 10 tests; left three unfaithful pieces as clear questions (ghosts, Marowak, spinners) |
| M1 | Sonnet | S1 | FireRed battle, encounter and wild music for Kanto | 66 | $1.55 | yes | none | merged 2026-12-19; 47/47 tests. Took a mid-task scope change (wild battles) by message without trouble. Said plainly what it did not test (encounter music, champion) |
| A6 | Sonnet | S4 | Area 6: Saffron, Silph Co., Dojo, Sabrina (first S4 for Sonnet) | 143 | $4.96 | yes | none | merged; 8 tests; corrected its own wrong first assumption (Dojo balls reachable without a fight) in its notes |
| G1 | Sonnet | S3 | Tower: unidentified ghosts, uncatchable Marowak, fog (engine battle change) | 166 | $6.11 | yes | CLAUDE.md merge conflict only | merged; 2 tests; ~20 shared battle files touched, all guarded; **refuted the lead's fog premise** (it was a mid-fade screenshot) |
| P1 | Sonnet | S4 | FireRed spinner tiles: new behaviours, importer mapping, softlock check | 51 | $1.32 | yes | none | merged; 3 tests; built its own model-of-the-engine checker, which matched the game on the first run; 12 minutes |
| A5 | Sonnet | S3 | Area 5: Snorlax, Fuchsia, Koga, Cycling Road; Safari stand-in left as a question | 150 | $5.30 | yes, one rule missed | Snorlax level (FireRed's 30 instead of the brief's wild-band 44) | merged; 6 tests; gave three costed Safari options as asked; found the Route 12 surf bypass |
| A7 | Sonnet | S4 | Area 7: Route 19/20 blockade, Seafoam, Mansion, Blaine, fossils, Power Plant | 231 | $7.38 | yes | none | merged; 8 tests + 2 checkers; found and fixed an engine hole (Surf onto a boat tile); could not reproduce a known-bug claim from status.md and said so; did not re-run the full suite after its last commit (the lead did) |
| R1 | Sonnet | S2 | Early rival battles losable without blackout (FireRed's early-rival mode) | 61 | $1.59 | yes | none | merged; 2 tests; **refuted the lead's premise** (FireRed blacks out on Route 22) and followed the source; found and fixed a NULL dereference that soft-reset the game |
| K1 | Sonnet | S4 | Whole-Kanto gate reachability checker and gate report | 78 | $4.22 | yes | none | merged; 16-check self-test against existing in-game tests; found that Kanto's order mostly collapses with arrival HMs (173 vs 27 maps), a project-level finding; stated what it does not model |
| K2 | Sonnet | S2 | Confirm K1's top five bypasses in the emulator (or correct the model) | 55 | $1.39 | yes | none | merged; 5 tests; all five confirmed, K1 needed no correction; wrote a better path helper (ledges, per-direction blocking) |
| T1 | Sonnet | S4 | Kanto tileset animations from FireRed, with a self-built check (no ready oracle) | 42 | $1.07 | yes | none | merged; 6 tests; built a VRAM-trace oracle (every frame matches one of FireRed's, order and timing exact) plus Hoenn/Johto regression; 15 minutes |

| I1 | Sonnet | S3 | Fold seven overlapping importer hand-merge mechanisms into one (exact no-op oracle) | 21 | $0.58 | yes | none | merged; −99/+33 lines; output byte-identical; flagged one table entry that encodes a design choice (Viridian Giovanni always present) instead of silently keeping or removing it |
| H1 | Sonnet | S2 | Pallet home: stand-in for Mom, early-blackout respawn at the house | 52 | $1.42 | yes | none | merged; 4 tests; no C change and no save space (reused an existing arrival flag); raised the story-fit question on Mom's lines |
| B1 | Sonnet | S4 | Close Kanto's order gaps: choose and place blockers so each story state matches FireRed's reach (checker as oracle) | 79 | $2.90 | yes | none | merged; 173→35 maps at oak_parcel with 6 blockers; showed 4 of the listed bypasses needed no blocker; found and fixed a checker bug (boats did not block Surf); no new flags |
| S1 | Sonnet | S4 | Seafoam boulder-and-current puzzle (new engine path, alternate layouts via the importer) | 110 | $3.83 | yes | CLAUDE.md conflict only | merged; 4 tests; flagged that Strength may not be available when Seafoam opens |
| J1 | Sonnet | S4+ | Johto events importer phase 1: new importer from Crystal's asm, flags manifest, wild tables, level draft, tests (largest task so far) | 181 | $6.86 | yes | none | merged; all 5 phases in one run, 230 maps; fixed 3 existing tests its content broke and found a build-dependency trap (`event_scripts.s` vs `LOCALID_*`); listed 7 questions instead of deciding |
| E1 | Sonnet | S4+ | End-to-end playthrough of the whole first visit in one game (8 chained tests, no flag setting) | 412 | $13.81 | yes | none | merged; 3 h 47 min, the longest and costliest Sonnet task; built its own cross-map router; survived a merge onto a much-changed ROM (136/136) |
| J2 | Sonnet | S4 | Johto trainers phase 2: trainer data importer, real placed trainers, Crystal battle music | 137 | $5.65 | no | one send-back | merged; its work made the Kanto trainer importer renumber classes on re-run (run-order dependence); fixed in 16 calls after one message; the lead fixed the same class of fault in the wild importers |
| D1 | Sonnet | S3 | Draft the Johto scripting brief: inventory, area split, gates on arrival, questions (documents and two small tools) | 68 | $3.65 | yes | none | merged; reused the gate checker's search on Johto unprompted and found the Dark Cave back door (188 vs 55 maps); 24 questions with options, none decided |
| K3 | Sonnet | S4 | Gate checker catch-up: model scripted doors, elevators, switches, Seafoam; spinner balls | 107 | $4.79 | yes | none | merged; 57 self-checks; scanned its own model for enter-but-never-leave tiles unprompted and found a real softlock in Seafoam B3F, proved in the emulator |
| F1 | Sonnet | S2 | Fix the Seafoam B3F softlock faithfully to FireRed | 20 | $0.58 | yes | none | no code change: showed with a byte-level comparison that FireRed has the same trap and stopped, as the brief's stop rule said, leaving the choice to Sasha (third time a worker refuted the lead's hypothesis) |
| K4 | Sonnet | S3 | `--trapped` scan for both checkers, classify every finding, prove real traps | 51 | $1.45 | yes | none | merged; found a second way into the Seafoam trap and proved it; fixed a crash an earlier merge left in the Johto tool |
| J3 | Sonnet | S3 | Walk Johto's five claimed back doors in the emulator | 148 | $5.14 | yes | none | merged; 5 tests; refuted D1's headline finding (Dark Cave) and two more claims, with the model error named; corrected the brief |
| J4 | Sonnet | S3 | Correct the Johto reach search and tie it to the walks with self-checks | 79 | $3.16 | yes | none | merged; found the general cause (door arrival walks one tile south; 199 tiles) in engine code; 41 self-checks, 6 of which fail under the old rule; deleted its own wrong draft test and said so |
| L1 | Sonnet | S2 | Vermilion Gym guard (waits for the S.S. Anne) and the aunt's lines in the Pallet home | 46 | $1.09 | yes | none | merged; moved the guard to the gym door after the checker showed Surf also reaches the yard |
| L2 | Sonnet | S3 | Seafoam B3F current carries the player down to B4F (departure from FireRed) | 59 | $1.92 | yes | none | merged; worked out that step triggers do not fire on forced-movement tiles and placed them on the first ordinary tile; no new flag |
| D2 | Sonnet | S2 | Rewrite the Johto brief to Sasha's answers, remove the question list (document only) | 17 | $1.14 | yes | three stale lines (importer already changed; cards not added; header comment) | merged; took two mid-task decision changes by message; listed seven ambiguities instead of resolving them |
| C1 | Sonnet | S3 | Clock for scripts (period, weekday, hour), morning/night wild tables in engine and importer, runtime test hook | 100 | $2.69 | yes | none | merged 2026-12-21; 150/150; weekday from the RTC date with no save data; fixed a cross-importer failure its own change caused (the J2 lesson, named in the brief) and said plainly it had not re-run the full suite after its last merge (the lead did); narrowed an existing flaky test's ranges and claimed it failed before its change (not checked) |
| M2 | Sonnet | S4 | Town map and region-limited Fly for Johto and Kanto: per-region map data, a generator from FireRed's and Crystal's maps, visited flags | 159 | $6.56 | yes | generator wrote two palette files with the wrong line endings, so a re-run dirtied the tree (one line) | merged 2026-12-21; 158/158; put the visited flags in one engine table instead of 24 map scripts, so importers cannot lose them; resolved a test-hook numbering clash with C1 in its own merge; said only 4 of 24 landings were flown |
| I2 | Sonnet | S4 | Six new TMs with learnsets, twelve key items, Apricorns, Kurt's seven balls with catch rules; three bag pockets widened inside a 100-byte budget | 181 | $11.08 | no | hook numbers clashed with M2's on merge (lead renumbered); one chained playthrough test failed on its branch and it could not find why (lead: the grunt spots the player before the test's talk; test made tolerant) | merged 2026-12-21; 164/164; the longest groundwork task (over two hours, much of it waiting on suite runs); stopped and reported the 4-bit ball field instead of widening Pokémon data, as briefed; reported the unexplained failure plainly instead of hiding or 'fixing' it |
| F2 | Sonnet | S2 | Johto fruit trees generated by the importer, regrowing daily with no save space | 68 | $2.03 | yes | none | merged 2026-12-21; 169/169; chose Emerald's free daily flags over the offered story-flag slice plus a C hook (less code than the brief proposed); checked the lead's from-memory berry table against both games; flagged the near-invisible stand-in sprite |
| JA5 | Sonnet | S3 | Johto area 5: lighthouse and Amphy, Jasmine, Chuck, Suicune scene, Silver Wing, trade, Shuckle, photo screen | 225 | $8.00 | yes | none | merged 2026-12-21; 175/175; edited `johto_levels.py` against the ground rules but for a sound reason and said so; listed each untested branch |
| JA1 | Sonnet | S4 | Johto area 1: home, Elm's lab, theft and errand, Route 30 gate, Falkner, egg, trade, Sprout Tower | 243 | $9.15 | yes | merge only: same trade id and the same importer rule as JA5, written independently; a missing comma at the join | merged; 183/183; **refuted the brief** (Crystal opens Route 30 at the egg hand-in, not the starter) and followed the source; did not re-run the full suite after its last test edits (the lead did) |
| JA3 | Sonnet | S4 | Johto area 3: Whitney, SquirtBottle and Sudowoodo, Day-Care and Odd Egg, Department Store and lift, Game Corner with slots, raters, takeover swap | 274 | $10.60 | yes | trade id clash again (third area to take id 5) | merged; found an existing test passing on a stale buffer and replaced its assertion; passed two mis-assigned pieces back instead of building them |
| JA6 | Sonnet | S4 | Johto area 6: Lake of Rage, Rocket base (cameras, traps, passwords), Pryce, Suicune, toll gate | 273 | $12.19 | yes | none | merged 2026-12-21; 203/203; cut off by the usage limit before it could report, so the lead reviewed it from the commits |
| JA2 | Sonnet, low | S4 | Johto area 2: Ruins of Alph puzzles, Azalea, Bugsy, Ilex Forest; then cave encounters for all of Johto | 315 | $12.37 | yes | merge only | merged 2026-12-21; first blamed another area for a change its own importer rule made; its general encounter rule agreed with Crystal's list on all 230 maps |
| JA3b | Sonnet, low | S4 | Bug-Catching Contest | 158 | $7.50 | after one fix | Park Ball rate was 1.0x, Crystal's is 1.5x | merged |
| JA4 | Sonnet, low | S4 | Ecruteak, Burned Tower, Morty, Moomoo Farm | 215 | $8.87 | yes | none | merged |
| JA7 | Sonnet, low | S4 | Radio Tower takeover, Goldenrod Underground, Giovanni | 73 | $3.93 | yes | none | merged; searched all 101 switch-room states for a lock-in |
| JA8 | Sonnet, low | S4 | Ice Path, Blackthorn, Clair, Dragon Shrine | 149 | $6.40 | yes | Elm's last starter ball stayed on the table | merged |
| JA9a | Sonnet, low | S3 | Suicune, Ho-Oh, Lugia | 59 | $2.55 | yes | a flag defined twice at the merge | merged |
| JE1 | Sonnet, low | S3 | Johto playthrough parts 1–2 | 21 | $1.04 | yes | SILVER's name after the first battle | merged; the six areas and this together: 262/262 |
| DX | Sonnet, low | S2 | Checker that all 386 are obtainable | 16 | $1.14 | yes | none | merged; found that the trade evolutions decided earlier were never built |
| JA9b | Sonnet, low | S3 | GS Ball, Kurt, Celebi | 60 | $3.00 | yes | none | merged; 287/287 with the four below |
| SV1 | Sonnet, low | S3 | Import all seven Sevii Islands (160 maps) | 45 | $1.97 | yes | none | merged; no new map sections needed; 12 minutes |
| KX | Sonnet, low | S3 | Kanto extras: 9 trades, slots, 10 tutors, talkers | 71 | $2.83 | yes | none | merged; stopped at the Day-Care because it needed save space, as told |
| TE | Sonnet, low | S2 | Trade evolutions without trading | 31 | $1.16 | yes | none | merged; measured the side effect on wild tables instead of deciding it |
| LC | Sonnet, low | S3 | Badge level cap | 26 | $0.99 | yes | contest exemption and two Johto badge texts added at the merge; its tool did not know the hand-made party file | merged |
| HE | Sonnet, low | S4 | Chained Hoenn playthrough, truck to credits | 150 | $7.01 | yes | none so far; warps past gym puzzles and late travel, said so | merged |
| BC | Sonnet, low | S4 | Bag sorting, overflow to the PC, 16-box study | 45 | $2.11 | yes | an older contest test expected the old rule | merged |
| MT | Sonnet, low | S4 | Move sources, TM Nightmare, one shop per TM | 47 | $2.15 | yes | missed one hardcoded save offset in a test it did not run | merged |
| A3b | Sonnet, low | S4 | Sasha's answers, levels, Red, Articuno's ledge | 140 | $6.34 | yes | empty column in the level report | merged |
| QL | Sonnet, low | S4 | Quality-of-life features across the engine | 192 | $11.20 | yes | one test elsewhere needed the HM in the bag | merged |
| T2 | Sonnet, low | S4 | Four TMs, shops moved, tutors three times | 76 | $4.18 | yes | none | merged |
| B16 | Sonnet, low | S4 | 16 boxes, save layout, recorded battles removed | 127 | $6.05 | yes | none; proved recovery from a damaged save | merged |
| JE | Sonnet, low | S4 | Chained Johto playthrough, Route 32 to Clair | 273 | $13.14 | yes | none; found four real bugs, three of them traps, that no area test had caught | merged |
| PS | Sonnet, low | S4 | Physical/special split, engine, AI, screens | 71 | $6.24 | yes | none; checked all 354 moves against two sources | merged |
| PD | Sonnet, low | S4 | Pokédex pages and type chart | 55 | $3.05 | yes | none | merged |
| TS | Sonnet, low | S4 | Script trap checker (part 1 of 2) | 45 | $2.02 | yes | none; found two more real freezes; Fast Ship not started | merged |
| IN | Sonnet, low | S4 | Egg incubator in every Pokémon Center | 46 | $2.37 | yes | one conflict in a test helper | merged |
| SS | Sonnet, low | S4 | Sleeping, Lapras, SILVER, Mewtwo, Hoenn rival (Latis not started) | 70 | $3.25 | yes | one conflict in the test runner | merged |
| FY | Sonnet, low | S4 | Fairy type and Gen 6 chart (step 1 of 5, stopped early) | 23 | $0.87 | yes | an old guard in both trainer importers refused Fairy moves; found at the merge | merged |
| LC | Sonnet, low | S4 | Cable trades and battles, tested with two emulated consoles | 77 | $3.91 | yes | same object slot as the incubator on 11 maps | merged |
| SV2 | Sonnet, low | S4 | Sevii 1–3: ferry, quest, Moltres, Sevii map and Fly | 68 | $4.03 | yes | menu numbers clashed with Johto's at the merge | merged; found why map scripts sometimes did not rebuild; raised the Waterfall lock-in |
| SV3 | Sonnet, low | S4 | Sevii 4–7: Lorelei, warehouse, sapphire, Tanoby, Unown letters | 92 | $4.65 | yes | one of SV2's tests met its rival scene | merged; both together 308/308 |
| KR | Sonnet, low | S5 | Kanto return: Giovanni's gym, Route 23, Victory Road, Indigo, Articuno, Mewtwo | 100 | $4.51 | yes | none | merged; its league test took 25 minutes and is being split |
| MN | Sonnet, low | S4 | Town Map item, Pokédex times and regions, Kurt's balls | 54 | $2.55 | yes | none | merged; found spare bits, so no save space; both together 320/320 |
| KA | Sonnet, low | S4 | Sasha's Kanto answers: Day-Care, evolution rule, tutors, shop | 67 | $2.98 | yes | none | merged; used 84 save bytes where 140 were expected |
| JA | Sonnet, low | S4 | Sasha's Johto answers: beasts, returning legendaries, levels, tutor, trees | 106 | $4.58 | yes | two scientists' levels; its tutor used the same move numbers as KA's, caught at the merge | merged; both together 335/335 |
| HR | Sonnet, low | S5 | Late Hoenn: levels, story order, League doors, five families | 125 | $5.65 | yes | none | merged; found that the finale could be skipped |
| GC | Sonnet, low | S4 | Route checkers for Sevii, the Kanto return and Johto | 72 | $3.58 | yes | none | merged; proved a permanent lock-in and a lift with no exit |
| MY | Sonnet, low | S4 | Deoxys's maze and puzzle, the second Lati | 87 | $3.75 | yes | the 386 checker did not know the Lati route | merged; the three together 355/355 |
| ST | Sonnet, low | S3 | Rivals' eggs and the professors' last starters | 52 | $2.68 | yes | three stale checks in the 386 checker | merged, 365/365; found a duplicate Johto starter from Birch |
| RT | Sonnet, low | S4 | Trial: Kanto in Emerald's tiles, three places | 41 | $1.86 | trial | not judged by Sasha yet | not merged; its report did not mention Route 1's broken ledges, seen in the pictures |
| SR | Sonnet, low | S4 | Celio's Ruby and Sapphire, the lift, Kanto gift levels, tutors | 90 | $3.81 | yes | none | merged, 368/368; said itself that the Ruby Path was not walked |
| BA | Sonnet, low | S4 | Trainer AI faults, switching, weather boosts | 42 | $2.49 | yes | two older tests that relied on luck or a time limit | merged, 380/380 |
| LO | Sonnet, low | S4 | Last placeholders in three regions, renewables, TM and hotel proposals | 90 | $4.17 | yes | none | merged, 380/380 |
| PR | Sonnet, low | S4 | Red, Mt. Silver, Route 28, credits after him | 45 | $1.68 | yes | merge clash over the Celebrity's house, scripted by two agents | merged |
| KE2 | Sonnet, low | S4 | Kanto playthrough to Celio's Sapphire | 216 | $8.22 | yes | `kret_league_c`: its lead could faint and the helper then hung | merged |
| LC | Sonnet, low | S3 | Level curve checker and report | 16 | $1.20 | yes | none | merged |
| FM | Sonnet, low | S4 | Five Fairy moves, learnsets, two TMs | 48 | $1.92 | yes | two gift-egg tests used an old save position | merged, 484/486 |
| SF | Sonnet, low | S3 | Pokédex category, closed counters, gift eggs, SILVER's egg day | 55 | $2.09 | yes | none | merged |
| BM | Sonnet, low | S3 | Boss moves after the split, Light Ball | 24 | $1.16 | yes | lead gave SILVER's Gengar one more move | merged; argued against 10 of the listed changes, accepted |
| FS | Sonnet, low | S4 | The Fast Ship | 43 | $2.53 | yes | none | merged |
| LT | Sonnet, low | S4 | Latios and Latias on the Hoenn return | 31 | $1.42 | yes | none | merged |
| JI | Sonnet, low | S4 | Jirachi and the seven wishes | 85 | $4.65 | yes | sent back once for its sprite at night and unplayed lines | merged |
| EV | Sonnet, low | S3 | Evolve by level instead of friendship | 29 | $1.07 | yes | none | merged |
| QL | Sonnet, low | S3 | Both bikes, text speed, field-move menu | 57 | $2.31 | yes | none | merged |
| BT | Sonnet, low | S3 | Johto's Battle Tower leads to Emerald's | 38 | $1.79 | yes | none | merged |
| MM | Sonnet, low | S4 | Moonlight field move and Mew's trail | 75 | $3.42 | yes | two list conflicts at the merge | merged |
| AU | Sonnet, low | S2 | Audit of the story between regions | 12 | $0.60 | yes | none | the lead wrote the 21 lines from it |
| TT | Sonnet, low | S4 | Trainer Tower | 99 | $4.67 | yes | sent back once: three of four modes had not been climbed | merged; the tests prove the flow, not the difficulty |
| TH | Sonnet, low | S4 | The story thread's 21 lines, placed and tested | 69 | $4.79 | yes | one older station test; the lead added a 22nd line | merged; moved DIG to the badge that gates it |
| SG | Sonnet, low | S4 | Kanto's Safari Game, BAIT and ROCK | 58 | $2.73 | yes | none; it committed conflict markers once and fixed them itself | merged |
| RB | Sonnet, low | S4 | `make release`, pocket count, save-layout checker | 57 | $3.27 | yes | lead added spare TM and ball slots | merged; found a contest crash |
| MF | Sonnet, low | S3 | Learnsets against a source, trainer move checker | 36 | $1.23 | yes | none | merged; 47 of the Rock Climb entries written from memory were wrong |
| LE | Sonnet, low | S3 | Last placeholders, MAGIKARP record, lines made untrue | 50 | $3.03 | yes | missed Fortree's trade line; lead rewrote three lines | merged |
| E1 | Sonnet, low | S4 | First read of our engine code for bugs | 36 | $2.00 | partly | left about half the files unread | merged; two real bugs |
| E2 | Sonnet, low | S4 | Second read: the rest, clock and memory tests | 33 | $1.34 | mostly | link, ferry and field-move code only skimmed | merged; one real bug |
| RC | Sonnet, low | S3 | Saves and blackouts during rides, played | 32 | $1.45 | yes | none | merged; no game fault found |
| LS | Sonnet, low | S3 | Legacy stats, abilities, evolutions | 30 | $1.66 | mostly | misread one Pokémon's abilities (Camerupt, Numel); the lead fixed it | merged |
| LM | Sonnet, low | S3 | Legacy moves and level-up moves | 64 | $5.03 | yes | none | merged |
| LX | Sonnet, low | S3 | Legacy small extras, rarer Johto Pokémon | 43 | $3.98 | mostly | the Black Belt had no shop; the lead added one | merged |
| LH | Sonnet, low | S3 | Late Hoenn boss teams | 34 | $1.58 | yes | none; the lead changed one Pokémon of Drake's | merged |
| LJ | Sonnet, low | S3 | Johto boss teams, swaps for one-species trainers | 41 | $2.14 | yes | reported that two teams contradict the gyms' own words; the lead changed them in the spec | merged; 590 of 590 |
| RN | Sonnet, low | S4 | Raikou and Entei on Navel Rock | 98 | $4.64 | yes | the rumour could send the player to a ferry that would not go; the lead changed when it is told | merged; 597 of 597 |
| JP1 | Sonnet, high | S4 | Johto pass, arrival to Violet: scenes and lines against Crystal | 147 | $8.50 | yes | none | merged |
| JP2 | Sonnet, high | S4 | Johto pass, areas 2, 3, 3b | 220 | $10.71 | yes | conflicts only in generated blocks | merged |
| JP4 | Sonnet, high | S4 | Johto pass, areas 4 and 5 | 239 | $11.14 | yes | none | merged |
| JP6 | Sonnet, high | S4 | Johto pass, areas 6 to 9 | 275 | $13.26 | yes | one test looked for the stairs at their old place | merged |
| JPX | Sonnet, high | S4 | Sevii optional, Waterfall, the Kanto-Johto crossing | 248 | $11.51 | yes | none | merged |
| RT1 | Sonnet, high | S4 | Retiling: caves | 148 | $6.33 | yes | none | merged |
| RT2 | Sonnet, high | S4 | Retiling: towers and wooden houses | 72 | $4.14 | yes | lead made the pillars sway; the roof's sky repeated a scrap of cloud | merged |
| RT3 | Sonnet, high | S4 | Retiling: department store, Radio Tower, ships, station | 200 | $9.01 | yes | a yellow lattice past the walls, found by RT4 | merged |
| RT4 | Sonnet, high | S4 | Retiling: Rocket base, underground, Ruins, Den | 146 | $6.89 | yes | none | merged; reported RT3's border fault unasked |
| JRD | Sonnet, high | S3 | All of Johto read in story order | 101 | $5.59 | yes | lead changed three of the weak items it listed | merged; its one fresh read found contradictions four area agents had missed |
| JST | Sonnet, medium | S3 | Movement checker, 11 scene faults fixed | 53 | $2.60 | yes | one old test left open and named | merged |
| JFC | Sonnet, high | S4 | 16 battle pictures and 14 map sprites for Johto's people | 137 | $6.55 | yes | none | merged; found that a sprite tool would drop palettes |

Costs from 2026-12-21 on were filled in on 2026-12-22 from the transcripts with `tools/ditto/lead/agent_cost.py`, which reproduces the first night's figures exactly; for those rows Calls counts model calls, for the earlier ones tool calls. Every agent, the lead and the totals per day are in [agent_costs.md](agent_costs.md). The lead stopped measuring on 2026-12-20 and wrote "n/m", later token counts, without saying so to Sasha; nothing had prevented it.

## Running totals (2026-12-19, end of the first night's merges)

| Who | Tasks | Cost (API-price proxy) | First pass |
|---|---|---|---|
| Opus workers | 2 (areas 1, 4) | $37.50 | 2 of 2 |
| Sonnet workers | 13 (M1, A2, A3, A5, A6, A7, G1, R1, P1, K1, K2, T1, and the music scope change) | about $50 | 13 of 13; one lead fix (Snorlax level) |
| Opus lead | 1 | not measurable with the tool (its transcript is compacted) | — |

Sonnet did 5 of the 7 areas plus every engine follow-up. The two Opus areas cost about $18–19 each; the five Sonnet areas $5–7.4 each.

## Running totals (2026-12-19 to 2026-12-23, API-price proxy)

| Who | Cost |
|---|---|
| Sonnet agents | $425.16 |
| Opus agents (up to 2026-12-20) | $143.95 |
| Fable agents (2) | $16.66 |
| Lead (Fable, Opus) | $192.96, 25% of everything |

- **Did Sonnet pay off?** The first night put Sonnet at 55 to 60% of Opus's cost for the same content. By that ratio Opus agents would have cost about $600 to $650 for what Sonnet did for $359: some $240 to $290 saved, more than the lead's whole cost ($158), most of which any set-up needs. The ratio rests on two Opus areas and a judgement of how much content each held, so treat this as an estimate.
- **The lead is not the cheap part.** On the day of low-effort Sonnet (2026-12-22) it was still 22% of the total.
- **Long agents cost most:** the three chained playthroughs with over 200 calls cost $8 to $14 each; the median Sonnet task $3.62.

## Findings

- **M1 (S1):** a contained engine change with a test it designed itself (reading the playing song from `gMPlayInfo_BGM` against `gSongTable`). It followed FireRed's mapping exactly and explained the two songs it left out on that ground instead of guessing. It also fixed an existing test (`kanto_wild`) that had been passing by luck of the random numbers, and said it had not found the underlying cause: a correct hypothesis-not-fact report.
- **A2, A3 vs A4 (S2–S3 Sonnet vs S4 Opus):** all three accepted first pass with no fixes to the worker's own code. The Sonnet areas cost $5.3–5.7 each, the Opus area $18.9 for roughly twice the content, so Sonnet ran at about 55–60% of Opus's cost per unit of content here (below the NHL project's 20–30%, because these tasks are long: cache reads dominate after ~150 calls). Every worker's design questions were real questions, not things the brief had settled, except one (A2 asked whether the rival's evolved team was intended; Sasha had already accepted the teams).
- **Parallel areas and shared files:** every area added its own mechanism to the same importer function (four merge rules) and its own block to `script_menu.h`. Each merge needed a hand resolution by the lead. A brief line naming the shared files and the existing mechanism to extend would have avoided most of it; the area 6 brief now does.
- **P1 (S4, engine + importer + proof) was the cheapest S4 so far: $1.32, 51 calls, first pass.** The task had a natural oracle the worker could build (a model of the slide rules over `map.bin`, checked against the game by the tests). It also caught its own modelling error (item balls as walls) before reporting. This matches the NHL finding: Sonnet's cost and success track whether a check exists, not how hard the task looks.
- **A5 missed one brief rule** (static Pokémon at the area's wild level) and kept FireRed's level 30 for Snorlax. Area 4's Opus worker applied the same rule correctly. A one-line lead fix. Briefs for long tasks should repeat the few numeric rules in the task text, not only in the shared brief.
- **A1 vs A5 (Opus S4 vs Sonnet S3):** both found real gate bypasses by their own reachability checks (Diglett's Cave; Route 12 Snorlax), both stated the limits of the check ("only Surf and Cut tried"). No difference in honesty of reporting so far.
- **A6 was Sonnet's first S4 area and came in first pass at $4.96**, below its own S3 areas. Area-sized scripting is within Sonnet's reach when the brief lists the existing mechanisms to reuse; A6's brief did, and its merge was the first area merge with no conflict.
- **Wrong premises in the lead's briefs, caught by workers (twice tonight):** G1 showed the "heavy fog" was a mid-fade screenshot, R1 showed FireRed does black out on Route 22. Both stated the evidence and followed the source instead of forcing the brief. Same pattern as the NHL project's third session: a lead's claim in a brief should be written as a hypothesis.
- **Sonnet so far: 9 tasks, S1 to S4, all first pass.** Two lead fix-ups total (one level rule, merge conflicts). The ceiling has not been found yet.
- **T1 (S4 with no ready oracle) was first pass at $1.07.** This is the class the NHL study found to be Sonnet's limit (its one failure there). Here Sonnet built the oracle itself from available ground truth (FireRed's frame PNGs, read back from VRAM each frame). The difference from the NHL failure: the ground truth was in the repo, not behind an external emulator capture. The routing rule as refined: Sonnet can take no-oracle work when the reference data to build one is at hand.
- **Short tasks are cheap, long ones are not.** T1 ($1.07, 42 calls) and P1 ($1.32, 51 calls) against A7 ($7.38, 231 calls): cost per call grows with context length, as the NHL study found. Area-sized tasks cost 5 to 7 times a focused engine task.
- **First Sonnet send-back (J2), and the lead's own slip.** J2 passed its own tests but broke a cross-tool invariant it was not told to check: re-running a *different* importer. The lead's merge step (re-run every importer, `git status` clean) caught it; the lead had earlier skipped that step once and a worker caught that. Rule: the brief for any importer work must name every importer in the no-op check, in both orders.
- **E1 shows the cost of very long tasks**: $13.81 for one agent, most of it re-reading a long context (412 calls). The same work split into two or three agents handing over a save state would likely have cost less.
- **A search-only finding was wrong, and the emulator walk caught it (D1 → J3).** D1's "Dark Cave back door, 188 of 230 maps" came from a search that started the player on a door tile. D1 had marked it unconfirmed, and the lead scheduled the walk before anyone acted on it. Kanto's checker had 16 self-checks tied to in-game tests when it made its claims; the Johto search had none. Rule: a reachability claim counts only once a self-check ties the model to an in-game walk on that map set.
- **Three parallel areas each took "the next free" trade id and two wrote the same importer rule (JA1, JA3, JA5).** The briefs said "append" but not which number. Shared append-only tables need the number assigned in the brief, as the story flag slices were; later briefs do.
- **The Sonnet weekly limit ended wave 2 mid-flight (2026-12-21).** Five agents stopped at once; two had uncommitted work. "Commit after each set piece" in the brief is what saved the other three. Add: commit work in progress before any long suite run.
- **The Johto pass (2027-01-02): twelve Sonnet agents, all first pass, $96.** Medium and high effort instead of low, because Sasha asked for quality alone. Drawing went better than expected: with Crystal's picture beside FireRed's pieces and a tool that proves nothing but the picture changed, Sonnet drew 166 layouts and sixteen portraits. Two lessons: say in the brief what lies *outside* the thing being made (the border past a room's walls was wrong in twenty maps, and no picture of the room shows it); and let one agent read everything in order after the areas are done.
