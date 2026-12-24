# What a save survives

A playthrough is played on the player's build (`make release`, `pokeemerald_release.gba`). This is what may still change underneath a save, and what may not.

## The check

```bash
make modern -j3
python3 tools/ditto/check_save_layout.py --update    # once, when the playthrough starts; commit save_layout.json
python3 tools/ditto/check_save_layout.py             # before giving the player a newer ROM
```

Then try the player's real save on the new ROM (a copy; the file itself is not touched):

```bash
make release -j3
python3 tools/ditto/test/release/run_release.py --save "/path/to/Project Ditto.srm"
```

Replace the ROM under the same file name, so the emulator finds the save. **Emulator save states do not survive a new ROM** (they hold code addresses): save in the game first, and move the old states away. Back up the ROM, save and states before swapping.

`check_save_layout.py` exits 1 and lists "BREAKS SAVES" if a saved struct member moved or changed size, or if an item, flag, var, trainer, move, species, ability, map (group and number), layout, map section or similar id changed number or disappeared. "Safe additions" are new ids and new room at the end of a save block. A rename is reported as breaking: it is safe only if the number still means the same thing.

The snapshot in `tools/ditto/save_layout.json` was taken on 2026-12-23, for the build Sasha's first playthrough starts on. Do not run `--update` again while that playthrough lasts, except to add safe additions.

## May change freely

- Scripts and text. A script running when the game was saved does not exist (saving happens from the menu or a finished script).
- Trainer parties, wild tables, species stats, types, moves' power and effects, learnsets, evolutions, prices, marts, music data, graphics.
- New items, trainers, species-independent tables, flags and vars **appended** in free space. A new flag or var reads 0 in an old save, so write it so that 0 means "not yet".
- New maps **appended** at the end of their map group, new groups and new layouts appended at the end.

## May change, with care (the tool does not see these)

- **The map the player saved on.** The save keeps the current map's object list, the NPCs on screen and the player's position. After a change to a map's `object_events`, a save made on that map has stale objects, and their scripts are matched **by position in the list**, until the player leaves the map. Add objects at the end of the list; do not reorder or delete. After a layout change the player can load inside a wall.
- **Warps.** Saved warps (escape, dive, elevator, Pokémon Center) name a warp by map and number, or by coordinates. Append warps; do not reorder them. A heal spot's coordinates are copied into the save, so a moved Pokémon Center door needs the player to visit a Center again.
- **Tables a save points into by index without a named constant:** easy chat word lists, rematch and in-game trade tables, the Frontier's trainer and Pokémon lists, berry tree ids placed on maps. Append only.
- **A species' growth rate** changes the level of boxed Pokémon (only experience is stored). **Gender ratio** and **ability slots** change existing Pokémon's gender and ability.
- **Meaning.** Keeping a flag's number but using it for something else breaks a save just as moving it does. A story flag that new code expects to be set is not set in a save that passed that point already.

## May not change

- The order or number of existing flags, vars, items, species, moves, abilities, trainers (their beaten flags follow the id), map sections, layouts and map group/number pairs.
- The layout of `SaveBlock1`, `SaveBlock2`, `PokemonStorage` and the Pokémon structs: every array size in them (bag pockets, PC, boxes, flags, vars, object events). Growing one in the middle moves everything after it. Only growth at the very end of a save block is safe, and a Pokémon struct may not grow at all.
- The save format: sector count, sector order, signature.
- `DITTO_FLAGS_START`, `DITTO_VARS_START`, `MAX_TRAINERS_COUNT` and the importers' flag manifests (`*.flags.json`, append-only).

## Do not mix builds

Keep the playthrough on the release ROM. A save from the test build loads, but if it was made in Littleroot Town it still holds the route tester, which the release ROM does not have. Saves made before the key-item pocket grew (53 slots) do not load correctly in any current build.
