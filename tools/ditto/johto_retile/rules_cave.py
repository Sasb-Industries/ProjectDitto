"""Draws Johto's caves (Crystal's Cave, Dark Cave and Ice Path tilesets) in FireRed's cave pieces.

In a drawing:  rules cave look=brown
  look   brown    FireRed's Cave (Mt. Moon, Victory Road): Union Cave, Slowpoke Well, Dark Cave, Tohjo Falls
         mortar   Rock Tunnel's grey-green rock: Mt. Mortar
         sea      Seafoam's blue rock: the Whirl Islands
         ice      Seafoam with ice floors, as Icefall Cave: the Ice Path
         den      Cerulean Cave's green rock: the Dragon's Den
         silver   Navel Rock's white rock: Silver Cave

Every cell is sorted into what it is (floor, water, ice, rock, raised ground, stairs, ladder, hole, stone,
ledge, exit), then drawn from that. Rock is drawn by which of its neighbours are low ground: FireRed's own
maps put a top edge (289) on the far side of a mass, a face (299) on the near side, 290/292 at its sides and
288..29A at its corners; inner corners are 29B/29C/2A3/2A4. Crystal's walkable plateaus (the pale ground) are
drawn as rock tops where nobody gets, and as raised floor with a rim (2D0..2E2, as on Victory Road) where
somebody does. FireRed's Cave, Seafoam, Cerulean Cave, Rock Tunnel and Navel Rock sets share these numbers.
"""
import functools
import zlib

N, E, S, W = (0, -1), (1, 0), (0, 1), (-1, 0)
NW, NE, SW, SE = (-1, -1), (1, -1), (-1, 1), (1, 1)
SIDES = (("N", N), ("E", E), ("S", S), ("W", W))

CAVE, DARK, ICE = "gTileset_JohtoCave", "gTileset_JohtoDarkCave", "gTileset_JohtoIcePath"


def ids(text):
    return [int(t, 16) for t in text.split()]


# Crystal metatile -> what it is. Anything not named is rock.
PLAIN = {
    "floor": "001", "rim": "004", "raised": "006", "black": "000",
    "up_high": "009", "down_high": "00A", "up": "016", "down": "017",
    "stairs": "011", "mouth": "012", "mat": "013", "light": "014", "stone": "015",
    "water": "00E 018 019 01A 022 023 029 02A", "fall": "01B",
}
KINDS = {
    CAVE: PLAIN,
    DARK: PLAIN,
    ICE: {
        "floor": "001 002 003 004 005 006 011 012 02F 030 031 032 033 035 03A 03C 03D 03E 03F 040 041 042 043"
                 " 046 047 048 049 04A 04B 04C 04E 051 05A 05C 05D 05F",
        "raised": "00B 00C 00D 00F 014 015 016 017 018 019 021 022 024 026 027 028 075 076 077 078 079 07A",
        "rim": "009", "ice": "045", "stairs": "02A", "up": "007", "down": "013", "hole": "034",
        "stone": "01A 01B 02D 03B 044", "mat": "05E", "light": "060",
    },
}

LOOKS = {  # FireRed tileset, water, what may be scattered on the floor
    "brown": ("Cave", "G", {"sand", "crater"}),
    "mortar": ("RockTunnel", "G", {"crater"}),
    "sea": ("SeafoamIslands", "SF", {"sand"}),
    "ice": ("SeafoamIslands", "SF", set()),
    "den": ("CeruleanCave", "G", set()),
    "silver": ("NavelRock", "G", set()),
}

# pieces of a ground with edges: which sides (and, as small letters, corners) are something else
PLATFORM = {"": "2D9", "N": "2D1", "S": "2E1", "W": "2D8", "E": "2DA", "NW": "2D0", "NE": "2D2", "SW": "2E0",
            "ES": "2E2", "nw": "2D3", "ne": "2D4", "sw": "2DB", "se": "2DC"}
SAND = {"": "2FC", "N": "2F4", "S": "304", "W": "2FB", "E": "2FD", "NW": "2F3", "NE": "2F5", "SW": "303",
        "ES": "305", "nw": "2F8", "ne": "2F9", "sw": "300", "se": "301"}
