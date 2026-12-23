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
| [history.md](history.md) | What was built when; old notes, not the current state |
| [questions.md](questions.md) | What waits for Sasha |
| [ideas.md](ideas.md) | Ideas liked but not committed. Do not build from these |
| [tools/ditto/test/README.md](../../tools/ditto/test/README.md) | The in-game test harness: setup, helpers, how to write a test |

## Handoff, 2026-12-22 (read this first)

Sasha's usage was running out, so the running work was closed out. How to go on:

1. `git worktree list` and `git log --oneline -3 <branch>` for each branch below; look for uncommitted work in a worktree before removing it. Agents from the old session no longer run.
2. **`kanto-first-visit` was merged into `main`** on 2026-12-22 with Sasha's yes (`merge19`, `merge20`, `merge21`, `engine-review-2`, `ride-checks`). Ask Sasha again before the next merge into `main`. `retile-johto` and `retile` stay set aside on purpose.
3. **`merge19`** is merged into `kanto-first-visit` (2026-12-22): Fairy moves, smaller fixes, the Fast Ship, boss moves. 484 of 486 passed; the other two looked for the Day-Care at an old place in the save, were fixed and pass.
4. **`merge20`** is merged too (2026-12-22), 520 of 523; the other three were test faults (two expected the Trainer Tower shut), fixed and passing: Latios and Latias, Jirachi, evolution by level, both bikes and other conveniences, Johto's Battle Tower, Trainer Tower, Moonlight and Mew, four reworded lines. All looked at on screen.
5. **`merge21`** is merged too (2026-12-22): Fuchsia's Safari Game, `make release` and bigger bag pockets, learnsets and trainer moves checked, the story lines between the regions ([story_thread.md](story_thread.md)). 554 of 557 passed; the other three were test faults, fixed and passing. The two-console link tests pass too.

   Then `engine-review-2` (2026-12-22, 564 of 564 passed), which holds `loose-ends` and two reads of our own engine code: SHUCKIE can no longer be handed back as the only usable Pokémon, a HEAVY BALL no longer divides by zero, a clock set back no longer freezes daily events and berries, the MAGIKARP record is in, and lines this game had made untrue are corrected. Only NavelRock still has a placeholder marker.

   Then `ride-checks` (2026-12-22, 572 of 572): saves and blackouts around the Fast Ship, the Sevii ferry, the railway and the S.S. Tidal, played; no game fault found. No agent is running, and nothing is left that does not need Sasha.

   **In flight: `merge22`** (worktree `legacy-stats`): every Legacy change ([legacy_build.md](legacy_build.md)), 590 of 590 passed; Lugia, Celebi and Suicune at Lv 70. Still to join it: `navel-rock` (worktree of the same name). Then `merge22` goes into `kanto-first-visit`, and the worktrees `legacy-moves`, `legacy-extras`, `legacy-hoenn-bosses`, `legacy-johto-bosses` and `legacy-stats` can go.

6. **How the lead works:** one agent per piece, each in its own worktree and branch, Sonnet at low effort, at most six; rules for them in [agent_rules.md](agent_rules.md). Merge each into a new `mergeN`, build, run its tests, look at the screenshots (`tools/ditto/lead/shots.py <dir> <out.png> <prefix>`), run the full suite, merge into `kanto-first-visit`, update docs, push. Ask Sasha before merging into `main`. **After every batch** run `python3 tools/ditto/lead/agent_cost.py --markdown > docs/ditto/agent_costs.md` and put each agent's cost in its case-study row: Sasha wants costs tracked, the lead's included. If it cannot be measured, tell Sasha.
7. **Sasha's first real playthrough** waits for Navel Rock (decided: Raikou and Entei, branch `navel-rock`) and for the Legacy changes Sasha approved on 2026-12-22, now being built from [legacy_build.md](legacy_build.md). Before it starts: merge what those decide, run the full suite, `make release`, `run_release.py`, and take the save snapshot (`check_save_layout.py --update`). From then on [save_compat.md](save_compat.md) applies. Tell Sasha when it is safe.

## Where we are

The whole story can be played from Littleroot to Red: Hoenn to the storm, Kanto, Sevii, Johto, back through Kanto to Indigo, the end of Hoenn's story and its league, then Mt. Silver. All 386 Pokémon can be obtained (`check_dex.py`, 2026-12-22). How each part came about is in [history.md](history.md).

What stands between here and Sasha's first real playthrough: Navel Rock (Raikou and Entei, being built) and the approved Legacy changes ([legacy_build.md](legacy_build.md)), then the steps in point 7 above.

## Known gaps

- Real cartridges and a real link cable have never been tried.
- Cosmetic: many Johto people and all Johto trainer pictures are stand-ins; no door animations in Kanto; the player does not spin on spinner tiles.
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
