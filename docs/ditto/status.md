# Project Ditto — status and roadmap

Last updated: 2027-01-02.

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
| [history.md](history.md) | What was built when; old notes, not the current state |
| [questions.md](questions.md) | What waits for Sasha |
| [ideas.md](ideas.md) | Ideas liked but not committed. Do not build from these |
| [tools/ditto/test/README.md](../../tools/ditto/test/README.md) | The in-game test harness: setup, helpers, how to write a test |

## Handoff, 2026-12-22 (read this first)

Sasha's usage was running out, so the running work was closed out. How to go on:

1. `git worktree list` and `git log --oneline -3 <branch>` for each branch below; look for uncommitted work in a worktree before removing it. Agents from the old session no longer run.
2. **`kanto-first-visit` was merged into `main`** on 2026-12-22 with Sasha's yes (`merge19`, `merge20`, `merge21`, `engine-review-2`, `ride-checks`), and again on 2026-12-23 (`merge22`), 2026-12-24, and 2026-12-29 (everything up to item 18). Ask Sasha again before the next merge into `main`. `retile-johto` and `retile` stay set aside on purpose.
3. **`merge19`** is merged into `kanto-first-visit` (2026-12-22): Fairy moves, smaller fixes, the Fast Ship, boss moves. 484 of 486 passed; the other two looked for the Day-Care at an old place in the save, were fixed and pass.
4. **`merge20`** is merged too (2026-12-22), 520 of 523; the other three were test faults (two expected the Trainer Tower shut), fixed and passing: Latios and Latias, Jirachi, evolution by level, both bikes and other conveniences, Johto's Battle Tower, Trainer Tower, Moonlight and Mew, four reworded lines. All looked at on screen.
5. **`merge21`** is merged too (2026-12-22): Fuchsia's Safari Game, `make release` and bigger bag pockets, learnsets and trainer moves checked, the story lines between the regions ([story_thread.md](story_thread.md)). 554 of 557 passed; the other three were test faults, fixed and passing. The two-console link tests pass too.

   Then `engine-review-2` (2026-12-22, 564 of 564 passed), which holds `loose-ends` and two reads of our own engine code: SHUCKIE can no longer be handed back as the only usable Pokémon, a HEAVY BALL no longer divides by zero, a clock set back no longer freezes daily events and berries, the MAGIKARP record is in, and lines this game had made untrue are corrected.

   Then `ride-checks` (2026-12-22, 572 of 572): saves and blackouts around the Fast Ship, the Sevii ferry, the railway and the S.S. Tidal, played; no game fault found. No agent is running, and nothing is left that does not need Sasha.

   Then `merge22` (2026-12-23, 597 of 597): every Legacy change ([legacy_build.md](legacy_build.md)), Lugia, Celebi and Suicune at Lv 70, and Navel Rock with Raikou and Entei. The two-console link tests and the player's build's own tests pass on it. No agent is running and nothing is in flight. Merged into `main` on 2026-12-23 with Sasha's yes.

