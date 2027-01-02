"""The lake under BLACKTHORN: Crystal draws the Dragon's Den's floor below in its outdoor set, so the cells are
sorted here and drawn as rules_cave draws the floor above (Cerulean Cave's green rock).

In a drawing:  rules den
The shrine, its fence and the sign are put on top in the drawing; the ground is laid under them here.
"""
import rules_cave

FLOOR = "001 002 05C 05E"  # 05C and 05E are the railed sides of the bridge and the island
WATER = "009 00B 06B 06C 06D 06E 06F 07E 07F"
STONE = "00A 012 013 014 015"  # rocks standing out of the water
RAILED = {0x017, 0x05B, 0x05C, 0x05D, 0x05E, 0x04F}  # railings and shrubs
UNDER = {0x060, 0x050, 0x051, 0x052, 0x042, 0x043, 0x046, 0x04B, 0x053, 0x054, 0x055}  # the sign and the shrine


class Den(rules_cave.Cave):
    def __init__(self, c):
        rules_cave.KINDS.setdefault(c.primary, {"floor": FLOOR, "water": WATER, "stone": STONE, "up": "07C"})
        super().__init__(c, {"look": "den"})

    def cell(self, x, y):
        if self.inside(x, y):
            i = self.c.id(x, y)
            if i in RAILED:
                return None  # the drawing's own
            if i in UNDER:
                return self.t("281")
        return super().cell(x, y)

    def wet_stone(self, x, y):
        return True  # every heap here stands in the lake


def draw(c, words):
    m = Den(c)
    return [m.cell(x, y) for y in range(c.h) for x in range(c.w)], [m.t("291")] * 4
