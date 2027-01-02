"""Olivine's harbour: Vermilion's water, boardwalk and stone pier, pilings round them, and the S.S. Aqua.

In a drawing:  rules port
"""
V = "VermilionCity:"
WATER = V + "12B"
# her cells, by Crystal's metatile number: where in the picture of the ship each one lies
SHIP = {0x00F: (3, 0), 0x012: (4, 0), 0x013: (5, 0), 0x016: (6, 0),
        0x00D: (0, 1), 0x00E: (1, 1), 0x010: (2, 1), 0x011: (3, 1), 0x014: (4, 1), 0x015: (5, 1), 0x017: (6, 1),
        0x018: (7, 1), 0x019: (0, 2), 0x01A: (1, 2), 0x01D: (2, 2), 0x01E: (3, 2), 0x021: (4, 2), 0x022: (5, 2),
        0x025: (6, 2), 0x026: (7, 2), 0x01B: (0, 3), 0x01C: (1, 3), 0x01F: (2, 3), 0x020: (3, 3), 0x023: (4, 3),
        0x024: (5, 3), 0x027: (6, 3)}
BRICK = 0x004


def draw(c, words):
    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else None

    def cell(x, y):
        m = c.id(x, y)
        if m == 0x003:
            return WATER
        if m == 0x001:
            return WATER + "+q.post"
        if m in SHIP:
            i, j = SHIP[m]
            return f"{WATER}+q.ship_{i}{j}"
        if m == 0x004:                                   # the long boardwalk along the quay
            top, end = at(x, y - 1) != BRICK, "w" if at(x - 1, y) != BRICK else "e" if at(x + 1, y) != BRICK else ""
            if top:
                return V + ("1BD" if end == "w" else "1BE")
            if end == "w":
                return V + "308"
            if end == "e":
                return V + "30A"
            return V + ("1C6" if at(x, y + 1) in (0x006, 0x00C) else "309")
        if m in (0x006, 0x00C):                          # the gangway: a boardwalk one cell wide
            return f"q({V}1C5,{V}1C7,{V}1C5,{V}1C7)"
        if m == 0x008:
            return V + ("302" if at(x - 1, y) != 0x008 else "303")
        if m == 0x02E:
            return V + "303+q.down"
        raise SystemExit(f"rules_port: {c.name} ({x},{y}): Crystal {m:03X}")

    return [cell(x, y) for y in range(c.h) for x in range(c.w)], [WATER] * 4
