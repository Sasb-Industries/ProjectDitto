"""Draws the walls and floors of what is under the ground: the Rocket hideout, Goldenrod's tunnel and the
Ruins of Alph. Furniture is put on top in the drawings.

In a drawing:  rules under style=hide
  style  hide   FireRed's Rocket Hideout (SilphCo): walls one cell thick, and the 3/4 walls of the switch room
         ruin   FireRed's Tanoby Ruins: cream stone over brick, sand floors
         tun    FireRed's Underground Path

The wall pictures are art/under_*.png (make_under_art.py): the column says on which sides more wall goes on.
"""

N, E, S, W = (0, -1), (1, 0), (0, 1), (-1, 0)
SHEETS = {"hide": "under_hide", "ruin": "under_ruin", "tun": "under_tun"}
LOW, TOP, FRONT, WEST, EAST, SOUTH = range(6)


def ids(text):
    return {int(t, 16) for t in text.split()}


# Crystal tileset -> what its metatiles are
KINDS = {
    "gTileset_JohtoUnderground": dict(low=ids("004 005 008 00A 00B 00C 00F"), floor=ids("001"), void=ids("000")),
    "gTileset_JohtoFacility": dict(low=ids("024 025 029 02B 02D 02F 030 034 035 038 039"), floor=ids("002"),
                                   door=ids("02E"), void=ids("000")),
    "gTileset_JohtoEliteFourRoom": dict(top=ids("00E 00F"), front=ids("010 034"), door=ids("038 039"),
                                        floor=ids("007"), void=ids("000")),
    "gTileset_JohtoRuinsOfAlph": dict(low=ids("00B 00C 00D 00E 00F 010 011 012 014 015 016 017 018 019 01A 01F 020"
                                              " 021 022 026 028"), floor=ids("009"), void=ids("000")),
    "gTileset_JohtoGate": dict(low=ids("007 00E 032 039"), front=ids("002 005 030"), side=ids("008 00F"),
                               floor=ids("001 003 009 00D"), void=ids("000")),
}
# cells whose picture a script changes: they are there in one state and floor in another
OPENABLE = {
    "TeamRocketBaseB2F": {(14, 12), (15, 12)},
    "TeamRocketBaseB3F": {(10, 9), (11, 9)},
    "GoldenrodUndergroundSwitchRoomEntrances":
        {(x + i, y) for x, y in ((2, 6), (10, 6), (16, 6), (2, 10), (10, 10), (16, 10)) for i in (0, 1)}
        | {(x + i, y + j) for x, y in ((2, 7), (10, 7), (16, 7), (2, 11), (10, 11), (16, 11)) for i in (0, 1) for j in (0,)}
        | {(x + i, j) for x, ys in ((6, (7, 8, 9, 11, 12, 13)), (12, (7, 8, 9, 11, 12, 13)), (18, (11, 12, 13)))
           for i in (0, 1) for j in ys},
}


