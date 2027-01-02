"""Goldenrod's Magnet Train station: the platforms and the train above, the waiting hall below.

In a drawing:  rules station
"""
FLOOR, LOBBY = "IslandHarbor:281", "TrainerTower:281"
TRAIN = {0x010: (0, 0), 0x011: (1, 0), 0x015: (3, 0), 0x018: (6, 0), 0x01A: (8, 0), 0x01B: (9, 0),
         0x012: (0, 1), 0x013: (1, 1), 0x017: (3, 1), 0x019: (6, 1), 0x01C: (8, 1), 0x01D: (9, 1)}


def draw(c, words):
    def cell(x, y):
        m = c.id(x, y)
        if m in (0x009, 0x00A):
            return f"g.{'pillar' if m == 0x009 else 'window'}_0{y}"
        if m == 0x004:
            return FLOOR
        if m == 0x00B:
            return "g.edge_far"
        if m == 0x003:
            return "g.edge_near"
        if m in (0x01E, 0x01F):
            return "g.rail_a" if m == 0x01E else "g.rail_b"
        if m in TRAIN or m in (0x014, 0x016, 0x020):   # the train, over its rails: ten cells from x = 4
            i, j = x - 4, y - 4
            return f"g.rail_{'ab'[j]}+g.train_{i}{j}"
        if m == 0x005:
            return "g.fence"
        if m in (0x006, 0x007):
            return "g.gate_0" + ("0" if m == 0x006 else "1")
        if m == 0x001:
            return "g.seat"
        if m == 0x002:
            return LOBBY
        if m == 0x008:
            return LOBBY + ("+matl/u" if c.id(x + 1, y) == 0x008 else "+matr/u")
        if m in (0x029, 0x02A):
            return "g.screen" if m == 0x029 else "g.screenend"
        if m in (0x00C, 0x00D):
            return "g.planttop" if m == 0x00C else "g.plantfoot"
        if m == 0x000:
            return "B:008"
        raise SystemExit(f"rules_station: {c.name} ({x},{y}): Crystal {m:03X}")

    return [cell(x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
