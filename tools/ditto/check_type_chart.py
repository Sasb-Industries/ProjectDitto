#!/usr/bin/env python3
"""Checks gTypeEffectiveness (src/battle_main.c) against the Generation 6+ chart, all 18x18 pairs.

Source: https://pokemondb.net/type (Gen 6+ chart, read 2026-12-22). Gen 3's table ignores Foresight's
two extra rows' separator, so they are read as ordinary entries."""
import re, sys
from pathlib import Path

# attacking type: (super effective, not very effective, no effect)
CHART = """
NORMAL: - | ROCK STEEL | GHOST
FIRE: GRASS ICE BUG STEEL | FIRE WATER ROCK DRAGON | -
WATER: FIRE GROUND ROCK | WATER GRASS DRAGON | -
ELECTRIC: WATER FLYING | ELECTRIC GRASS DRAGON | GROUND
GRASS: WATER GROUND ROCK | FIRE GRASS POISON FLYING BUG DRAGON STEEL | -
ICE: GRASS GROUND FLYING DRAGON | FIRE WATER ICE STEEL | -
FIGHTING: NORMAL ICE ROCK DARK STEEL | POISON FLYING PSYCHIC BUG FAIRY | GHOST
POISON: GRASS FAIRY | POISON GROUND ROCK GHOST | STEEL
GROUND: FIRE ELECTRIC POISON ROCK STEEL | GRASS BUG | FLYING
FLYING: GRASS FIGHTING BUG | ELECTRIC ROCK STEEL | -
PSYCHIC: FIGHTING POISON | PSYCHIC STEEL | DARK
BUG: GRASS PSYCHIC DARK | FIRE FIGHTING POISON FLYING GHOST STEEL FAIRY | -
ROCK: FIRE ICE FLYING BUG | FIGHTING GROUND STEEL | -
GHOST: PSYCHIC GHOST | DARK | NORMAL
DRAGON: DRAGON | STEEL | FAIRY
DARK: PSYCHIC GHOST | FIGHTING DARK FAIRY | -
STEEL: ICE ROCK FAIRY | FIRE WATER ELECTRIC STEEL | -
FAIRY: FIGHTING DRAGON DARK | FIRE POISON STEEL | -
"""

want = {}
for line in CHART.strip().splitlines():
    atk, rest = line.split(':')
    for mul, names in zip((20, 5, 0), rest.split('|')):
        for d in names.split():
            if d != '-':
                want[atk, d] = mul
types = [line.split(':')[0] for line in CHART.strip().splitlines()]
src = (Path(__file__).resolve().parents[2] / 'src/battle_main.c').read_text()
table = src[src.index('gTypeEffectiveness['):]
table = table[:table.index('};')]
mults = {'NO_EFFECT': 0, 'NOT_EFFECTIVE': 5, 'NORMAL': 10, 'SUPER_EFFECTIVE': 20}
have = {}
bad = 0
for a, d, m in re.findall(r'TYPE_(\w+), TYPE_(\w+), TYPE_MUL_(\w+)', table):
    if a in ('FORESIGHT', 'ENDTABLE'):
        continue
    if (a, d) in have:
        print('duplicate', a, d)
        bad += 1
    have[a, d] = mults[m]
size = int(re.search(r'gTypeEffectiveness\[(\d+)\]', src).group(1))
rows = len(re.findall(r'TYPE_\w+, TYPE_\w+, TYPE_MUL_\w+', table))
if size != rows * 3:
    print('array size', size, 'but', rows, 'rows')
    bad += 1
for a in types:
    for d in types:
        if have.get((a, d), 10) != want.get((a, d), 10):
            print(f'{a} -> {d}: have {have.get((a, d), 10)}, want {want.get((a, d), 10)}')
            bad += 1
print(f'{len(types)}x{len(types)} pairs checked, {bad} wrong')
sys.exit(1 if bad else 0)
