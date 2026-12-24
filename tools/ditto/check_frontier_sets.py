#!/usr/bin/env python3
"""Check the Battle Frontier's and Battle Tents' Pokemon (Emerald Legacy's sets since 2026-12-23).

    python3 tools/ditto/check_frontier_sets.py          # problems; exit status 1 if any
    python3 tools/ditto/check_frontier_sets.py --moves  # also list moves a species cannot learn here

Problems: a banned Pokemon in a set or a brain's team, a trainer's list naming a set that does not
exist or with too few different Pokemon to fill a team of four at Lv. 50, a doubled move, and a
Factory range that is out of order. Moves a species cannot learn are only listed: Emerald's own
sets have some too (event moves).
"""
import re, sys
import check_moves as cm
from check_trainer_moves import Checker

D = "src/data/battle_frontier/"
SET = re.compile(r"\.species = SPECIES_(\w+),\s*(?:\.heldItem = \w+,\s*\.fixedIV = \w+,\s*\.nature = \w+,\s*\.evs = \{[^}]*\},\s*)?\.moves = \{([^}]*)\}")


def main():
    bad, odd = [], []
    c = Checker()
    util, mons, tent = (cm.read(p) for p in ("src/frontier_util.c", D + "battle_frontier_mons.h", D + "battle_tent.h"))
    ban = set(re.findall(r"SPECIES_(\w+)", util[util.index("gFrontierBannedSpecies[]"):].split("};")[0]))
    i = util.index("sFrontierBrainsMons[")
    brains = util[i:util.index("\n};", i)]
    n = 0
    for where, text in (("frontier", mons), ("tent", tent), ("brain", brains)):
        for m in SET.finditer(text):
            n += 1
            sp, mv = m[1], [x for x in re.findall(r"MOVE_\w+", m[2]) if x != "MOVE_NONE"]
            if sp in ban:
                bad.append(f"{where}: {sp} is banned")
            if len(set(mv)) != len(mv):
                bad.append(f"{where}: {sp} has a move twice: {mv}")
            odd += [f"{where}: {sp} {x}" for x in mv if not c.can(sp, x)]
    header = cm.read("include/constants/battle_frontier_mons.h")
    ids = {k: int(v) for k, v in re.findall(r"#define (FRONTIER_MON_\w+)\s+(\d+)", header)}
    high = int(re.search(r"FRONTIER_MONS_HIGH_TIER\s+(\d+)", header)[1])
    count = int(re.search(r"NUM_FRONTIER_MONS\s+(\d+)", header)[1])
    if sorted(ids.values()) != list(range(count)):
        bad.append("the ids have gaps or repeats")
    species = dict(re.findall(r"\[(FRONTIER_MON_\w+)\] = \{\s*\.species = (\w+)", mons))
    if set(species) != set(ids):
        bad.append(f"sets and ids differ: {sorted(set(species) ^ set(ids))[:5]}")
    items = dict(re.findall(r"\[(FRONTIER_MON_\w+)\] = \{[^}]*\},\s*\.itemTableId = (\w+)", mons))
    text = cm.read(D + "battle_frontier_trainer_mons.h")
    defs = {m[1]: re.findall(r"FRONTIER_MONS?_\w+", m[2]) for m in re.finditer(r"#define (FRONTIER_MONS_\w+)((?:[^\n]*\\\n)*[^\n]*)", text)}
    for name in defs:       # a list may include another
        defs[name] = [y for x in defs[name] for y in (defs[x] if x in defs else [x])]
    for name, lst in defs.items():
        sets = [x for x in lst if x.startswith("FRONTIER_MON_")]
        bad += [f"{name}: no set {x}" for x in sets if x not in ids]
        low = [x for x in sets if ids.get(x, 0) <= high]
        if sets and (len({species.get(x) for x in low}) < 4 or len({items.get(x) for x in low}) < 4):
            bad.append(f"{name}: fewer than four different Pokemon or items at Lv. 50")
    fac = cm.read("src/battle_factory.c")
    for a, b in re.findall(r"\{(FRONTIER_MON_\w+),\s*(FRONTIER_MON_\w+)\}", fac):
        if not ids.get(a, 9999) < ids.get(b, -1):
            bad.append(f"Factory range {a}..{b}")
    print(f"{n} sets, {len(defs)} lists: {len(bad)} problem(s); {len(odd)} move(s) the species cannot learn here")
    print("\n".join(bad + (odd if "--moves" in sys.argv else [])))
    sys.exit(bool(bad))


if __name__ == "__main__":
    main()