WATER = {  # banks at the sides and above; the ground below a pool hides its own edge
    "G": {"": "G:12B", "N": "G:123", "W": "G:12A", "E": "G:12C", "NW": "G:120", "NE": "G:121",
          "nw": "G:131", "ne": "G:130"},
    "SF": {"": "SeafoamIslands:30C", "N": "SeafoamIslands:311", "W": "SeafoamIslands:313",
           "E": "SeafoamIslands:314", "NW": "SeafoamIslands:310", "NE": "SeafoamIslands:312",
           "nw": "SeafoamIslands:316", "ne": "SeafoamIslands:315"},
}


ROCKS = ("282", "283", "29F")  # loose rocks: the columns of art/cave_rocks.png


def chance(*what):
    """A number from 0 to 99 that stays the same for the same cell."""
    return zlib.crc32(repr(what).encode()) % 100


class Cave:
    def __init__(self, c, opts):
        self.c, self.look = c, opts.get("look", "brown")
        self.tiers = int(opts.get("tiers", 0))  # above this row, draw every plateau, also those nobody gets onto
        self.set, self.wet, self.extra = LOOKS[self.look]
        self.of = {i: k for k, t in KINDS[c.primary].items() for i in ids(t)}
        from retile_johto import behaviours, johto_maps
        self.b = {v: k for k, v in behaviours().items()}
        j = johto_maps()[c.name]
        self.warps = {(w["x"], w["y"]) for m in j for w in m["warp_events"]}
        self.things = {(o["x"], o["y"]) for m in j for o in m["object_events"] + m.get("bg_events", [])}
        self.reached = self.flood()
        self.sandy = self.patches() if "sand" in self.extra else set()
        self.craters = self.pits() if "crater" in self.extra else {}

    def t(self, ident):
        return f"{self.set}:{ident}"

    def inside(self, x, y):
        return 0 <= x < self.c.w and 0 <= y < self.c.h

    def behaviour(self, x, y):
        return self.b.get(self.c.attr(self.c.id(x, y)) & 0xFF, "")

    @functools.lru_cache(maxsize=None)
    def kind(self, x, y):
        if not self.inside(x, y):
            return "rock"
        beh = self.behaviour(x, y)
        if beh.startswith("MB_JUMP_"):
            return "ledge_" + beh[8].lower()
        return self.of.get(self.c.id(x, y), "rock")

    def flood(self):
        """The cells somebody gets to. Never over the map's edge (the ground all round a cave is the same
        pale ground as a plateau), and never across a one-sided wall."""
        seen, todo = set(), [p for p in self.warps | self.things if self.inside(*p)]
        while todo:
            x, y = todo.pop()
            if (x, y) in seen:
                continue
            seen.add((x, y))
            for dx, dy in (N, E, S, W):
                i, j = x + dx, y + dy
                if not (0 < i < self.c.w - 1 and 0 < j < self.c.h - 1):
                    continue
                if self.kind(i, j).startswith("ledge"):
                    i, j = i + dx, j + dy
                    if not (0 < i < self.c.w - 1 and 0 < j < self.c.h - 1):
                        continue
                if self.c.solid(i, j) or self.behaviour(i, j) == "MB_IMPASSABLE_NORTH" and dy == 1 \
                        or self.behaviour(x, y) == "MB_IMPASSABLE_NORTH" and dy == -1:
                    continue
                todo.append((i, j))
        return seen

    @functools.lru_cache(maxsize=None)
    def level(self, x, y):
        """'low' ground, 'high' ground that is walked on, or 'rock'."""
        k = self.kind(x, y)
        if k in ("floor", "water", "fall", "ice", "mat"):
            return "low"
        if k in ("raised", "rim", "up_high", "down_high"):
            return "high" if y < self.tiers or (x, y) in self.reached else "rock"
        if k in ("stone", "up", "down", "hole"):  # these stand on whatever ground is round them
            near = [(self.kind(x + dx, y + dy), (x + dx, y + dy)) for dx, dy in (N, E, S, W)]
            raised = any(k in ("raised", "rim", "up_high", "down_high") and p in self.reached for k, p in near)
            return "high" if raised and not {"floor", "water", "ice", "mat"} & {k for k, _ in near} else "low"
        return "rock"

    def open(self, x, y):
        """Low ground for the rock round it. A ledge is floor with a step in it."""
        return self.inside(x, y) and (self.level(x, y) == "low" or self.kind(x, y).startswith("ledge"))

    def area(self, x, y, pieces, same, prefix):
        """One cell of a ground with edges (as rules_outdoor.area)."""
        sides = "".join(d for d, v in SIDES if not same(x + v[0], y + v[1]))
        corner = [n for n, v, near in (("nw", NW, "NW"), ("ne", NE, "NE"), ("sw", SW, "SW"), ("se", SE, "ES"))
                  if not same(x + v[0], y + v[1]) and not set(near) & set(sides)]
        order = {"NS": "NS", "EW": "EW"}
        sides = order.get(sides, sides)
        if not corner and sides in pieces:
            return prefix + pieces[sides]
        if not sides and len(corner) == 1 and corner[0] in pieces:
            return prefix + pieces[corner[0]]
        quarters = []
        for a, b, c in (("N", "W", "nw"), ("N", "E", "ne"), ("S", "W", "sw"), ("S", "E", "se")):
            hit = (a in sides) * a + (b in sides) * b
            hit = {"SE": "ES"}.get(hit, hit)
            quarters.append(pieces.get(hit if hit else c if c in corner else "", pieces[""]))
        return "q(" + ",".join(prefix + q for q in quarters) + ")"

    # -------------------------------------------------------------- rock
    def high(self, x, y):
        return self.inside(x, y) and self.level(x, y) == "high"

    def rock(self, x, y):
        s = "".join(d for d, v in SIDES if self.open(x + v[0], y + v[1]))
        low = self.open
        # a wall with no low ground beside it, but raised ground: draw it against that
        if not s and self.c.solid(x, y):
            beside = [d for d, v in SIDES if self.high(x + v[0], y + v[1])]
            if beside:
                low, s = self.high, "".join(beside)
                if s == "N":  # the cliff under a plateau shows its face
                    s = "S"
            elif not any(self.open(x + v[0], y + v[1]) for v in (NW, NE, SW, SE)):
                low = self.high
        if not s and self.c.solid(x, y) and self.look != "ice":  # a bottom corner of a plateau
            for ident, piece, v in ((0x00B, "298", NE), (0x00D, "29A", NW)):
                if self.c.id(x, y) == ident and self.high(x + v[0], y + v[1]):
                    return self.t(piece)
        if not s:
            d = {n: low(x + v[0], y + v[1]) for n, v in (("nw", NW), ("ne", NE), ("sw", SW), ("se", SE))}
            piece = {"nw": "2A4", "ne": "2A3", "sw": "29C", "se": "29B"}
            hit = [n for n in d if d[n]]
            if len(hit) == 1:
                return self.t(piece[hit[0]])
            if hit:
                return "q(" + ",".join(self.t(piece[n] if d[n] else "291") for n in ("nw", "ne", "sw", "se")) + ")"
            return self.inner(x, y)
        one = {"N": "289", "S": "299", "W": "290", "E": "292", "NW": "288", "NE": "28A", "SW": "298",
               "ES": "29A", "NS": "299"}
        s = {"ES": "ES", "NE": "NE", "NS": "NS", "EW": "EW", "NW": "NW", "SW": "SW"}.get(s, s)
        if s == "N" and chance(self.c.name, x, y, "bump") < 8 and self.open(x - 1, y - 1) and self.open(x + 1, y - 1):
            return self.t("2D7")
        if s in one:
            return self.t(one[s])
        quarters = {"EW": ("290", "292", "290", "292"), "NEW": ("288", "28A", "290", "292"),
                    "ESW": ("290", "292", "298", "29A"), "NSW": ("288", "289", "298", "299"),
                    "NES": ("289", "28A", "299", "29A"), "NESW": ("288", "28A", "298", "29A")}[s]
        return "q(" + ",".join(self.t(q) for q in quarters) + ")"

    def inner(self, x, y):
        """The top of the rock, with a loose stone here and there."""
        far = all(self.inside(x + dx, y + dy) and self.level(x + dx, y + dy) == "rock" and self.kind(x + dx, y + dy) != "black"
                  for dx in (-1, 0, 1) for dy in (-1, 0, 1))
        if far and self.c.solid(x, y) and x % 3 == 1 and y % 3 == 1 and chance(self.c.name, x, y, "rock") < 30:
            return self.t("2CF")
        return self.t("291")

    # -------------------------------------------------------------- floor
    def free(self, x, y):
        """Plain low floor with nothing on it."""
        return self.inside(x, y) and self.kind(x, y) == "floor" and (x, y) not in self.warps

    def patches(self):
        """Sand (moss, snow) in the wider parts of the floor: blobs of overlapping 2x2 squares."""
        squares = [(x, y) for y in range(self.c.h - 1) for x in range(self.c.w - 1)
                   if all(self.free(x + i, y + j) for i in (0, 1) for j in (0, 1))]
        seeds, out = [], set()
        for x, y in sorted(squares, key=lambda p: chance(self.c.name, p, "sand") * 1000 + p[1] * 40 + p[0]):
            if len(seeds) >= max(1, len(squares) // 45):
                break
            if any(abs(x - a) + abs(y - b) < 12 for a, b in seeds):
                continue
            near = {(i, j) for i, j in squares
                    if ((i - x) / 3.6) ** 2 + ((j - y) / 2.6) ** 2 <= 0.6 + chance(self.c.name, i, j, "edge") / 100}
            joined, todo = set(), [(x, y)]
            while todo:  # only the squares that hang together
                i, j = todo.pop()
                if (i, j) in near and (i, j) not in joined:
                    joined.add((i, j))
                    todo += [(i + a, j + b) for a, b in (N, E, S, W)]
            blob = {(i + a, j + b) for i, j in joined for a in (0, 1) for b in (0, 1)}
            xs, ys = {i for i, _ in blob}, {j for _, j in blob}
            if len(blob) >= 14 and len(xs) >= 4 and len(ys) >= 3:
                seeds.append((x, y))
                out |= blob
        return out

    def pits(self):
        """FireRed's old crater, 2x2, once or twice on a big floor."""
        out, placed = {}, []
        spots = [(x, y) for y in range(1, self.c.h - 2) for x in range(1, self.c.w - 2)
                 if all(self.free(x + i, y + j) and (x + i, y + j) not in self.things | self.sandy
                        for i in range(-1, 3) for j in range(-1, 3))]
        for x, y in sorted(spots, key=lambda p: chance(self.c.name, p, "pit") * 1000 + p[1] * 40 + p[0]):
            if len(placed) >= min(3, len(spots) // 20):
                break
            if any(abs(x - a) + abs(y - b) < 14 for a, b in placed):
                continue
            placed.append((x, y))
            for i, j, ident in ((0, 0, "2D5"), (1, 0, "2D6"), (0, 1, "2DD"), (1, 1, "2DE")):
                out[x + i, y + j] = ident
        return out

    def floor(self, x, y):
        if self.look == "ice":
            near = [d for d, v in SIDES if self.kind(x + v[0], y + v[1]) == "ice"]
            fringe = {"E": "34A", "W": "34C", "S": "343", "N": "353"}
            if len(near) == 1:
                return self.t(fringe[near[0]])
            if near:
                q = [fringe.get(a if a in near else b if b in near else "", "281") for a, b in
                     (("N", "W"), ("N", "E"), ("S", "W"), ("S", "E"))]
                return "q(" + ",".join(self.t(i) for i in q) + ")"
        if (x, y) in self.sandy:
            return self.area(x, y, SAND, lambda i, j: (i, j) in self.sandy, self.set + ":")
        if (x, y) in self.craters:
            return self.t(self.craters[x, y])
        return self.t("281")

    def platform(self, x, y):
        """Raised floor: a rim wherever the ground beside it is not raised."""
        def same(i, j):
            return self.inside(i, j) and (self.level(i, j) == "high" or self.kind(i, j) == "stairs")
        return self.area(x, y, PLATFORM, same, self.set + ":")

    def ground(self, x, y):
        return self.platform(x, y) if self.level(x, y) == "high" else self.floor(x, y)

    def water(self, x, y):
        def wet(i, j):
            return j > y or not self.inside(i, j) or self.kind(i, j) in ("water", "fall") \
                or self.kind(i, j) == "stone" and self.wet_stone(i, j)
        return self.area(x, y, WATER[self.wet], wet, "")

    @functools.lru_cache(maxsize=None)
    def wet_stone(self, x, y):
        """A heap of stones stands in the water if it touches water and no ground."""
        heap, todo, near = set(), [(x, y)], set()
        while todo:
            i, j = todo.pop()
            if (i, j) in heap:
                continue
            heap.add((i, j))
            for dx, dy in (N, E, S, W):
                k = self.kind(i + dx, j + dy)
                near.add(k)
                if k == "stone":
                    todo.append((i + dx, j + dy))
        return "water" in near and not near & {"floor", "ice", "mat"}

    def stone(self, x, y):
        if self.wet_stone(x, y):
            row = list(LOOKS).index(self.look)
            return f"{WATER[self.wet]['']}+art:cave_rocks@{chance(self.c.name, x, y) % len(ROCKS)},{row}"
        if self.look == "ice" and sum(self.kind(x + dx, y + dy) == "ice" for dx, dy in (N, E, S, W)) >= 2:
            r = chance(self.c.name, x, y, "ice") % 5  # snowy ones, and bare ones put on the ice
            return self.t(("34F", "33F", "347")[r]) if r < 3 else \
                f"{self.t('34B')}+art:cave_rocks@{r - 3},{list(LOOKS).index(self.look)}"
        r = chance(self.c.name, x, y, "stone")
        return self.t("282" if r < 55 else "283" if r < 80 else "29F")

    # -------------------------------------------------------------- one cell
    def cell(self, x, y):
        k = self.kind(x, y)
        if k == "black":
            return "Cave:2F2"
        if k == "water":
            return self.water(x, y)
        if k == "fall":
            up, down = self.kind(x, y - 1) == "fall", self.kind(x, y + 1) == "fall"
            return "G:127" if not up else "G:12F" if down else "G:137"
        if k == "ice":
            return self.t("34B")
        if k == "stone":
            return self.stone(x, y)
        if k == "stairs":
            return self.t("2B4" if self.look == "den" else "284")
        if k == "mouth":
            return self.t("294")  # the tall dark way in (28C is only the top of it)
        if k == "light":
            return self.t("2C9")
        if k == "mat":
            return self.t("287" if self.kind(x, y + 1) == "light" else "281")
        if k == "hole":
            return self.t("35B" if self.look == "ice" else "286")
        if k in ("down", "down_high"):
            return self.t("285")
        if k in ("up", "up_high"):
            if self.kind(x, y - 1) == "rock" and self.level(x, y - 1) == "rock" and self.open(x, y):
                return self.t("297")  # the ladder runs up the face behind
            return self.t("296")
        if k.startswith("ledge"):
            if k == "ledge_w":
                return self.t("2A8")
            if k == "ledge_e":
                return self.t("2A9")
            left = self.kind(x - 1, y) in ("ledge_s", "rock")  # a ledge runs into a wall without ending
            right = self.kind(x + 1, y) in ("ledge_s", "rock")
            high = self.level(x, y - 1) == "high"
            if left and right:
                return self.t("2C2" if high else "2C1")
            if right:
                return self.t("2BE" if high else "2BC")
            if left:
                return self.t("2BF" if high else "2BD")
            return self.t("2C2" if high else "2C1")
        if self.level(x, y) == "high" or k == "floor":
            return self.ground(x, y)
        # rock
        if self.kind(x, y + 1) in ("up", "up_high") and self.level(x, y) == "rock" and self.open(x, y + 1):
            return self.t("28F")  # the top of the ladder in the cell below
        if self.kind(x - 1, y) == "light":
            return self.t("2CA")
        if self.kind(x + 1, y) == "light":
            return self.t("2C8")
        return self.rock(x, y)

    def border(self):
        if self.of.get(self.c.border[0] & 0x3FF) == "black":
            return ["Cave:2F2"] * 4
        return [self.t("291")] * 4


def draw(c, words):
    m = Cave(c, dict(w.split("=") for w in words))
    return [m.cell(x, y) for y in range(c.h) for x in range(c.w)], m.border()
