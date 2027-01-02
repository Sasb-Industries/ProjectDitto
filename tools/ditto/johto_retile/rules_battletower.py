"""Johto's Battle Tower in the pieces of Emerald's.

In a drawing:  rules battletower 1f|room|lift|hall
"""
F = "Em/BattleFrontier:"


def two(top, bottom):
    """A wall one cell high: the top of one metatile over the foot of another."""
    return f"q({F}{top},{F}{top},{F}{bottom},{F}{bottom})"


WALL = two("209", "211")
DOOR = F + "20E"
SCREEN = F + "21C"
MAT = {0: F + "216", 1: F + "217"}


def shade(c, x, y, plain, north, west, both):
    def blocks(i, j):
        return 0 <= i < c.w and 0 <= j < c.h and c.solid(i, j)
    up, left = blocks(x, y - 1), blocks(x - 1, y)
    return both if up and left else north if up else west if left else plain


def lobby(c, x, y, m):
    floor = shade(c, x, y, F + "200", F + "203", F + "20D", F + "204")
    if m in (0x024, 0x005):
        return WALL
    if m in (0x02A, 0x02B):
        return SCREEN
    if m == 0x03F:
        return two("209", "208")
    if m == 0x006:
        return DOOR
    if m == 0x01C:
        return F + "210"
    if m in (0x025, 0x001, 0x004, 0x040, 0x01D):
        return floor
    # the decorations on the floor: a ball two cells by two
    if m in (0x026, 0x027, 0x028, 0x029):
        return f"{F}200+x.mark_{(m - 0x026) % 2}{(m - 0x026) // 2}"
    # the counters: two L's, each with its machine
    if m == 0x008:
        return F + "218"
    if m == 0x007:
        return F + "29D"
    if m == 0x021:
        return F + "218"
    if m == 0x03E:
        return F + "221/h"
    if m == 0x03D:
        return F + "221"
    if m in (0x003, 0x002):
        return F + "212"
    if m == 0x009:
        left, right = c.id(x - 1, y) != 0x009, c.id(x + 1, y) != 0x009
        return f"{floor}+x.bench{'_we' if left and right else '_w' if left else '_e' if right else ''}"
    if m == 0x00A:
        return MAT[0 if c.id(x + 1, y) == 0x00A else 1]
    # the side walls by the door
    if m in (0x022, 0x020):
        return F + "330"
    if m in (0x01F, 0x01E):
        return F + "334"
    return None


def room(c, x, y, m):
    floor = shade(c, x, y, F + "23A", F + "23C", F + "23B", F + "23C")
    if m == 0x02C:
        return two("22F", "23F")
    if m == 0x00C:
        return two("22F", "237")
    if m == 0x006:
        return DOOR
    if m in (0x02D, 0x02E):
        return F + ("247" if x == 0 else "215")
    if m in (0x00D, 0x00B):
        return floor
    if 2 <= x <= 5 and 2 <= y <= 5:              # the ball in the middle of the ring
        return f"{F}23A+x.ball_{x - 2}{y - 2}"
    if m in (0x02F, 0x030, 0x031, 0x032):
        i = m - 0x02F
        return f"{F}23A+x.mark_t_{i % 2}{i // 2}"
    if m == 0x00A:
        return MAT[x - 3]
    return None


def lift(c, x, y, m):
    if y == 0:
        return F + {0: "338", 3: "33C"}.get(x, "339")
    if m == 0x041:
        return F + ("24F" if x == 1 else "257")
    if m == 0x03C:
        return F + "265+x.panel"
    return F + ("264" if x == 0 else "265")


def hall(c, x, y, m):
    if y == 0:
        if m == 0x005:
            return SCREEN
        if m == 0x006:
            return DOOR
        if m == 0x035:
            return SCREEN
        if m == 0x036:
            return two("206", "206")
    if m in (0x004, 0x025):
        return F + "203"
    if m == 0x037:
        return F + "20E"
    if m == 0x001:
        return F + "200"
    if m in (0x033, 0x034):
        return F + "200+x.rail"
    return None


def draw(c, words):
    rule = {"1f": lobby, "room": room, "lift": lift, "hall": hall}[words[0]]
    out = []
    for y in range(c.h):
        for x in range(c.w):
            tok = rule(c, x, y, c.id(x, y))
            if tok is None:
                raise SystemExit(f"rules_battletower: {c.name} ({x},{y}): Crystal {c.id(x, y):03X}")
            out.append(tok)
    return out, ["B:008"] * 4
