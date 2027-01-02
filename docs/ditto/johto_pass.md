# The Johto pass (2027-01-02)

Sasha reached Johto on the real playthrough and it fell apart: people marched between two tiles, SILVER backed into the lab's wall, lines greeted a five-region veteran as a child with a first Pokémon, and item balls held POTIONs. Every example Sasha gave stands for a category. This pass checks every Johto map for every category. The quality of the result is all that counts; there is no hurry.

## Decided by Sasha, 2027-01-02

1. **Johto is drawn in FireRed's tiles** (replaces "Johto keeps Crystal's tiles"). Maps stay faithful: same size, same paths, same collisions.
2. **The Sevii Islands are never forced.** As in FireRed: the game can be finished without going there.
3. **No guard stands in the way just to say "you need X".** Kanto to Johto is a natural dead end: with SURF the player can walk up to Tohjo Falls, and only WATERFALL gets past it, in both directions.
4. **Dialogue fits this player and this direction of travel.** Lines that explain what the player has known for two regions are replaced with something better.
5. **Items fit a team at level 50 and up.** No POTION, ANTIDOTE, POKé BALL or the like, whether on the ground or given by somebody.

## Who the player is in Johto

A trainer of about 12 from LITTLEROOT (the family moved there from NEW BARK TOWN), with five Hoenn and seven Kanto badges, a team at level 50 to 55, the National Pokédex, both bikes, and every basic HM. They beat GIOVANNI at SILPH CO. and came here on TEAM ROCKET's trail. They arrive from the EAST, over Route 26, Route 27 and Tohjo Falls. Levels by area: `tools/ditto/johto_levels.py`. Story between regions: [story_thread.md](story_thread.md).

## The comb: what to check on every map

Read Crystal's own script of the map (`maps/<Name>.asm`) beside ours, line by line. Do not trust that an earlier pass did it right: that pass is what broke.

**People and scenes**
- Compare every `applymovement`, `follow`, `turnobject`, `moveobject`, `pause`, `disappear`, `appear` and sound with Crystal. The usual faults: a `follow` left out (the follower then ends one tile off and walks into a wall), a `turnobject` dropped, a jump that should keep its facing, somebody vanishing in plain sight where Crystal walks them off screen, both people moving when one should wait.
- Trace every path on the map: where each person starts, for every side the player can talk from and every trigger tile, and where each ends. Nobody may enter a wall, water, furniture, a sign or another person. The test build reports this by itself: `run.py` prints `BADSTEP` lines (scripted steps into a wall, onto water or onto somebody). Play every scene from every side it can be started and have no unexplained BADSTEP.
- Who stands where, facing where, and do they move as Crystal has it (`object_event` line)? Does a person stand on a tile that makes sense, and never block the only way?
- After the scene: is the person gone, back, or changed as Crystal has it? Leave the map and come back; save and reload state where it matters.
- Trainers' sight and the lines before and after a battle.

**Words**
- Read every line in the map, generated ones too. Ask: does it make sense said to this player, arriving from Kanto, at this point of this game's story, with this game's features (no POKéGEAR, phone, radio cards, no MOBILE, no Time Capsule)? Does it explain basics the player has known for two regions (saving, catching, what a POKéMON CENTER, TM, badge or Berry is)? Does it point the wrong way, or call something far that is near? Does the same person contradict themselves between two lines (talked to, then triggered)?
- Keep what is good. Most of Crystal's lines have charm and are about Johto: leave them exactly alone. Replace only what is wrong, stale or a beginner's lesson, with something that gives the person a small life, a hint about something real in THIS game (a Pokémon, place, item, person or secret that exists: check it), or a reaction to the player having come from Hoenn and Kanto. Same voice as the originals, short, no em dashes, 2 lines a page, 208 px wide.
- Mark each new line `@ Project Ditto: NEW LINE for Sasha's review`.

**Items**
- Ground items are done: `tools/ditto/johto_items.py` (add to it if you find one that is still weak). Gifts in hand scripts are yours: anything a level 50 team has no use for becomes something worth having (NUGGET, BIG PEARL, PP UP, vitamins, MAX REVIVE, FULL RESTORE, ULTRA BALLs, a good held item that fits the giver). No TM that the game already gives for free elsewhere. Change the words that name the item. Key items, story items and the gym TMs stay.

**Everything else**
- Anything that looks wrong, unfinished, out of place or against this story: fix it, or report it if it is a design question.

## How a change is made

- Generated scripts sit between `@ BEGIN ditto:import_crystal_events` and `@ END`. To change one, define its label outside the block (the importer then stops generating it), then run `python3 tools/ditto/import_crystal_events.py <pokecrystal>`, `touch data/event_scripts.s` and build.
- Object positions, movement types and ranges come from Crystal through the importer; its docstring, `HAND_OVERRIDES` and `DROP_OBJECTS` say how to depart from it.
- Save compatibility (docs/ditto/save_compat.md): a real playthrough is in Johto right now. Never renumber or reuse a flag, var, item or trainer id; never change what an existing flag means. A player who is already past a scene must not be stuck or get it twice.
- Do not touch `map.bin`, `border.bin`, layouts or tilesets: the retiling owns them.

## The read-through

[johto_read.md](johto_read.md) (2027-01-02) lists every map read in order of play, and every gift and pickup with the level there.