class Place:
    def __init__(self, c, style):
        self.c, self.style, self.sheet = c, style, SHEETS[style]
        wall = KINDS[c.primary] if c.primary in KINDS else None
        if wall is None:  # the word rooms: a tileset each, all laid out alike
            solid = {c.id(x, y) for y in range(c.h) for x in range(c.w) if c.solid(x, y)}
            wall = dict(low=solid - {0}, floor={3}, void={0})  # the letters and the pit are the drawing's
        self.of = {i: k for k, t in wall.items() for i in t}
        self.open = OPENABLE.get(c.name, set())
        self.fixed = c.name == "GoldenrodUndergroundSwitchRoomEntrances"

    def inside(self, x, y):
        return 0 <= x < self.c.w and 0 <= y < self.c.h

    def kind(self, x, y):
        if not self.inside(x, y):
            return "out"
        return self.of.get(self.c.id(x, y), "thing")

    def nothing(self, x, y):
        return self.kind(x, y) in ("out", "void")

    def wall(self, x, y):
        """Wall that the wall beside it runs on into."""
        if self.style == "ruin" and y == 0 and self.kind(x, y) == "thing":
            return True  # a replica or the doorway, standing in the back wall
        return (x, y) not in self.open and self.kind(x, y) in ("low", "top", "front", "side", "out")

    def mask(self, x, y):
        return sum(bit for bit, (dx, dy) in zip((1, 2, 4, 8), (N, E, S, W)) if self.wall(x + dx, y + dy))

    def art(self, row, mask):
        return f"art:{self.sheet}@{mask},{row}"

    # -------------------------------------------------------------- the hideout and the ruins
    def floor(self, x, y):
        ruin = self.style == "ruin"

        def shades(i, j):
            return self.inside(i, j) and (i, j) not in self.open and self.kind(i, j) in ("low", "front", "door", "side")

        up, left = shades(x, y - 1), shades(x - 1, y)
        if ruin:
            return "TanobyRuins:" + ("2BB" if up and left else "2BC" if up else "2BD" if left else "288")
        return "SilphCo:" + ("282" if up or left else "281")

    def low(self, x, y):
        """A wall one cell thick."""
        mask = self.mask(x, y)
        south = self.nothing(x, y + 1)
        west, east = self.nothing(x - 1, y), self.nothing(x + 1, y)
        across = (x > 0 and self.kind(x + 1, y) == "low") or (x < self.c.w - 1 and self.kind(x - 1, y) == "low")
        if self.style == "ruin":
            if south:
                return "TanobyRuins:" + ("2B4" if west else "2B7" if east else "2B5")
            if west:
                if y == 0:
                    return "TanobyRuins:2C0"
                if self.kind(x + 1, y) not in ("low", "door"):
                    return "TanobyRuins:2AC"
                return self.art(LOW, mask)
            if east:
                if y == 0:
                    return "TanobyRuins:28F"
                if self.kind(x - 1, y) not in ("low", "door"):
                    return "TanobyRuins:2AF"
                return self.art(LOW, mask)
            face = not self.wall(x, y + 1)
            if face and across and (x + y) % 2 == 0:  # a carved tablet in every other stone
                return f"{self.art(LOW, mask)}+art:under_band@{(x * 5 + y * 3) % 8},0"
            return self.art(LOW, mask)
        if south:  # seen from above only; black where there is nothing at the side
            return self.art(SOUTH, (mask & 1) | (0 if west else 8) | (0 if east else 2))
        if west:
            return self.art(WEST, mask & ~8)
        if east:
            return self.art(EAST, mask & ~2)
        # a wall that turns from running north and south into one seen from above only: a square of its top
        for dx, bit in ((-1, 8), (1, 2)):
            if mask & bit and mask & 4 and self.kind(x + dx, y) == "low" and self.nothing(x + dx, y + 1):
                return self.art(TOP, mask)
        token = self.art(LOW, mask)
        # floor shows beside a wall that is narrower than its cell
        return f"{self.floor(x, y)}+{token}"

    def cell(self, x, y):
        k = self.kind(x, y)
        if k == "void":
            return "B:008"
        if k == "floor":
            return self.floor(x, y)
        if k == "low":
            return self.low(x, y)
        if k == "top":
            if all(self.kind(x + dx, y + dy) in ("top", "void") for dx, dy in (N, E, S, W)):
                return "B:008"  # deep in the rock: FireRed shows a wall's rim and black beyond
            mask = self.mask(x, y)
            if self.fixed and y in (6, 10):  # above a shutter: the same two pictures the scripts put back
                if x in (2, 6, 10, 12, 16, 18):
                    mask = 6
                elif x in (3, 7, 11, 13, 17, 19):
                    mask = 12
            if not self.inside(x, y - 1):
                mask |= 1
            return self.art(TOP, mask)
        if k == "front":
            mask = self.mask(x, y) & 10
            if self.fixed and y in (7, 11) and x in (7, 13, 19):  # beside a shutter that runs north and south
                mask = 10
            return self.art(FRONT, mask)
        return None


def tunnel(p, x, y):
    """FireRed's Underground Path: a wall's face where Crystal has one, and its edges in the dark around."""
    c = p.c

    def floor(i, j):  # what stands on the floor counts as floor
        return p.inside(i, j) and (not c.solid(i, j) or p.kind(i, j) == "thing")

    def face(i, j):
        return p.kind(i, j) == "front"

    def u(ident):
        return f"UndergroundPath:{ident}"

    k = p.kind(x, y)
    if x < 17 and k in ("low", "side"):  # there the same metatiles are a stall's counter
        k = "thing"
    if k == "void" or (k == "thing" and c.solid(x, y) and p.nothing(x, y)):
        if face(x + 1, y):
            return u("28B")
        if face(x - 1, y):
            return u("28F")
        if floor(x, y - 1) or p.kind(x, y - 1) == "low":
            return u("2A5")
        if floor(x + 1, y) or p.kind(x + 1, y) == "low":
            return u("293")
        if floor(x - 1, y) or p.kind(x - 1, y) == "low":
            return u("297")
        if face(x, y + 1):
            return u("285")
        for (dx, dy), ident in (((1, 1), "283"), ((-1, 1), "287"), ((1, -1), "2A3"), ((-1, -1), "2A7")):
            if floor(x + dx, y + dy) or face(x + dx, y + dy):
                return u(ident)
        return "B:008"
    if k == "floor":
        left = not floor(x - 1, y) and p.kind(x - 1, y) not in ("low",)
        right = not floor(x + 1, y) and p.kind(x + 1, y) not in ("low",)
        if p.kind(x, y - 1) in ("front", "low"):
            return u("294" if left else "296" if right else "295")
        return u("288" if left else "28A" if right else "289")
    if k == "front":
        return u("29D" if x % 4 == 3 else "28D")
    if k == "side":
        west = p.nothing(x - 1, y)
        if p.kind(x, y + 1) in ("front",) or p.kind(x, y - 1) not in ("side",):
            return u("28B" if west else "28F")
        return u("293" if west else "297")
    if k == "low":
        return f"{u('289')}+{p.art(LOW, p.mask(x, y) & 10)}"
    return None


def draw(c, words):
    style = dict(w.split("=") for w in words)["style"]
    p = Place(c, style)
    if style == "tun":
        return [tunnel(p, x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
    return [p.cell(x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
