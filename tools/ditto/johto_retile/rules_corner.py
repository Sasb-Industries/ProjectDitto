"""Goldenrod's Game Corner as Celadon's, and Olivine's cafe as Celadon's restaurant.

In a drawing:  rules corner game|cafe
"""
G = "GameCorner:"
R = "RestaurantHotel:"


def one(top, bottom, prefix):
    """A wall one cell high: the top of one metatile over the foot of another."""
    return f"q({prefix}{top},{prefix}{top},{prefix}{bottom},{prefix}{bottom})"


def blocks(c, x, y):
    return 0 <= x < c.w and 0 <= y < c.h and c.solid(x, y)


def game(c, x, y, m):
    floor = G + ("290" if blocks(c, x, y - 1) else "291")
    if m == 0x002:
        return one("281", "289", G)
    if m == 0x001:
        return floor
    if m in (0x014, 0x015):
        return f"v.vend_0{m - 0x014}"
    if m in (0x035, 0x036):
        return f"v.coins_0{m - 0x035}"
    if m in (0x004, 0x005):
        return G + ("285" if m == 0x004 else "286")
    if m in (0x006, 0x007):
        return G + ("28D" if m == 0x006 else "28E")
    if m in (0x03B, 0x03C, 0x03D, 0x03E):
        i, j = (0 if m in (0x03B, 0x03C) else 1), (0 if m in (0x03B, 0x03D) else 1)
        return f"v.table_{i}{j}"
    # the counters
    if m in (0x023, 0x01B):
        return G + "28F"
    if m == 0x022:
        return G + "28F"
    if m == 0x01C:
        return G + "297"
    if m == 0x00E:
        return G + "29B"
    if m == 0x01D:
        return G + "29B/h"
    if m == 0x00D:
        return G + "2A1"
    if m == 0x033:
        return G + "2A1+v.till"
    if m == 0x032:
        return floor
    # the slot machines and their stools
    if m == 0x00B:
        return G + "2A8"
    if m == 0x00C:
        return G + "2A9"
    if m in (0x009, 0x00F):
        return G + "2B8"
    if m in (0x00A, 0x010):
        return G + "2B9"
    if m == 0x011:
        return G + "2C0/h" if False else G + "2C1"
    if m == 0x012:
        return G + "2C0"
    if m == 0x008:
        left = x + 1 < c.w and (c.id(x + 1, y) in (0x009, 0x00F, 0x011, 0x00B) or c.id(x + 1, y) in (0x03B, 0x03C))
        if y <= 2:
            return G + ("2AA" if left else "2AB")
        return G + (("2AA" if y == 6 else "2BA" if y >= 10 else "2B2") if left else
                    ("2AB" if y == 6 else "2BB" if y >= 10 else "2B3"))
    if m in (0x019, 0x01A):
        return G + ("2D5" if m == 0x019 else "2D6")
    if m == 0x013:
        return floor + ("+matl/u" if c.id(x + 1, y) == 0x013 else "+matr/u")
    return None


def cafe(c, x, y, m):
    up, left = blocks(c, x, y - 1), blocks(c, x - 1, y)
    floor = R + ("2C4" if up and left else "2C5" if up else "2B1" if left else "2D4")
    if x == 7 and y < 5:                             # behind the counter
        floor = R + ("2D1" if x == 7 and c.solid(x - 1, y) else "2CF")
    if m == 0x002:
        return R + {1: "2D0", 3: "2C8", 4: "2D0"}[x] if x in (1, 3, 4) else one("2B5", "2BD", R)
    if m == 0x001:
        return floor
    if m == 0x01B:
        return R + "2D8"
    if m == 0x01C:
        return R + "2E0"
    if m == 0x01D:
        return R + "2E1"
    if m == 0x00D:
        return R + "2E3"
    if m in (0x01E, 0x01F, 0x020, 0x021):
        return R + {0x01E: "2BB", 0x01F: "2BA", 0x020: "2C1", 0x021: "2C2"}[m]
    if m == 0x008:
        if c.id(x - 1, y) in (0x01F, 0x021):
            return R + "2CE"
        return R + "2C9"
    if m in (0x019, 0x01A):
        return floor + ("+v.leaves" if m == 0x019 else "+v.pot")
    if m == 0x013:
        return floor + ("+matl/u" if c.id(x + 1, y) == 0x013 else "+matr/u")
    return None


def draw(c, words):
    rule = {"game": game, "cafe": cafe}[words[0]]
    out = []
    for y in range(c.h):
        for x in range(c.w):
            tok = rule(c, x, y, c.id(x, y))
            if tok is None:
                raise SystemExit(f"rules_corner: {c.name} ({x},{y}): Crystal {c.id(x, y):03X}")
            out.append(tok)
    return out, ["B:008"] * 4
