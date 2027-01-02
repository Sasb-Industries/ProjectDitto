"""The Fast Ship in the S.S. Anne's pieces: white superstructure, plank decks, green and orange cabins.

In a drawing:  rules ship deck|below|cabin
"""
S = "SSAnne:"

CAPS = {"deck": {0x001, 0x002, 0x003, 0x004, 0x005, 0x007, 0x00F, 0x013, 0x016, 0x017},
        "below": {0x001, 0x004, 0x007, 0x018, 0x019, 0x01F, 0x020, 0x021, 0x022},
        "cabin": set()}
FACES = {"deck": {0x008: S + "294", 0x010: S + "293", 0x014: S + "295", 0x009: S + "282", 0x00E: S + "281"},
         "below": {0x008: S + "291", 0x010: S + "291", 0x014: S + "291", 0x009: S + "33A"},
         "cabin": {0x008: S + "291", 0x009: S + "33A", 0x00E: S + "281"}}
# floor of a room: plain, under a wall, beside a wall, both
ROOM = {"cabin": ("SSAnne:31C", "SSAnne:31E", "SSAnne:31F", "SSAnne:31D"),
        "below": ("SSAnne:324", "h.shade_n", "SSAnne:327", "h.shade_nw")}
BED = {"cabin": ("SSAnne:329", "SSAnne:331"), "below": ("SSAnne:309", "SSAnne:311")}
TABLE_L = {0x00B, 0x027, 0x029, 0x02D, 0x034, 0x036, 0x03B, 0x03D}
TABLE_R = {0x00C, 0x028, 0x02A, 0x02E, 0x037, 0x038, 0x03C}


def draw(c, words):
    kind = words[0]
    caps, faces = CAPS[kind], FACES[kind]

    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else None

    # nothing: black outside the ship, white where the superstructure closes it in
    outside, stack = set(), [(x, y) for y in range(c.h) for x in range(c.w)
                             if (x in (0, c.w - 1) or y in (0, c.h - 1)) and at(x, y) == 0x000]
    while stack:
        p = stack.pop()
        if p in outside or at(*p) != 0x000:
            continue
        outside.add(p)
        stack += [(p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1)]

    def black(x, y):
        return kind == "cabin" and at(x, y) == 0x000 or (x, y) in outside

    def roof(x, y):
        return at(x, y) is None or at(x, y) in caps or at(x, y) == 0x000 and not black(x, y)

    def blocks(x, y):
        return 0 <= x < c.w and 0 <= y < c.h and c.solid(x, y) and (at(x, y) in caps or at(x, y) in faces
                                                                   or at(x, y) == 0x000)

    def run(x, y, dx, dy):
        n = 1
        for sign in (1, -1):
            i, j = x + dx * sign, y + dy * sign
            while 0 <= i < c.w and 0 <= j < c.h and not c.solid(i, j):
                n, i, j = n + 1, i + dx * sign, j + dy * sign
        return n

    def planks(x, y):
        along = run(x, y, 1, 0) <= 4 < run(x, y, 0, 1)
        up, left = blocks(x, y - 1), blocks(x - 1, y)
        if along:
            return S + ("2A2" if left else "29B" if up else "299")
        return S + ("2A5" if left else "29D" if up else "298")

    def room(x, y):
        plain, north, west, both = ROOM[kind]
        up, left = blocks(x, y - 1), blocks(x - 1, y)
        return both if up and left else north if up else west if left else plain

    def floor(x, y):
        return planks(x, y) if kind == "deck" else room(x, y)

    def table(x, y, m):
        left = m in TABLE_L
        sides = ""
        if at(x, y - 1) in (TABLE_L if left else TABLE_R):
            sides += "n"
        if left and at(x + 1, y) in TABLE_R | {0x035}:
            sides += "e"
        if at(x, y + 1) in (TABLE_L if left else TABLE_R):
            sides += "s"
        if not left and at(x - 1, y) in TABLE_L | {0x035}:
            sides += "w"
        return f"h.tb_{sides or 'o'}"

    def cell(x, y):
        m = c.id(x, y)
        if black(x, y):
            return "B:008"
        if m == 0x000:
            return S + "290"
        if m in caps:
            sides = [d for d, i, j in (("n", x, y - 1), ("e", x + 1, y), ("s", x, y + 1), ("w", x - 1, y))
                     if roof(i, j)]
            corners = [n for n, i, j in (("ne", x + 1, y - 1), ("es", x + 1, y + 1), ("sw", x - 1, y + 1),
                                         ("wn", x - 1, y - 1))
                       if n[0] in sides and n[1] in sides and not roof(i, j)]
            return "h.t_" + ("".join(sides) or "o") + "".join("_" + n for n in corners)
        if m in faces:
            return faces[m]
        if kind == "deck":
            if m in (0x006, 0x023):
                return planks(x, y)
            if m == 0x015:
                return planks(x, y) + "+mat1/u"
            if m == 0x01D:
                return planks(x, y) + "+h.down"
        else:
            if kind == "below":
                if m in (0x01A, 0x02B, 0x02C):
                    up = blocks(x, y - 1)
                    return S + ("29D" if up else "298")
                if m == 0x03E:
                    return S + "298+h.up"
            if m == 0x00A:
                return room(x, y)
            if m == 0x00D:
                beside = at(x + 1, y) in TABLE_L
                back_left = "SSAnne:33C" if kind == "below" else "SSAnne:334/h"
                back_right = "SSAnne:33C/h" if kind == "below" else "SSAnne:334"
                return back_left if beside else back_right
            if m in (0x01B, 0x01C):
                return BED[kind][m - 0x01B]
            if m == 0x01E:
                return room(x, y) + ("+matl/u" if at(x + 1, y) == 0x01E else "+matr/u")
            if m == 0x030:
                return room(x, y) + "+h.bin"
            if m == 0x02F:
                return "h.shelftop"
            if m == 0x031:
                return "h.shelffoot"
            if m == 0x039:
                return S + "291+h.pctop"
            if m == 0x03A:
                return room(x, y) + "+h.pcfoot"
            if m == 0x032:
                return S + "291+h.chairtop"
            if m == 0x033:
                return room(x, y) + "+h.chairfoot"
            if m == 0x035:
                return room(x, y) + "+h.tb_esw"
            if m == 0x037:
                return room(x, y) + "+h.tb_new"
            if m == 0x038:
                if at(x - 1, y) in (0x03D,):
                    return room(x, y) + "+h.tb_nw+h.plate"
                return room(x, y) + "+h.tb_nw"
            if m == 0x00C and at(x - 1, y) == 0x035:
                return room(x, y) + "+h.tb_sw"
            if m in TABLE_L | TABLE_R:
                base = S + "291" if m in (0x03B, 0x03C) else room(x, y)
                thing = {0x028: "+h.plate", 0x02A: "+h.vase", 0x036: "+h.book"}.get(m, "")
                return base + "+" + table(x, y, m) + thing
        raise SystemExit(f"rules_ship: {c.name} ({x},{y}): Crystal {m:03X}")

    border = "B:008"
    return [cell(x, y) for y in range(c.h) for x in range(c.w)], [border] * 4
