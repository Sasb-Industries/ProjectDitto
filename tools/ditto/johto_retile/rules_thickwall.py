"""Thick walls drawn by what lies around them: the Olivine Lighthouse and the cellars.

In a drawing:  rules thickwall look=light      (white and blue: TrainerTower's floor)
               rules thickwall look=cellar     (grey stone: the Department Store's basement, the port passage)
               north=lift|exit             (cellar: what the way north is)
"""
LOOKS = {
    "light": dict(p="l", walls={0x025, 0x040, 0x026}, faces={0x040: "face", 0x026: "window"},
                  floor=("TrainerTower:281", "TrainerTower:283", "TrainerTower:284", "TrainerTower:285")),
    "cellar": dict(p="k", walls={0x005, 0x008, 0x00A, 0x00B, 0x00C, 0x00F, 0x010}, faces=None,
                   floor=("IslandHarbor:281", "k.shade_n", "k.shade_w", "k.shade_nw")),
}
PIECES = {
    "light": {0x03E: "l.up", 0x01D: "l.down", 0x024: "l.hole", 0x01E: "l.mat", 0x00A: "l.carpet", 0x00D: "l.stool",
              0x00B: "l.table_00", 0x00C: "l.table_10", 0x027: "l.table_01", 0x028: "l.table_11",
              0x02D: "l.table_02", 0x02E: "l.table_12", 0x01B: "l.bed_00", 0x01C: "l.bed_01"},
    "cellar": {0x00D: "k.crate", 0x002: "k.up", 0x003: "k.down", 0x018: "k.planttop",
               0x019: "k.plantfoot"},
}


def draw(c, words):
    opts = dict(w.split("=") for w in words)
    look = opts["look"]
    k = LOOKS[look]
    p, walls = k["p"], k["walls"]

    def at(x, y):
        return c.id(x, y) if 0 <= x < c.w and 0 <= y < c.h else None

    def wall(x, y):                      # the map's edge counts: nothing is seen beyond it
        return at(x, y) is None or at(x, y) in walls

    def floorlike(x, y):
        return at(x, y) is not None and at(x, y) not in walls and at(x, y) != 0x000

    def face(x, y):
        """The face a cell shows, if it shows one."""
        if k["faces"]:
            return k["faces"].get(at(x, y))
        return "face" if at(x, y) in walls and floorlike(x, y + 1) else None

    def cell(x, y):
        m = c.id(x, y)
        if m in walls:
            here = face(x, y)
            if here:
                left = face(x - 1, y) is None and at(x - 1, y) is not None
                right = face(x + 1, y) is None and at(x + 1, y) is not None
                end = ("w" if left else "") + ("e" if right else "")
                return f"{p}.{here}" + ("_" + end if end else "")
            sides = [d for d, i, j in (("n", x, y - 1), ("e", x + 1, y), ("s", x, y + 1), ("w", x - 1, y))
                     if wall(i, j)]
            corners = []
            for name, i, j in (("ne", x + 1, y - 1), ("es", x + 1, y + 1), ("sw", x - 1, y + 1), ("wn", x - 1, y - 1)):
                if name[0] in sides and name[1] in sides and not wall(i, j):
                    corners.append(name)
            return f"{p}.t_" + ("".join(sides) or "o") + "".join("_" + n for n in corners)
        if m == 0x000:
            if look == "light" and floorlike(x, y - 1):
                return "l.void_lip"
            return f"{p}.void"
        if look == "cellar" and m == 0x013:     # the way north: the elevator, or out into the town
            half = "00" if at(x + 1, y) == 0x013 else "10"
            return f"k.{opts['north']}_{half}"
        if m in PIECES[look]:
            return PIECES[look][m]
        plain, north, west, both = k["floor"]
        if look == "cellar" and m == 0x001 or look == "light" and m == 0x01A:
            up = y > 0 and c.solid(x, y - 1)
            side = x > 0 and c.solid(x - 1, y)
            return both if up and side else north if up else west if side else plain
        raise SystemExit(f"rules_thickwall: {c.name} ({x},{y}): Crystal {m:03X}")

    return [cell(x, y) for y in range(c.h) for x in range(c.w)], ["B:008"] * 4
