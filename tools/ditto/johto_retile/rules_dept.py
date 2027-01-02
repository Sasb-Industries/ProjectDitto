"""Goldenrod Department Store in the pieces of FireRed's (Celadon's), on Crystal's cells.

In a drawing:  rules dept floor=1        (1..6, roof, lift)

Crystal's tileset numbers its furniture the same on every floor; what a piece is drawn with depends on its
neighbours (the end of a shelf, the corner of a counter, the shadow a thing casts on the floor).
"""
D = "DepartmentStore:"

# Crystal metatile -> kind
WALLS = {0x002: "d.wall", 0x00C: "d.poster", 0x006: "d.lift", 0x007: "d.button", 0x004: "d.sign",
         0x005: "d.up", 0x001: "d.down"}
COUNTER = {0x00D, 0x00E, 0x011, 0x012, 0x013, 0x018, 0x019, 0x029, 0x02A, 0x02B}
SHELF = {0x01A, 0x01B}                  # one cell wide, seen from its end
WALLSHELF_TOP = {0x01C, 0x01D}          # against a wall, two high
WALLSHELF_FOOT = {0x01E, 0x01F}
CASE_TOP, CASE_FOOT = {0x00A, 0x020, 0x03B}, {0x00B, 0x021}
GLASS_TOP, GLASS_FOOT = {0x022}, {0x023}
ONE = {0x00F: D + "2BE", 0x010: D + "2C6", 0x030: D + "325", 0x031: D + "32D",
       0x02C: "d.runner00", 0x02E: "d.runner10", 0x02D: "d.runner01", 0x02F: "d.runner11", 0x028: D + "2C0"}


def run(c, x, y, ids, dx, dy):
    """Where (x, y) is in the run of these pieces along (dx, dy): (place, length)."""
    def at(n):
        i, j = x + n * dx, y + n * dy
        return 0 <= i < c.w and 0 <= j < c.h and c.id(i, j) in ids
    before = after = 0
    while at(-before - 1):
        before += 1
    while at(after + 1):
        after += 1
    return before, before + after + 1


def blocks(c, x, y):
    """Whether the cell throws a shadow on the floor beside it."""
    return 0 <= x < c.w and 0 < y < c.h and c.solid(x, y)


def floor(c, x, y):
    left, up = blocks(c, x - 1, y), blocks(c, x, y - 1)
    if y == 1:
        return D + "2B6"
    if left and up:
        return D + "2C1"
    if left:
        return D + ("2C4" if not blocks(c, x - 1, y - 1) else "2C3")
    if up:
        return D + ("2C5" if blocks(c, x - 1, y - 1) else "2C4")
    return D + "2C0"


def counter(c, x, y):
    def has(i, j):
        return 0 <= i < c.w and 0 <= j < c.h and c.id(i, j) in COUNTER
    seen, todo = {(x, y)}, [(x, y)]
    while todo:
        i, j = todo.pop()
        for p in ((i + 1, j), (i - 1, j), (i, j + 1), (i, j - 1)):
            if p not in seen and has(*p):
                seen.add(p)
                todo.append(p)
    up, down, left, right = has(x, y - 1), has(x, y + 1), has(x - 1, y), has(x + 1, y)
    mid = (min(p[0] for p in seen) + max(p[0] for p in seen)) / 2
    if (up or down) and not (left or right):
        if c.id(x, y) == 0x00E:
            return D + "2F3"                 # the directory on the counter
        return D + ("2DB" if x < mid else "2DD")
    if down and right:
        return D + "2D3"
    if down and left:
        return D + "2D5"
    if up and right:
        return D + "2EB"
    if up and left:
        return D + "2EE"
    if y > min(p[1] for p in seen) and x == int(mid):
        return D + "2D6"                     # the till
    return D + "2D4"


def cell(c, x, y, level):
    m = c.id(x, y)
    if level == "lift":
        if y == 0:
            return "d.carbutton" if m == 0x034 else "d.car"
        tok = "SilphCo:" + ("2ED" if x == 0 else "2EE") if y == 1 else "SilphCo:" + ("2F5" if x == 0 else "2EF" if x == 3 else "2F6")
        if m == 0x009:
            tok += "+matl/u" if c.id(x + 1, y) == 0x009 else "+matr/u"
        return tok
    if level == "roof":
        return roof(c, x, y)
    if m == 0x002 and y > 1:                 # the front of 5F's counter
        place, length = run(c, x, y, {0x002}, 1, 0)
        return D + ("300" if place == 0 else "302" if place == length - 1 else "301")
    if m in WALLS:
        return WALLS[m]
    if m == 0x008:
        return f"d.f{level}" if c.id(x - 1, y) != 0x008 else D + "2B6"
    if m == 0x003:
        return floor(c, x, y)
    if m == 0x009:                           # the mat at the door
        return D + ("2C0+matl/u" if c.id(x + 1, y) == 0x009 else "2C0+matr/u")
    if m in COUNTER:
        return counter(c, x, y)
    if m in SHELF:
        place, length = run(c, x, y, SHELF, 0, 1)
        a, b = ("320", "321") if place == 0 else ("330", "331") if place == length - 1 else ("328", "329")
        return f"q({D}{a},{D}{b},{D}{a},{D}{b})"
    if m in WALLSHELF_TOP | WALLSHELF_FOOT:
        top = m in WALLSHELF_TOP
        place, length = run(c, x, y, WALLSHELF_TOP if top else WALLSHELF_FOOT, 1, 0)
        which = 0 if place % 3 == 0 and length % 3 == 0 or place == 0 else \
            2 if (length % 3 == 0 and place % 3 == 2) or place == length - 1 else 1
        return D + (("305", "306", "307") if top else ("30D", "30E", "30F"))[which]
    if m in CASE_TOP:
        return D + "31F"
    if m in CASE_FOOT:
        return D + "327"
    if m in GLASS_TOP | GLASS_FOOT:
        top = m in GLASS_TOP
        place, length = run(c, x, y, GLASS_TOP if top else GLASS_FOOT, 1, 0)
        which = 0 if place == 0 else 2 if place == length - 1 else 1
        return D + (("2F8", "2F9", "2FA") if top else ("300", "301", "302"))[which]
    if m in ONE:
        return ONE[m]
    raise SystemExit(f"rules_dept: {c.name} ({x},{y}): Crystal {m:03X}")


def roof(c, x, y):
    m = c.id(x, y)
    rail = {0x037: "338", 0x038: "339", 0x024: "339", 0x03A: "339", 0x041: "35D", 0x014: "348", 0x040: "359",
            0x03C: "350", 0x03D: "33A", 0x03F: "352"}
    if m in rail:
        return D + rail[m]
    if m == 0x025:
        return D + "32D"                     # the vending machine
    if m == 0x03E:
        return "d.binoc"
    if m == 0x039:
        return D + "363"
    if 6 <= x <= 9 and 2 <= y <= 3:
        return f"d.skylight_{x - 6}{y - 2}"
    if m in (0x045, 0x046):
        return f"d.planter_{int(m == 0x046)}0"
    if m == 0x00A:
        return D + "31F"
    if m == 0x03B:
        return D + "327"
    shade = "2B9" if x == 1 else "2BB" if y == 1 or (y == 4 and 6 <= x <= 9) else "2B8"
    if m == 0x044:
        return D + shade + "+stairdown"
    return D + shade


def draw(c, words):
    level = dict(w.split("=") for w in words)["floor"]
    border = [D + "357"] * 4 if level == "roof" else ["B:008"] * 4
    return [cell(c, x, y, level) for y in range(c.h) for x in range(c.w)], border
