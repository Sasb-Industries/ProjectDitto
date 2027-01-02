"""Draws the insides of the traditional houses: every cell by what it is and what is round it
(make_tradroom_art.py, which draws the pictures).

In a drawing:  rules tradroom
"""
import json

import make_tradroom_art as art


def draw(c, args):
    where = json.loads((art.ART / "tradroom.json").read_text())
    tokens = []
    for y in range(c.h):
        for x in range(c.w):
            k = art.key(c, x, y)
            if k not in where:
                raise SystemExit(f"rules_tradroom: {c.name} ({x},{y}) needs '{k}': run make_tradroom_art.py")
            tokens.append(f"art:tradroom@{where[k][0]},{where[k][1]}")
    return tokens, ["art:tradroom@%d,%d" % tuple(where["void"])] * 4     # black beyond the walls
