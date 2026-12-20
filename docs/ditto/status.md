# Project Ditto — status and roadmap

Last updated: 2026-12-19.

This is the first file to read in a new session. It says where the project stands, what is in flight, and what to do next. Keep it current: update it in the same commit as any work that changes what is true here. Nothing important should live only in a chat.

Other files to read before working:

| File | What it holds |
|---|---|
| [CLAUDE.md](../../CLAUDE.md) | How to build, test and edit; hard rules; where things are; how each importer works |
| [design.md](design.md) | Every decision made, and the questions still open for the group |
| [route.md](route.md) | The story route, region links, gates, field moves, legendaries, level cap, build order |
| [ideas.md](ideas.md) | Ideas liked but not committed. Do not build from these |
| [tools/ditto/test/README.md](../../tools/ditto/test/README.md) | The in-game test harness: setup, helpers, how to write a test |

## Where we are

**Phase 1, the route skeleton, is done and on `main`.** The whole story route can be walked with placeholders: three regions joined on foot, every gate, the new HMs, placeholder gym leaders and HM givers, a placeholder railway, and 36 in-game tests.

**Phase 2, Kanto's first-visit content, is in progress on the branch `kanto-content`.** Nothing from it is on `main` yet.

### Done on `kanto-content`

- **Save space freed.** Mystery Gift and e-Reader storage are cut. The main save block went from 99% to 87% full. There is room for 1,408 more trainers, a block of 2,048 content flags (`DITTO_FLAGS_START`) and 64 variables (`DITTO_VARS_START`).
- **Wild Pokémon.** All 66 Kanto mainland maps that had wild Pokémon in FireRed have them again, FireRed and LeafGreen merged. Tool: `tools/ditto/import_frlg_wild.py`.
- **The Kanto level table.** `tools/ditto/kanto_levels.py` maps all 256 Kanto maps to a stage with wild, trainer and gym-ace levels. Every Kanto tool reads it. Tune levels there, not in generated data.
- **FireRed's NPC sprites.** 132 ported as `OBJ_EVENT_GFX_KANTO_*`. Graphics ids are 16-bit now. Tool: `tools/ditto/port_frlg_sprites.py`; mapping in `tools/ditto/frlg_gfx_map.py`.
- **Trainers as data.** 468 Kanto mainland trainers (ids 864–1332, including the Elite Four, champion and rematch variants) and 136 Sevii trainers (1333–1468); 803 ids left for Johto. 19 FireRed trainer classes and 61 trainer pictures ported. Parties are re-levelled from `kanto_levels.py`. Tool: `tools/ditto/import_frlg_trainers.py`; hand-built teams for the leaders, Giovanni, the rival, the admins and the league are in `tools/ditto/kanto_trainer_teams.py`; mapping in `tools/ditto/frlg_trainer_map.py`. Two battles were fought and won in the game with the right party, flag and prize money.
- **The Kanto rival's name** is the player's choice: saved (8 bytes), default BLUE, text placeholder `{KANTO_RIVAL}`, shown in battle, set by `special NameKantoRival`. The Oak's lab scene that calls it is not written yet. Cosmetic: the naming screen shows an empty shadow where the player's icon would be.
- **Importer fix.** Re-running `import_frlg.py` no longer reorders the map or layout lists.
- **Tests.** 41 of 41 pass, including a real save, reset and continue.

### In flight when this was written

One piece of work was running as an agent in a git worktree. An agent does not survive the session that started it, but its commits stay on its branch. In a new session, check the branch: if it has commits beyond `kanto-content`, review them, build, run the tests and merge; if it is empty or half-done, redo the piece from the description here.

| Piece | Branch | What it should deliver |
|---|---|---|
| Kanto NPCs, signs and items | `worktree-agent-a822bad8158ecd039` | `tools/ditto/import_frlg_events.py`; FireRed's object, sign, hidden-item and trigger events on all 256 maps; generated scripts for item balls, hidden items, signs, plain talkers, ordinary trainers, Pokémon Centers and Marts; marked placeholder stubs for everything else; flags allocated from the content block; a story-ordered list of what needs hand scripting |

The events tool was started before the trainer data merged, so it may carry stand-in trainer defines. Remove them when merging.

## What to do next, in order

1. **Merge the in-flight piece** (above), build, run all tests, look at the screenshots.
2. **Hand-script Kanto's first visit**, area by area in story order, from the events tool's list of stubs (grep `@ Project Ditto placeholder:`). Each area gets in-game tests. Rough order:
   1. Arrival: Route 21, Pallet Town, Oak's lab (Norman sent the player to Oak), Route 1, Viridian. The Rocket blockade on Route 21 goes in here.
   2. Viridian Forest, Pewter, Brock.
   3. Route 3, Mt. Moon, Cerulean, Misty, Routes 24–25, Bill.
   4. Vermilion, S.S. Anne, Lt. Surge, Diglett's Cave.
   5. Rock Tunnel, Lavender, Celadon, Erika, Rocket Hideout, Pokémon Tower.
   6. Snorlax, Routes 12–18, Fuchsia, Koga, Safari Zone.
   7. Saffron, Silph Co., Sabrina. Beating Giovanni lifts the blockade.
   8. Routes 19–20, Seafoam, Cinnabar, Mansion, Blaine.
