"""Draws Johto's routes and towns: ground, paths, trees, water, cliffs, ledges, fences.

In a drawing:  rules outdoor path=sand rock=sand ...
  path   what Crystal's pale ground becomes: sand (yellow, with a grass border), tan (rocky ground, for
         mountains), pave (grey slabs, for cities), light (Pallet's pale grass)
  brick  what its pink brick becomes: pave, cobble, planks (default: planks where it bridges water, else path)
  water  sea or pond
Buildings are not drawn here: 'put' them. Every cell they stand on is first drawn as ground.

The edge pieces are the ones FireRed's own maps use most in each situation (counted over all its outdoor maps).
"""
import functools

N, E, S, W = (0, -1), (1, 0), (0, 1), (-1, 0)
OUTDOOR, MODERN = "gTileset_JohtoOutdoor", "gTileset_JohtoOutdoorModern"


def ids(text):
    return [int(t, 16) for t in text.split()]


KINDS = {
    OUTDOOR: {
        "path": "001 07D", "grass": "002", "tall": "003", "flower": "004 005", "tree": "006 007", "bush": "04F",
        "brick": "008 016 018 019", "whirl": "009", "searock": "00A", "water": "00B 05F 06B 06C 06D 06E 06F 07E 07F",
        "boulder": "012 013 014 015", "fence": "017 05B 05C 05D 05E", "sign": "060",
        "rock": "072 075", "r_w": "071", "r_e": "073", "r_nw": "074", "r_ne": "076", "r_sw": "077", "r_s": "078",
        "r_se": "079", "r_in_e": "07A", "r_in_w": "07B", "cave": "07C",
        "ledge_s": "089 08A", "ledge_e": "08B 08D", "ledge_w": "08C 08E",
        "stub_sw": "066 069", "stub_s": "067", "stub_se": "068 06A",
    },
    MODERN: {
        "path": "000 001 009 00A 068", "grass": "002 059", "tall": "003", "flower": "004 005", "tree": "006 007",
        "bush": "04E", "brick": "008 015 017 018 074 075", "searock": "04F", "water": "050 063 064 065 066 067 072 082",
        "boulder": "011 012 013 014", "fence": "016 053 054 055 056", "sign": "052",
        "rock": "077 07A", "r_w": "076", "r_e": "078", "r_sw": "07C", "r_s": "07D", "r_se": "07E", "r_in_e": "07F",
        "r_in_w": "07B", "cave": "081", "ledge_s": "086 087", "ledge_w": "088", "stub_sw": "061 079",
        "rail": "084 085",
    },
}
FENCE_V = {OUTDOOR: {0x5C: "w", 0x5E: "e", 0x5B: "sw", 0x5D: "se"}, MODERN: {0x54: "w", 0x56: "e", 0x53: "sw", 0x55: "se"}}
GRASSY = {"grass", "tall", "flower", "tree", "bush"}
ROCKY = {"rock", "r_w", "r_e", "r_nw", "r_ne", "r_sw", "r_s", "r_se", "r_in_e", "r_in_w", "cave", "boulder"}

# side masks (which of N E S W are not the same ground) -> FireRed's piece
AREA = {
    "sand": {"": "0DC", "N": "0D4", "S": "0E4", "W": "0DB", "E": "0DD", "NW": "0D3", "NE": "0D5", "SW": "0E3", "ES": "0E5",
             "nw": "102", "ne": "103", "sw": "104", "se": "105"},
    "tan": {"": "0D9", "N": "0D1", "S": "0E1", "W": "0D8", "E": "0DA", "NW": "0D0", "NE": "0D2", "SW": "0E0", "ES": "0E2",
            "nw": "0FE", "ne": "0FF", "sw": "106", "se": "107"},
    "pave": {"": "16E", "N": "166", "S": "176", "W": "16D", "E": "16F", "NW": "165", "NE": "167", "SW": "175", "ES": "177",
             "nw": "195", "ne": "196", "sw": "19D", "se": "19E"},
    "cobble": {"": "1C1", "N": "1B9", "S": "1C9", "W": "1C0", "E": "1C2", "NW": "1B8", "NE": "1BA", "SW": "1C8", "ES": "1CA",
               "nw": "1BB", "ne": "1BC", "sw": "1C3", "se": "1C4"},
    "light": {"": "0C6", "N": "0BE", "S": "0CE", "W": "0C5", "E": "0C7", "NW": "0BD", "NE": "0BF", "SW": "0CD", "ES": "0CF",
              "nw": "0C3", "ne": "0C4", "sw": "0CB", "se": "0CC"},
}
SEA = {"": "12B", "N": "123", "W": "12A", "E": "12C", "NW": "122", "NE": "124", "nw": "131", "ne": "130"}
POND = {"": "1A9", "N": "1A6", "W": "1AD", "E": "1AF", "NW": "1A5", "NE": "1A7", "nw": "1B4", "ne": "1B3"}


