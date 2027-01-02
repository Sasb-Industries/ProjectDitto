"""The Radio Tower's floors as the offices of Silph Co., on Crystal's cells.

In a drawing:  rules radio
"""
S = "SilphCo:"

COUNTER = {0x005, 0x006, 0x020, 0x00C, 0x00D, 0x032, 0x033, 0x013, 0x014, 0x009, 0x00A, 0x027, 0x028, 0x02C}
ON_COUNTER = {0x032: "r.screen", 0x033: "r.paper", 0x014: "r.screen", 0x00A: "r.paper", 0x027: "r.screen",
              0x02C: "r.paper"}
PARTITION = {0x02B, 0x045}
PLAIN = {
    0x002: "r.wall", 0x003: "r.sign", 0x004: "r.up", 0x012: "r.down", 0x00E: "r.shelftop", 0x00F: "r.shelffoot",
    0x010: "r.planttop", 0x015: "r.wall", 0x016: "r.wall", 0x02E: "r.slot", 0x02F: "r.gatetop", 0x030: "r.slotfoot",
    0x018: "r.pctop", 0x019: "r.pcfoot",
    0x01B: "r.wintop", 0x021: "r.winfoot", 0x022: "r.console", 0x023: "r.winfoot+r.mic", 0x039: "r.winfoot",
    0x03C: "r.winfoot", 0x03D: "r.speaker",
}
WOOD = {0x024: "r.stool_wood", 0x036: "r.stool_wood", 0x029: None, 0x038: None, 0x03B: None}


def blocks(c, x, y):
    return 0 <= x < c.w and 0 <= y < c.h and c.solid(x, y)


def teal(c, x, y):
    left, up = blocks(c, x - 1, y), blocks(c, x, y - 1)
    if left and up:
        return S + "337"
    if left:
        return S + "336"
    if up:
        return S + "33B"
    return S + ("33C" if blocks(c, x - 1, y - 1) else "334")


def wood(c, x, y):
    return "B:009" if blocks(c, x, y - 1) or c.id(x, y) in (0x038, 0x03B) else "B:001"


def boards(c, x, y):
    """Whether the cell is in a studio, which has a wooden floor."""
    return 0 <= x < c.w and 0 <= y < c.h and c.id(x, y) in (0x029, 0x024, 0x036, 0x038, 0x03B)


def cell(c, x, y):
    m = c.id(x, y)

    def at(i, j):
        return c.id(i, j) if 0 <= i < c.w and 0 <= j < c.h else None
    if m in PLAIN:
        return PLAIN[m]
    if m == 0x001:
        return teal(c, x, y)
    if m == 0x008:                           # the mat at the door
        return teal(c, x, y) + ("+matl/u" if at(x + 1, y) == 0x008 else "+matr/u")
    if m == 0x017:
        return teal(c, x, y) + "+r.stool"
    if m == 0x00B or m == 0x01A:
        return "r.stool"
    if m == 0x040:
        return teal(c, x, y) + "+r.stool"
    if m in WOOD:
        return WOOD[m] or wood(c, x, y)
    if m == 0x031:
        return "r.gateend" if at(x, y + 1) != 0x031 else "r.gate"
    if m == 0x000:
        def wall_here(i, j):
            return at(i, j) is not None and at(i, j) != 0x000
        edges = "".join(d for d, i, j in (("w", x - 1, y), ("e", x + 1, y), ("s", x, y + 1), ("n", x, y - 1))
                        if wall_here(i, j))
        for name in ("we", "wn", "ws", "en", "es"):
            if all(d in edges for d in name):
                return "r.void_" + name
        return "r.void_" + edges[0] if edges else "r.void"
    if m in (0x011, 0x035, 0x02A):
        return "r.plantfoot"
    if m == 0x034:
        return "r.planttop" if y == 0 else "SilphCo:34D"
    if m in PARTITION:
        on = "_wood" if boards(c, x - 1, y) or boards(c, x + 1, y) and x > 11 else ""
        return "r.postend" if at(x, y + 1) not in PARTITION and on else "r.post" + on
    if m in (0x025, 0x037, 0x03A):
        left = m != 0x03A
        upper = m == 0x025 or m == 0x03A and at(x, y + 1) in (0x03A, 0x037)
        tok = "r.table_" + ("t" if upper else "b") + ("l" if left else "r")
        return tok + ("+r.mic" if upper and left else "+r.paper" if not upper and left else "")
    if m in (0x041, 0x042):
        return "SilphCo:37B" if m == 0x041 else "SilphCo:37C"
    if m in (0x043, 0x044):
        return "SilphCo:2BD" if m == 0x043 else "SilphCo:2BE"
    if m in COUNTER:
        def has(i, j):
            return at(i, j) in COUNTER
        sides = "".join(d for d, i, j in (("n", x, y - 1), ("e", x + 1, y), ("s", x, y + 1), ("w", x - 1, y))
                        if has(i, j))
        # two desks side by side are not one with the next
        if m in (0x013, 0x009):
            sides = "e"
        if m in (0x014, 0x00A):
            sides = "w"
        tok = f"r.c_{sides or 'o'}"
        return tok + "+" + ON_COUNTER[m] if m in ON_COUNTER else tok
    raise SystemExit(f"rules_radio: {c.name} ({x},{y}): Crystal {m:03X}")


def draw(c, words):
    return [cell(c, x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
