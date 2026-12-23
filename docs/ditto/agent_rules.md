# Common rules for every agent (read all of this first)

The user is Sasha, who decides the design; the lead merges your branch. You report to the lead.

**Where you work.** Your task names a worktree and a branch. Other agents work in sibling worktrees and the lead tests in the main checkout `/Users/sashajohnson/projects/ProjectDitto`, so every path you edit, and every command that writes, must be inside your own worktree. Start each shell command with `cd <your worktree> &&`, and use absolute paths under your worktree with Read/Edit/Write. Do not create, remove or switch worktrees or branches. Do not push.

**Read first, in your worktree:** `CLAUDE.md` (Hard rules, Save-file space, and every section that touches your task), the "Shared brief" of `docs/ditto/kanto_scripting.md`, and the rows of `docs/ditto/design.md` and `docs/ditto/route.md` that touch your task. FireRed source: `/Users/sashajohnson/projects/.ditto-tools/pokefirered` (read only). Crystal source: `/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal` (read only).

**Decisions.** design.md's Decided table and route.md win. Do not decide a design question yourself and do not treat ideas.md as decided: do the plain FireRed version or leave the stub, and list the question in your report. New dialogue: short, and marked `@ Project Ditto: NEW LINE for Sasha's review`. Write the Kanto rival as {KANTO_RIVAL}. Static and gift Pokémon take their level from the map's stage in `kanto_levels.py` as the brief says, not FireRed's low level; legendaries keep FireRed's level if it is higher.

**Shared files.** Other agents are working at the same time (see your task for who owns what). In shared tables (`data/specials.inc`, `include/constants/ditto_johto_story.h`, `src/data/trade.h`, `include/constants/trade.h`, HAND_OVERRIDES in `import_frlg_events.py`, `include/constants/ditto_kanto_story.h`) only append your own lines, in the numbers your task gives you. Save space: SaveBlock1 is 92% full; add nothing to the save structs, prefer flags to vars, and report the usage lines the build prints.

**Hand scripts.** After any, `python3 tools/ditto/check_script_traps.py` must report 0. Write dialogue in the original games' tone and voice, as if it had always been there; no em dashes.

**Commits.** Commit after every set piece, and before any long test run, so nothing is lost if you are cut off. Never commit ROMs, saves or screenshots. End each message with `Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>`.

**Building and testing** (this replaces the brief's "run the full suite"): `make modern -j3`. `export DITTO_MGBA=/Users/sashajohnson/projects/.ditto-tools/mgba/build/mgba-headless; python3 tools/ditto/test/run.py <name filter>`. Six agents share this machine, so run only your own tests while working. At the end run your own tests plus the older tests that walk your maps. Do NOT run the whole suite: the lead does at merge. Play each set piece with real inputs, assert its flags, items, party and position, and look at the screenshots yourself with Read. A black screenshot is mid-fade: wait longer and take it again, do not count it as looked at.

**Before reporting:** `git merge kanto-first-visit` into your branch, rebuild, re-run the four `import_frlg*.py <pokefirered>` tools and `import_crystal.py`, `import_crystal_trainers.py`, `import_crystal_events.py`, `import_crystal_wild.py <pokecrystal>` (in that order): `git status` must stay clean. After objects are reordered, `touch data/event_scripts.s`. In a conflict inside a `@ BEGIN/END ditto:` block take either side and re-run the importer; elsewhere keep both sides.

**Report** (under 700 words, plain facts): branch and last commit; table of set pieces with done / stub and how each was verified; what you did NOT finish or did NOT verify, stated plainly; substitutions; roadblocks and the evidence they hold; flags, vars and engine or importer changes; tests run with exact pass counts; stubs left with reasons; new lines for Sasha; questions for Sasha. Do not edit `CLAUDE.md`, `docs/ditto/status.md` or `docs/ditto/agent_case_study.md`. Do not claim a check you did not run.
