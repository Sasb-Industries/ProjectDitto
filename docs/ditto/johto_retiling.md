# Redrawing Johto in FireRed's tiles

Decided by Sasha on 2027-01-02: Johto drops Crystal's Game Boy tiles for FireRed's, and stays faithful otherwise:
same rooms, same size, same walls and doors on the same cells. The question to ask of every map is *what would
Game Freak have drawn if FireRed had included Johto?*

Collision, elevation and behaviour stay Crystal's on every cell, and the tool proves it (`--check`). Only pictures
change. The player must be able to read the map from the picture: what looks solid is solid, what looks open is open.

## How it works

`tools/ditto/import_crystal.py` converts Crystal's maps and keeps the result in `tools/ditto/johto_retile/crystal/`.
`tools/ditto/retile_johto.py` draws each map from a text file, `tools/ditto/johto_retile/<Layout>.txt`. Read its
docstring first: it explains the drawings, tokens, stamps and options.

| To | Run |
|---|---|
| see Crystal's map beside your drawing | `retile_johto.py --show <Layout> build/x.png` |
| see FireRed's metatiles with their ids | `retile_johto.py --sheet PokemonCenter build/x.png` (`G` outdoors, `B` rooms) |
| copy from one of FireRed's maps | `retile_johto.py --firered <KantoMap> build/x.png` (ids as text, and the picture) |
| see where FireRed uses a metatile | `retile_johto.py --where PalletTown:281` |
| build the tilesets and check them | `retile_johto.py --only <Layout> ...` |
| see it in the game | `make modern`, then `tools/ditto/tour.py <Map> ...` |

Good examples: `NewBarkTown.txt`, `CherrygroveCity.txt` (outdoors, by rule plus stamps), `PlayersHouse1F.txt` (a room
by hand), `rules_outdoor.py` (drawing by rule), `make_rooms_art.py` (new art from FireRed's own pixels).

## Rules for the eye

1. **Look at every picture you make**, beside Crystal's and beside a FireRed room of the same kind. Compare them
   at 2x or 3x. "It builds" and "--check is OK" say nothing about looks.
2. Use whole FireRed furniture with all its parts: most things have a top on the wall or the row behind, a body, and
   a shadow or foot on the floor in front. Copy the full column from a FireRed map, never half a table.
3. Floor under a wall is the shaded floor (B:009 for the olive house). Rugs, tables and counters need their edges.
4. A wall is two rows: top with the white cap, bottom with the skirting. Crystal's rooms have the same two rows.
5. Walkable cells must look walkable and solid cells solid. Where Crystal has furniture, put FireRed's nearest
   thing (stove, bookshelf, TV, plant, statue), in the same cells. What a sign or person's text calls a thing
   ("It's a TV!") must still be that thing.
6. Variety as FireRed has it: not every house the same. Use the three house looks of `B`, and the other building sets.
7. Landmarks keep their character (Sprout Tower's swaying pillar, Burned Tower's holes, the Lighthouse lamp, the
   gyms' puzzles). If FireRed has nothing for it, look at Emerald's tilesets (`Em/<Name>:`), then draw it: a PNG in
   `johto_retile/art/`, in the same pixel style and with colours taken from FireRed's palettes, made by a
   `make_*.py` beside it. Art must sit in the scene: same light (top left), same outline colour, same scale.
8. People and item balls stand on cells: check in the game (`tour.py`) that nobody stands inside furniture.
9. Anything a person's reflection could fall on is handled by the tool.

## Rooms: the recipe

Crystal's rooms have one row of wall where FireRed's have two. `BillsFamilysHouse.txt` shows how they fit: furniture
that stands on a solid second row keeps FireRed's full wall behind it (`B:02B` over `B:033`), and where the player can
walk in the second row the wall is one cell high (`o.low`, `o.pic`, `o.win`, `o.tv`, `o.pc`, `o.plant`, `o.dl o.dr`
from `low.inc`, made by `make_low_walls.py`, in the looks `o` `g` `s` `p`). Mats, side-door mats, stairs, ladders and
flower troughs are in `rooms.inc` and `low.inc`. `q(a,b,c,d)` puts a cell together from quarters of four metatiles:
that makes counter corners (`IlexForestAzaleaGate.txt`). Look at these drawings before you start: the shared house,
`AzaleaPokecenter1F`, `AzaleaMart`, `Route29Route46Gate`, `ElmsHouse`, `GoldenrodFlowerShop`.

After a `git checkout` of built files, run the tool without `--only` once: `--only` rewrites `layouts.json` for every
map but builds only the sets you name.

## Tiles that move

A rules module may have `frames(c)`: for a token, the eight or so tokens it shows in turn, sixteen game frames each
(`rules_tower.py`: the swaying pillar of Sprout Tower and Tin Tower). Only the 8x8 tiles that differ move, they are
never shared with still ones, and the tool writes the C (`anim.h` in the set's folder, `src/data/tilesets/johto_fr_anims.h`).
All frames of a tile must fit one palette. Test: `jp_tower_sway`.

## Limits

A set holds 384 new metatiles, 384 tiles and six palettes of 15 colours; the tool stops if a set is too full. Maps that
look alike should share a set; maps with very different colours should not. Pictures that are the primary's own
(`G:`/`B:` below 280) cost nothing.

## Pictures that scripts change

Some scripts use `setmetatile` with Crystal's numbers. Give each such picture an `extra` line in the drawing and use
the constant it makes (`METATILE_Johto_<Set>_<NAME>`, in `include/constants/ditto_johto_metatiles.h`) in the script.
Find them with `grep -n setmetatile data/maps/<Map>/scripts.inc`.

## Working in parallel

One agent owns a family of layouts and its sets. Commit only `tools/ditto/johto_retile/**` (not `crystal/`) and the
scripts whose `setmetatile` numbers changed. The built files (`data/layouts`, `data/tilesets/secondary/johto_fr_*`,
`src/data/tilesets/*.h`, `layouts.json`, the constants header) are rebuilt at the merge: leave them uncommitted, and
run `git checkout` on them before you commit or merge.