6. **How the lead works:** one agent per piece, each in its own worktree and branch, Sonnet at low effort, at most six; rules for them in [agent_rules.md](agent_rules.md). Merge each into a new `mergeN`, build, run its tests, look at the screenshots (`tools/ditto/lead/shots.py <dir> <out.png> <prefix>`), run the full suite, merge into `kanto-first-visit`, update docs, push. Ask Sasha before merging into `main`. **After every batch** run `python3 tools/ditto/lead/agent_cost.py --markdown > docs/ditto/agent_costs.md` and put each agent's cost in its case-study row: Sasha wants costs tracked, the lead's included. If it cannot be measured, tell Sasha.
7. **Sasha's first real playthrough can start** (2026-12-23), on `pokeemerald_release.gba` from `make release`. The save snapshot is committed, so [save_compat.md](save_compat.md) applies from now on: run `python3 tools/ditto/check_save_layout.py` before giving Sasha a newer ROM. Waiting for Sasha, none of it blocking: questions 89 (evolution levels) and 90 (the Frontier's LV. 50) in [questions.md](questions.md), and whether Raikou should get truer overworld colours (FireRed's own are greenish).

8. **After `merge22`, merged into `main`** (2026-12-23, after the Kanto playthrough passed 15 of 15): Legacy's 26 wild Pokémon picks ([legacy_spawns.md](legacy_spawns.md)), the Pokédex's PLACES page, and Mew's new stats (total 730). None of them changes the save. Sasha's spreadsheet of stats and locations is [in Google Drive](https://docs.google.com/spreadsheets/d/1eUgmE78jyaiUvE1Y1-9I2W1eniZB4sgwvGNXhCpa3Z4/edit); `export_dex_sheet.py` makes a fresh copy, and changes to stats or wild tables do not reach it by themselves. Seven ordinary Johto teams changed with the new spawns (see legacy_spawns.md). Sasha has started playing (3:11, Rustboro Gym) and got this build on 2026-12-23, with the save carried over; the steps are in save_compat.md.
9. **The rest of the Legacy changes are built** (2026-12-23), merged into `main` on 2026-12-24 (612 of 612 in-game tests) and on Sasha's SD card with the save kept: every level-up, TM, tutor and egg move, the move and rule changes, Hoenn and Johto teams, three trades, the berry seller, the egg-move teacher, contest prizes and the Battle Frontier teams. What was built and what was left out: "As built" in [legacy_audit.md](legacy_audit.md). Still to do from it: the rematch teams, whose levels need planning first. The Frontier's new teams have been checked as data and fought in one Battle Tower challenge; the other facilities have not been played. The tests also found a freeze that earlier builds had as well, when a trainer weighed up Mirror Move; it is fixed.

10. **Fixes from Sasha's playthrough** (2026-12-25; Sasha is in Viridian City), on `kanto-first-visit`: Route 135, Tidal Hollow and the Tidal Isle redrawn (`make_sea_link.py`), the PC in Kanto's Pokémon Centers (it turned into another tile after one use), escalators, TVs in Kanto houses, 16 doors in Kanto and Sevii (Oak's lab turned black) and cut grass in Johto (same cause), and Kanto's town map without FireRed's white frame. 616 of 616 in-game tests and the player's build's own tests pass. Saves carry over. Merged into `main` on 2026-12-26; not on Sasha's SD card.
11. **The sea crossing's Pokémon and trainers** (Sasha, 2026-12-26), on `kanto-first-visit`: wild Pokémon in all five maps, Lv 22 to 28, and two trainers in Tidal Hollow whose teams are new to the player (table in [route.md](route.md)). Saves carry over. Merged into `main` on 2026-12-26; on Sasha's SD card since 2026-12-26; Sasha's spreadsheet does not have the new places yet.

12. **Sasha's playtest notes of 2026-12-25 are built** (2026-12-26), on `kanto-first-visit`: Route 114's rocks and Meteor Summit, no two moves at one level, the nurse asks nothing, Secret Power is HM12, more Pokémon and night tables on Hoenn's first routes, Roxanne and Brawly easier. Decisions are in [design.md](design.md); the notes Sasha marked "don't build yet" (level caps since decided, item 14) are in [ideas.md](ideas.md). 618 of 622 in-game tests passed; the other four expected the old levels, the old HM list or a day-only SURSKIT, were updated and pass. The player's build's tests pass. Saves carry over. Whether the two gyms now feel right with a Torchic is Sasha's to judge. Merged into `main` on 2026-12-26 with Sasha's yes, together with items 10 and 11; not on Sasha's SD card.

13. **Marts fit the levels around them** (Sasha, 2026-12-26), on `kanto-first-visit`: new stock in 20 shops of Kanto, Johto and late Hoenn (rule in [design.md](design.md)). Pewter Gym has two more trainers, and hand-made trainers play the battle music of the region they stand in (they had all played Johto's). Tests: the 73 that pass through shops, then the gym, music and Trainer Tower tests; and the full suite of 2026-12-29 (633 of 633). Merged into `main` on 2026-12-29. On Sasha's SD card since 2026-12-26.

14. **Lower level caps in early Hoenn** (Sasha, 2026-12-26), on `kanto-first-visit`: 26, 30, 34, 39 and 42 for the first five gyms (were 30, 34, 39, 44, 46). Cap tests pass. Merged into `main` on 2026-12-29. On Sasha's SD card since 2026-12-26.

15. **IV training is built** (Sasha, 2026-12-26), on `kanto-first-visit`: KIYO, the KARATE KING in Mt. Mortar, makes a Pokémon's IVs perfect one stat at a time ([iv_master.md](iv_master.md)). The save does not grow. 630 in-game tests: all pass, 15 of them after a re-run in the default output folder (the map-picture and animation tests need it) and two shop tests after a fix for the new stock. The player's build passes too. Merged into `main` on 2026-12-29. On Sasha's SD card since 2026-12-26. Not known: how hard the bouts are in real play.

16. **Sasha's SD card has the build of `45f1e0388`** (2026-12-26, everything up to and including IV training), with the save kept: play time 12:44, five Hoenn badges, on Route 21 heading for Pallet. The save was continued and saved again on this build in the emulator first. The old game, save and save states are in `~/Documents/Project Ditto save backups/2026-12-26 before update`. Not yet started on the handheld itself.

17. **TMs in shops show the move's name, power and accuracy** (Sasha, 2026-12-29), on `kanto-first-visit`. Test `kpla_tm_panel`; the shop tests pass, and the full suite of 2026-12-29 (633 of 633). Merged into `main` and on Sasha's SD card since 2026-12-29. Sasha's playtest notes of that day are answered in [questions.md](questions.md) (100 to 109). Sasha's save on 2026-12-29: 20:32, Celadon City, three Kanto badges.

18. **Border pop-in, Zapdos and Kanto's day and night** (Sasha, 2026-12-29), on `kanto-first-visit`: trees and people just over a border no longer pop in (`gen_border_objects.py`); Route 10's boats are gone and Zapdos is Lv 50; 24 Kanto maps have day and night tables ([kanto_wild.md](kanto_wild.md)). Saves carry over. Merged into `main` on 2026-12-29, on Sasha's SD card since 2026-12-29. All 633 in-game tests pass; the player's build loads Sasha's real save.

19. **The Gold Teeth quest** (Sasha, 2026-12-30), on `kanto-first-visit`: the Secret House's prize is the Warden's teeth and he gives Strength for them (design.md, "Strength and the Secret House"). Tests `kpla_gold_teeth*`. The 20 related tests pass; the full suite has not been run on it. Saves carry over, whatever was already picked up. Merged into `main` on 2027-01-01; on Sasha's SD card since 2027-01-01.

20. **The aide's Ditto** (Sasha, 2026-12-30), on `kanto-first-visit`: an EGG from Oak's aide on Route 15 and its breeding rules (design.md, "The aide's Ditto"; `src/daycare.c`). Test `kpla_aide_ditto`; the related tests pass, the full suite has not been run on it. Saves carry over: `check_save_layout.py` reports `PokemonSubstruct0.filler`, because the DITTO's mark (`aideDitto`) is one bit of it, always 0 until now. A save that already had his Exp. Share still gets the EGG. Merged into `main` on 2027-01-01; on Sasha's SD card since 2027-01-01.

21. **Decomp Studio** (Sasha, 2026-12-30): a general editor for trainers, teams and dialogue in its own repository, `../decomp-studio` (private on GitHub: Sasb-Industries/decomp-studio). This repo's side is on branch `trainer-editor` (from `kanto-first-visit`): `decomp-studio.json`, `tools/ditto/editor_overrides.py` and one call in each of five tools, so edits to generated data survive them. Its checks pass on this game, plain pokeemerald and plain pokefirered; no game data was changed. Merged into `main` on 2027-01-01. What comes next for it is in its own `docs/plan.md`.

22. **Cheap Repels and the ULTRA REPEL** (Sasha, 2027-01-01), on `trainer-editor`: see design.md, "Repels". The icon is drawn by `tools/ditto/make_ultra_repel.py`. Test `kqol_ultra_repel`; the shop and bag tests pass, full suite: item 23. Saves carry over; the link fingerprint changes. Merged into `main` on 2027-01-01; on Sasha's SD card since 2027-01-01.

23. **Sasha's SD card has the build of `cb3f9bed6`** (2027-01-01), with the save kept: play time 27:46, five Hoenn badges, saved inside a Kanto mart. The player's build's own tests pass and it loads that save; Sasha chose not to wait for the full suite; it finished afterwards, 623 of 637. The other 14 were not faults in the game: 13 chapters of the Kanto playthrough fell over when Vermilion Gym's sailor turned and battled mid-check (test fixed, all 13 pass), and `kleg_hb_mossdeep` depends on the autopilot's luck (3 wins in 6 replays; not fixed). The old game, save and save state are in `~/Documents/Project Ditto save backups/2027-01-01 before update`.

24. **The Johto pass** (Sasha, 2027-01-02, after reaching Johto) is built, merged into `main` and on Sasha's SD card since 2027-01-02 (build of `8cc859cbb`). Brief and decisions in [johto_pass.md](johto_pass.md), the read-through in [johto_read.md](johto_read.md). All 166 layouts are in FireRed's tiles ([johto_retiling.md](johto_retiling.md)) and Crystal's tiles are out of the game; every scene and line was gone through against Crystal and for a veteran arriving from Kanto; Sevii is optional; the Route 27 ledges are closed and the "you need this" guards gone; gifts fit the level; SILVER, ELM, the leaders and others have battle pictures and map sprites of their own, and eleven Pokémon have map pictures. Full suite: 674 of 675 (11 failed at first: old expectations or luck in the tests, fixed); the one left is `kleg_hb_mossdeep`, which depends on the fight's luck. The player's build passes its own tests and loads Sasha's save of 2027-01-02 unchanged: 30:24, saved on Route 30 on the old tiles (the tiles around the player are redrawn on loading). The old game, save and save states are in `~/Documents/Project Ditto save backups/2027-01-02 before update`. Not yet started on the handheld itself. Questions 110 to 115 in [questions.md](questions.md). Weakest pictures: the Battle Tower hallway, Goldenrod's switch room, the department store's lift.

## Where we are

The whole story can be played from Littleroot to Red: Hoenn to the storm, Kanto, Sevii, Johto, back through Kanto to Indigo, the end of Hoenn's story and its league, then Mt. Silver. All 386 Pokémon can be obtained (`check_dex.py`, 2026-12-22). How each part came about is in [history.md](history.md).

Nothing stands between here and Sasha's first real playthrough.

## Known gaps

- The sea link has no items to find.
- Kanto and Johto trainers without hand-made moves still use the moves from before Legacy's level-up changes: re-running `import_frlg_trainers.py` changes 164 teams, many to much stronger moves (Sludge Bomb, Volt Tackle). Found 2026-12-26 and left alone, because it makes both regions harder: Sasha's call.
- Real cartridges and a real link cable have never been tried.
- Cosmetic: Johto's named people have battle pictures and map sprites of their own (2027-01-02, not yet seen by Sasha); ordinary Johto trainers and townspeople still borrow Emerald's and FireRed's, Pryce, Bugsy and the rest have no cane or net on the map; no door animations in Kanto; the player does not spin on spinner tiles.
- FireRed's Vs. Seeker and Fame Checker, and the link minigames, are left out on purpose.
- Levels in all three regions, and most boss teams, are first drafts to be judged by playing. `check_level_curve.py` only estimates.
- Elm's first starter is lost if the party and all 16 boxes are full (left alone: practically unreachable).
- Not played: the S.S. Tidal from Lilycove to Slateport with a save or blackout on the way, and a blackout after a railway ride. main_menu.c and intro.c were not reviewed.

A player's build is `make release`: it leaves out the ROUTE TESTER in Littleroot Town and the test hooks.

## Playing on real hardware

Asked 2026-12-20; nothing bought or tested. The game fits a normal GBA cartridge (32 MB ROM, 128 KB flash save, real-time clock for day and night). For a Game Boy Advance SP the suggestion was an EverDrive GBA Mini with a microSD card, which holds the game file and its saves and can hold several builds. Use `make release` for a cartridge. It has never run on real hardware.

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
