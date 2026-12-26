#!/usr/bin/env python3
"""Spreads out level-up moves so that no Pokemon learns two at one level (Sasha, 2026-12-26).

    python3 tools/ditto/spread_learnsets.py          # rewrite src/data/pokemon/level_up_learnsets.h
    python3 tools/ditto/spread_learnsets.py --check  # exit 1 if two moves still share a level

Moves keep their order and shift by as few levels as possible, up rather than down. Level 1 is
left alone (those are the moves a Pokemon starts with). Two more rules:
 - a move an evolved form learns at or after the level it evolves at never drops below it;
 - a Pokemon learns nothing at the level it evolves at if its evolved form learns a different
   move there, because the player would be asked twice in a row (Torchic's PECK, then
   Combusken's DOUBLE KICK, both at 16).
Re-run it after changing a learnset; a second run changes nothing.
"""
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
LEARN = REPO / "src/data/pokemon/level_up_learnsets.h"
MOVE = re.compile(r"LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)")
BLOCK = re.compile(r"(static const u16 (s\w+LevelUpLearnset)\[\] = \{)(.*?)(LEVEL_UP_END)", re.S)


def evolutions():
    """[(species, evolved species, level)] for every evolution that happens on a level-up."""
    text = (REPO / "src/data/pokemon/evolution.h").read_text()
    out = []
    for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\}\},?\n", text, re.S):
        for how, level, to in re.findall(r"\{\s*(EVO_LEVEL\w*),\s*(\d+),\s*(SPECIES_\w+)", m[2] + "}"):
            out.append((m[1], to, int(level)))
    return out


def spread(moves, floor, banned):
    """New levels for moves [(level, name)], strictly rising above level 1. floor: evolution level."""
    fixed = [m for m in moves if m[0] <= 1]
    rest = [m for m in moves if m[0] > 1]
    best = {1: (0, [])}  # last level used -> (cost, levels)
    for level, _ in rest:
        new = {}
        for at in range(max(2, level - 6), min(100, level + 8) + 1):
            if at in banned or (level >= floor > at):
                continue
            step = (at - level) * 10 if at >= level else (level - at) * 11
            for last, (cost, path) in best.items():
                if last < at and (at not in new or cost + step < new[at][0]):
                    new[at] = (cost + step, path + [at])
        best = new
        assert best, (moves, level)
    return [1 if m[0] == 1 else m[0] for m in fixed] + min(best.values())[1]


def main():
    text = LEARN.read_text()
    ptr = dict(re.findall(r"\[(SPECIES_\w+)\]\s*=\s*(s\w+LevelUpLearnset)",
                          (REPO / "src/data/pokemon/level_up_learnset_pointers.h").read_text()))
    sets = {m[2]: [(int(a), b) for a, b in MOVE.findall(m[3])] for m in BLOCK.finditer(text)}
    evos = [(ptr[a], ptr[b], lv) for a, b, lv in evolutions()]
    floor = {}
    for a, b, lv in evos:
        floor[b] = min(floor.get(b, 999), lv)
    new = {}
    # evolved forms first, so that a pre-evolution can keep clear of what they learn
    order, todo = [], list(sets)
    while todo:
        for s in list(todo):
            if all(b not in todo for a, b, _ in evos if a == s):
                order.append(s)
                todo.remove(s)
    changed = 0
    for s in order:
        banned = set()
        for a, b, lv in evos:
            if a == s:
                there = {n for l, n in new[b] if l == lv}
                mine = {n for l, n in sets[s] if l == lv}
                if there and not mine <= there:
                    banned.add(lv)
        levels = spread(sets[s], floor.get(s, 0), banned)
        new[s] = [(l, n) for l, (_, n) in zip(levels, sets[s])]
        if new[s] != sets[s]:
            changed += 1
            print(s[1:-15], ", ".join(f"{n[5:]} {o}->{l}" for (l, n), (o, _) in zip(new[s], sets[s]) if l != o))
    if "--check" in sys.argv:
        print(f"{changed} learnsets with two moves at one level")
        return 1 if changed else 0

    def write(m):
        it = iter(new[m[2]])
        return m[1] + MOVE.sub(lambda _: "LEVEL_UP_MOVE(%2d, %s)" % next(it), m[3]) + m[4]
    LEARN.write_text(BLOCK.sub(write, text))
    print(f"{changed} learnsets changed")


if __name__ == "__main__":
    sys.exit(main())
