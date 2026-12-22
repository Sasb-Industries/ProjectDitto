#!/bin/zsh
# usage: merge_check.sh <worktree> <logname> [jobs, default 4]; builds, checks importers, runs the whole suite
cd $1 || exit 1
export DITTO_MGBA=/Users/sashajohnson/projects/.ditto-tools/mgba/build/mgba-headless
S=$PWD/build/lead; mkdir -p $S; P=/Users/sashajohnson/projects/.ditto-tools/pokefirered; C=/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal
for t in import_frlg import_frlg_events import_frlg_wild import_frlg_trainers import_frlg_tower; do python3 tools/ditto/$t.py $P >/dev/null 2>&1 || echo "FAIL $t"; done
for t in import_crystal import_crystal_trainers import_crystal_events import_crystal_wild; do python3 tools/ditto/$t.py $C >/dev/null 2>&1 || echo "FAIL $t"; done
echo "importer diff:"; git status --short
python3 tools/ditto/check_johto_reach.py --self-check 2>&1 | tail -1
make modern -j4 > $S/$2.build.log 2>&1; echo "build $?"; grep -E 'SaveBlock|PokemonStorage' $S/$2.build.log; grep -i ' error\|Error ' $S/$2.build.log | head
[ -f pokeemerald_modern.gba ] || exit 1
python3 -u tools/ditto/test/run.py -j ${3:-4} > $S/$2.log 2>&1; echo "suite exit $?"; tail -4 $S/$2.log; grep -iE '^ *fail|FAILED' $S/$2.log | head -30