class Map:
    def __init__(self, c, opts):
        self.auto = "brick" not in opts
        self.c, self.opts = c, {"path": "sand", "brick": "planks", "water": "sea", **opts}
        table = KINDS[c.primary]
        self.of = {i: k for k, t in table.items() for i in ids(t)}

    @functools.lru_cache(maxsize=None)
    def kind(self, x, y):
        """Off the map counts as more of the nearest cell."""
        x, y = min(max(x, 0), self.c.w - 1), min(max(y, 0), self.c.h - 1)
        k = self.of.get(self.c.id(x, y), "building")
        if k == "brick" and self.auto:
            return "brick" if (x, y) in self.bridges else "path"
        return k

    @functools.cached_property
    def bridges(self):
        """Brick that has water beside it, and all brick joined to it. Any other is a doormat."""
        raw = lambda x, y: self.of.get(self.c.id(x, y)) if 0 <= x < self.c.w and 0 <= y < self.c.h else None
        cells = {(x, y) for y in range(self.c.h) for x in range(self.c.w) if raw(x, y) == "brick"}
        stack = [(x, y) for x, y in cells if any(raw(x + dx, y + dy) == "water" for dx, dy in (N, E, S, W))]
        out = set()
        while stack:
            p = stack.pop()
            if p in cells and p not in out:
                out.add(p)
                stack += [(p[0] + dx, p[1] + dy) for dx, dy in (N, E, S, W)]
        return out

    @functools.lru_cache(maxsize=None)
    def ground(self, x, y):
        """The ground a cell has or would have under what stands on it: path, grass, brick, water, rock."""
        k = self.kind(x, y)
        if k in ("path", "brick", "water"):
            return k
        if k in ("searock", "whirl"):
            return "water"
        if k in GRASSY:
            return "grass"
        if k == "rail":
            return "path"
        i = self.c.id(min(max(x, 0), self.c.w - 1), min(max(y, 0), self.c.h - 1))
        if k.startswith(("ledge", "stub")):
            pale = (0x8A, 0x8B, 0x8E, 0x66, 0x67, 0x68) if self.c.primary == OUTDOOR else (0x87,)
            return "path" if i in pale else "grass"
        if k in ROCKY and k != "boulder":
            return "rock"
        # a fence, sign, boulder or building: what most cells around are
        votes = {}
        for dx, dy in (N, E, S, W, (-1, -1), (1, -1), (-1, 1), (1, 1), (0, 2), (2, 0), (-2, 0), (0, -2)):
            o = self.kind(x + dx, y + dy)
            if k == "boulder" and o in ("water", "searock"):
                g = "water"
            else:
                g = o if o in ("path", "brick") else "grass" if o in GRASSY else \
                    "rock" if k == "building" and o in ROCKY - {"boulder"} else \
                    self.ground(x + dx, y + dy) if o.startswith(("ledge", "stub")) else None
            if g:
                votes[g] = votes.get(g, 0) + (2 if abs(dx) + abs(dy) == 1 else 1)
        if len(votes) > 1:  # rock only where a building stands in nothing else
            votes.pop("rock", None)
        return max(sorted(votes), key=votes.get) if votes else "grass"

    def area(self, x, y, pieces, same):
        """One cell of a ground with edges. Sides first; a corner FireRed has no whole piece for is put
        together from quarters."""
        sides = "".join(d for d, v in zip("NESW", (N, E, S, W)) if not same(x + v[0], y + v[1]))
        corner = [n for n, v, near in (("nw", (-1, -1), "NW"), ("ne", (1, -1), "NE"), ("sw", (-1, 1), "SW"), ("se", (1, 1), "ES"))
                  if not same(x + v[0], y + v[1]) and not set(near) & set(sides)]
        if not corner and sides in pieces:
            return "G:" + pieces[sides]
        if not sides and len(corner) == 1 and corner[0] in pieces:
            return "G:" + pieces[corner[0]]
        quarters = []
        for a, b, c in (("N", "W", "nw"), ("N", "E", "ne"), ("S", "W", "sw"), ("S", "E", "se")):
            hit = (a in sides) * a + (b in sides) * b
            hit = {"SE": "ES"}.get(hit, hit)
            quarters.append(pieces.get(hit if hit else c if c in corner else "", pieces[""]))
        return "q(" + ",".join("G:" + q for q in quarters) + ")"

    def land(self, x, y):
        g = self.ground(x, y)
        if g in ("path", "brick"):
            look = self.opts[g]
            if look == "planks":
                return self.planks(x, y)
            if self.kind(x, y) == "building":  # hardly seen: one picture for all
                return "G:" + AREA[self.opts["path"]][""]
            grass = {"grass"}
            return self.area(x, y, AREA[look], lambda i, j: self.ground(i, j) not in grass)
        if g == "water":
            return self.water(x, y)
        if g == "rock":
            return "G:0D9"
        return "G:001"

    def planks(self, x, y):
        """A wooden bridge: posts at its left and right ends."""
        west, east = self.kind(x - 1, y) == "brick", self.kind(x + 1, y) == "brick"
        return "G:" + ("1BE" if west and east else "1BD" if east else "1BF" if west else "1BE")

    def water(self, x, y):
        """Banks above and beside; the land below hides its own edge. The shadow of a bridge."""
        wet = lambda i, j: self.ground(i, j) == "water" or self.kind(i, j) == "brick"
        if self.opts["brick"] == "planks" and self.kind(x, y - 1) == "brick":
            return "G:1CE"
        pieces = SEA if self.opts["water"] == "sea" else POND
        return self.area(x, y, pieces, lambda i, j: j > y or wet(i, j))

    def tree(self, x, y):
        x0, y0, right = x & ~1, y & ~1, x & 1
        tree = lambda i, j: self.kind(i, j) == "tree"
        beside = tree(x0 + 2, y) if right else tree(x0 - 1, y)
        if y == y0:
            return "G:" + (("01D" if beside else "01F") if right else ("01C" if beside else "01E"))
        if tree(x, y0 + 2):
            return "G:" + (("015" if beside else "017") if right else ("014" if beside else "016"))
        return "G:" + (("025" if beside else "027") if right else ("024" if beside else "026"))

    def rock(self, x, y, k):
        """Crystal's cliff pieces have FireRed twins. Behind an edge lies whatever is beyond it."""
        def beyond(*ways):
            for dx, dy in ways:
                g = self.ground(x + dx, y + dy)
                if g != "rock":
                    return g
            return "rock"
        look = {"grass": 0, "path": {"sand": 2, "tan": 1}.get(self.opts["path"], 0), "brick": 2, "water": 3, "rock": 4}
        #            grass  tan    sand   water  rock
        top_l = ("068", "080", "098", "117", "06B")
        top = ("069", "081", "099", "27B", "06C")
        top_r = ("06A", "082", "09A", "11F", "06D")
        left = ("070", "0A0", "0A0", "070", "0A1")
        right = ("072", "0A2", "0A2", "072", "075")
        low_l = ("078", "090", "0A8", "078", "07B")
        low = ("079", "079", "079", "079", "07C")
        low_r = ("07A", "092", "0AA", "07A", "07D")
        p = {"r_w": lambda: left[look[beyond(W)]], "r_e": lambda: right[look[beyond(E)]],
             "r_s": lambda: low[look[beyond(S)]], "r_sw": lambda: low_l[look[beyond(W, S)]],
             "r_se": lambda: low_r[look[beyond(E, S)]], "r_nw": lambda: top_l[look[beyond(N, W)]],
             "r_ne": lambda: top_r[look[beyond(N, E)]]}
        if k == "r_s" and self.kind(x, y - 1) not in ROCKY:  # a wall with open ground on top: a ledge's look
            return "G:" + ("087", "08F", "097", "087", "087")[look[self.ground(x, y - 1)]]
        if k in p:
            return "G:" + p[k]()
        if k == "r_in_e":  # the foot of a wall that turns into the cliff's left edge
            return "G:0B2" if self.kind(x, y + 1) not in ROCKY else "G:071"
        if k == "r_in_w":
            return "G:0B3" if self.kind(x, y + 1) not in ROCKY else "G:071"
        above = self.ground(x, y - 1)
        if k == "rock" and above != "rock":
            return "G:" + top[look[above]]
        return "G:071"

    def fence(self, x, y):
        v = FENCE_V[self.c.primary].get(self.c.id(x, y))
        west, east = self.kind(x - 1, y) == "fence", self.kind(x + 1, y) == "fence"
        if v == "w":
            return "G:0F4"
        if v == "e":
            return "G:0F5"
        return "G:0E7" if west and east else "G:0EF" if west else "G:0EE" if east else "G:0E7"

    def edge(self, sand, ground, plain):
        """A low wall: FireRed has it on grass and on sand; on other ground it is laid over that."""
        if ground != "path":
            return f"G:{plain}"
        look = self.opts["path"]
        if look == "sand" and sand:
            return f"G:{sand}"
        return f"G:{AREA[look]['']}+G:{plain}"

    def cell(self, x, y):
        k, ground = self.kind(x, y), self.land(x, y)
        if k == "tree":
            return self.tree(x, y)
        if k in ("water", "path", "brick"):
            out = ground
        elif k == "grass":
            out = "G:001"
        elif k == "tall":
            out = "G:00D"
        elif k == "flower":
            out = "G:004"
        elif k == "bush":
            out = "G:005"
        elif k == "sign":
            out = f"{ground}+G:002/u"
        elif k == "searock":
            out = self.searock(x, y)
        elif k == "whirl":
            out = ground
        elif k == "fence":
            f = self.fence(x, y)
            loose = {"G:0E7": 2, "G:0EE": 3, "G:0EF": 4, "G:0F4": 5, "G:0F5": 6}[f]
            out = f if ground == "G:001" else f"{ground}+art:city_loose@{loose},0/u"
        elif k == "boulder":
            out = self.boulder(x, y, ground)
        elif k == "ledge_s" or k == "stub_s":
            left, right = (self.kind(x + d, y) not in ("path", "grass", "tall", "flower") for d in (-1, 1))
            g = self.ground(x, y - 1) if k == "ledge_s" else self.ground(x, y)
            out = self.edge("097" if left and right else None, g,
                            "087" if left and right else "0B0" if right else "0B1")
        elif k in ("ledge_w", "ledge_e", "stub_sw", "stub_se"):
            sand, plain = {"ledge_w": ("0AB", "085"), "ledge_e": ("0AC", "086"),
                           "stub_sw": ("0AD", "08D"), "stub_se": ("0AE", "08E")}[k]
            out = self.edge(sand, self.ground(x, y), plain)
        elif k == "cave":
            out = "G:0A9"
        elif k == "rail":
            out = f"{ground}+art:city_rails@0,{int(self.kind(x, y - 1) == 'rail')}"
        elif k == "building":
            out = "G:071" if self.ground(x, y) == "rock" else ground
        else:
            out = self.rock(x, y, k)
        # the tip of a tree that stands in the cell below
        if self.kind(x, y + 1) == "tree" and y + 1 < self.c.h and (y + 1) % 2 == 0 and k not in ("tree", "building"):
            if k == "tall":
                out = "G:00B" if x % 2 == 0 else "G:00C"
            elif out == "G:001":
                out = "G:00E" if x % 2 == 0 else "G:00F"
            elif k == "water" and out == "G:12B":
                out = "G:10A" if x % 2 == 0 else "G:10B"
            elif k == "fence" and ground != "G:001":
                pass  # three pictures on one cell: the tree's tip gives way
            elif k == "bush":
                out = "G:00E+G:005" if x % 2 == 0 else "G:00F+G:005"
            else:
                out = f"{out}+G:{'00E' if x % 2 == 0 else '00F'}"
        if y and k in ("grass", "tall", "flower", "bush", "path", "sign") and self.ground(x, y - 1) == "water" \
                and self.kind(x, y - 1) not in ("building", "fence"):  # the lip of a south bank
            lip = "134" if self.ground(x + 1, y - 1) != "water" else "133"
            out = f"G:{lip}" if out == "G:001" else f"{out}+G:{lip}"
        return out

    def searock(self, x, y):
        """FireRed's sea rocks lie on a corner between four cells; here one fills each cell."""
        return "mid(G:110,G:111,G:118,G:119)"

    def boulder(self, x, y, ground):
        """Crystal's 2x2 block of rock, standing in water or on land."""
        part = self.c.id(x, y) - (0x12 if self.c.primary == OUTDOOR else 0x11)  # 0 1 / 2 3
        top, left = part < 2, part % 2 == 0
        piece = ("068" if left else "06A") if top else ("078" if left else "07A")
        if ground == "G:001":
            return f"G:{piece}"
        return f"{ground}+art:city_loose@{int(not left)},{int(not top)}/u"

    def border(self):
        ks = [self.of.get(v & 0x3FF, "building") for v in self.c.border]
        if ks[0] == "tree":
            return ["G:01C", "G:01D", "G:014", "G:015"]
        if ks[0] in ("water", "searock"):
            return ["G:12B"] * 4
        if ks[0] in ROCKY:
            return ["G:071"] * 4
        return ["G:001"] * 4


def draw(c, words):
    m = Map(c, dict(w.split("=") for w in words))
    return [m.cell(x, y) for y in range(c.h) for x in range(c.w)], m.border()