3. **Replace the placeholder gym leaders with real battles** as each area is scripted. The seven first-visit leaders give their badge and FireRed's TM after a real fight.
4. **Play-test the whole first visit** end to end, then open a pull request from `kanto-content` to `main`.
5. **Sevii Islands 1–3** (not imported yet), which belong to this leg. Until then Waterfall is handed out on Cinnabar as a stand-in.
6. **Johto content**, then the Kanto return (Viridian Gym, Victory Road, Indigo, Sevii 4–7), then the Hoenn return. See the build order in route.md.

## Decisions waiting on Sasha

- **The railway can open before Indigo.** It opens on returning to Hoenn with the eighth Johto badge, which a player can do before clearing Indigo. It skips no gate. Gate it on `FLAG_DITTO_INDIGO_CLEARED` or leave it?
- **Kanto to Johto works with Surf alone.** Crystal's one-way ledge on Route 27 skips Tohjo Falls in that direction. The gate guard still needs seven Kanto badges. Close the ledge or leave it?
- **Moonlight.** In the game for now; Sasha is raising it with the group.
- **The hand-built Kanto teams** in `tools/ditto/kanto_trainer_teams.py`: shown to Sasha on 2026-12-19, awaiting comments. The Viridian Gym, Elite Four, champion and admin teams are first drafts.
- **Kanto battle music.** Rocket and Giovanni use Emerald's Aqua/Magma music, the rival Emerald's rival music, leaders Emerald's gym music. FireRed's own songs are in the ROM (`MUS_RG_*`) and could be used for Kanto.

## Known gaps and things not yet built

Content:
- Kanto has wild Pokémon and, once the in-flight work lands, NPCs and trainers. Its cutscenes, gyms, roadblocks and Rocket story are not scripted.
- Johto has no NPCs, signs, trainers, items or wild encounters, apart from headbutt trees still at Crystal's level 10.
- Sevii Islands are not imported.
- Indigo's Elite Four is a guard who checks badges. Kanto's and Johto's gym leaders hand over badges without a battle.
- Strength has no story gate and Kanto has no boulders placed by hand yet. Flash is not a real gate until Rock Tunnel's content is in.

Systems:
- The level cap (route.md) is not implemented.
- Fly opens only Hoenn's map; there is no town map or Fly for Kanto or Johto. The Pokédex area screen shows only Hoenn.
- Kanto's Safari Zone game, Game Corner, fossil revival, Vs. Seeker and other FireRed-only mechanics are not ported.
- The checker that all 386 species are obtainable does not exist. Extra Gen 2–3 placement in Kanto waits on it.
- The in-game tests have no general battle helper.
- The Rock Climb learner list was written from memory and needs checking. TM28 is a Rock Slide placeholder.

Art and sound:
- Kanto uses FireRed's tilesets and Johto uses Crystal's Game Boy Color tiles. The plan for 1.0 is everything in Emerald's style, by a converter tool that does not exist yet.
- At most 8 NPC colour sets can be on screen at once.

Small known bugs:
- `beaten()` in `tools/ditto/test/helpers/hoenn.lua` sets the wrong flag for trainer ids from 864 up. Use `ktrFlag()` in `helpers/kanto_trainers.lua` for Kanto trainers.
- Sevii trainer levels are provisional (Islands 1–3 at 48–55, 4–7 at 72–80) and rematch levels are a guess; `kanto_levels.py` has no Sevii stages yet.
- Kanto trainers of classes shared with Emerald pay Emerald's prize money, not FireRed's.
- Pokémon Mansion 3F: three hole-landing tiles push the player into a wall. One-line importer fix.
- The Lilycove questionnaire still says it enables Mystery Gift.
- The Fossil Maniac's brother still mentions Dig the old way.
- Blackthorn Gym has no boulders, so its pits are open. The Mahogany Whirlpool giver uses Drake's sprite.

To remove before 1.0: the ROUTE TESTER in Littleroot Town, and `DITTO_TEST_HOOKS` in `include/config.h`.

## Things outside the repo

These live beside the repo in `../.ditto-tools/` and are not committed. A new machine needs them again.

| What | Where | Why |
|---|---|---|
| mGBA built headless with Lua | `../.ditto-tools/mgba/build/mgba-headless` | Runs the in-game tests. Build steps and one needed source patch are in the test README |
| FireRed source (`pret/pokefirered`) | `../.ditto-tools/pokefirered` | Input to every `import_frlg*` and `port_frlg*` tool |
| Crystal source (`pret/pokecrystal`) | `/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal` | Input to `import_crystal.py` and the music converter |

## How the work is done

- Sasha decides design; anything Sasha has decided is in design.md or route.md. When a new design question comes up, ask, then record the answer in those files in the same sitting.
- Large pieces are handed to agents in separate git worktrees, at most five at a time (Sasha's machine cannot take more). Each gets a narrow brief, files it owns, and files it must not touch. One agent edits a given map at a time.
- Every piece is verified in the running game with the headless tests, and someone looks at the screenshots. A model of the map data is not enough: the play-tests found bugs the models missed.
- Commit and push in chunks that each make sense on their own. Large work goes on a branch and merges by pull request.
