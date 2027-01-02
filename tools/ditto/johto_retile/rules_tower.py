"""Draws the towers and wooden halls: every cell by what it is and what is round it (make_tower_art.py, which
draws the pictures and says what each theme looks like).

In a drawing:  rules tower
"""
import functools
import json

import make_tower_art as art


@functools.lru_cache(maxsize=None)
def places(theme):
    return json.loads((art.ART / f"tower_{theme}.json").read_text())


def draw(c, args):
    theme = art.MAPS[c.name]
    where = places(theme)
    tokens = []
    for y in range(c.h):
        for x in range(c.w):
            k = art.key(c, x, y)
            if k not in where:
                raise SystemExit(f"rules_tower: {c.name} ({x},{y}) needs '{k}': run make_tower_art.py")
            tokens.append(f"art:tower_{theme}@{where[k][0]},{where[k][1]}")
    edge = tokens[0] if c.name == "TinTowerRoof" else "art:tower_%s@%d,%d" % (theme, *where["void"])
    return tokens, [edge] * 4     # black beyond the walls (the roof: sky)
