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
2. **`kanto-first-visit` is ahead of `main`**: it has `merge19` and `merge20`. Ask Sasha before merging into `main`. `retile-johto` and `retile` stay set aside on purpose.
3. **`merge19`** is merged into `kanto-first-visit` (2026-12-22): Fairy moves, smaller fixes, the Fast Ship, boss moves. 484 of 486 passed; the other two looked for the Day-Care at an old place in the save, were fixed and pass.
4. **`merge20`** is merged too (2026-12-22), 520 of 523; the other three were test faults (two expected the Trainer Tower shut), fixed and passing: Latios and Latias, Jirachi, evolution by level, both bikes and other conveniences, Johto's Battle Tower, Trainer Tower, Moonlight and Mew, four reworded lines. All looked at on screen.
5. **Still with agents.** If one was cut off, start a fresh one on its branch with "continue from the commits".

   | Branch | State |
   |---|---|
   | `story-thread` | The lines that tie the regions together, `story_thread.md` (flags 493-499) |
   | `safari` | Fuchsia's Safari Game: finished, merged into `merge20`, waits for the next full test run |
   | `move-facts` | Learnsets written from memory checked against a source, impossible trainer moves |
   | `release-build` | A build without test aids, key-item pocket count, save-layout check |

6. **How the lead works:** one agent per piece, each in its own worktree and branch, Sonnet at low effort, at most six; rules for them in [agent_rules.md](agent_rules.md). Merge each into a new `mergeN`, build, run its tests, look at the screenshots (`tools/ditto/lead/shots.py <dir> <out.png> <prefix>`), run the full suite, merge into `kanto-first-visit`, update docs, push. Ask Sasha before merging into `main`. **After every batch** run `python3 tools/ditto/lead/agent_cost.py --markdown > docs/ditto/agent_costs.md` and put each agent's cost in its case-study row: Sasha wants costs tracked, the lead's included. If it cannot be measured, tell Sasha.
7. **Sasha's first real playthrough has to wait** until every piece that changes the save is merged, and questions 79 and 80 have been discussed. Tell Sasha when it is safe.

## Where we are

The whole story can be played from Littleroot to Red: Hoenn to the storm, Kanto, Sevii, Johto, back through Kanto to Indigo, the end of Hoenn's story and its league, then Mt. Silver. All 386 Pokémon can be obtained (`check_dex.py`, 2026-12-22). How each part came about is in [history.md](history.md).

What stands between here and Sasha's first real playthrough:

1. The branches in the table above, merged and through a full test run.
2. Questions 79 (Navel Rock) and 80 (moves after the split), with Sasha.
3. The player's build without test aids (`release-build`), booted and saved in.

## Known gaps

- Real cartridges and a real link cable have never been tried.
- Cosmetic: many Johto people and all Johto trainer pictures are stand-ins; no door animations in Kanto; the player does not spin on spinner tiles.
- FireRed's Vs. Seeker and Fame Checker, and the link minigames, are left out on purpose.
- Levels in all three regions, and most boss teams, are first drafts to be judged by playing. `check_level_curve.py` only estimates.
- The Rock Climb learners and the Fairy learnsets were written from memory and need checking against a source.
- DIANNE's Lanturn knows Earthquake, which it cannot learn.
- Test helper: `beaten()` in `helpers/hoenn.lua` sets the wrong flag for trainer ids from 864 up; use `ktrFlag()`.

To leave out of a player's build: the ROUTE TESTER in Littleroot Town and `DITTO_TEST_HOOKS` in `include/config.h`.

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
