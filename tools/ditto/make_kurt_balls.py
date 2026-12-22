#!/usr/bin/env python3
"""Project Ditto: draws Kurt's seven balls (our own pixel art, after the official designs).

Writes graphics/balls/<name>.png (16x48: closed, opening, open) and the bag icons
graphics/items/icons/<name>_ball.png with graphics/items/icon_palettes/<name>_ball.pal.
The silhouettes and shading are those of the game's own Poke Ball; the markings on the top
half are drawn below. Run it again after changing a design: python3 tools/ditto/make_kurt_balls.py
"""
from pathlib import Path
from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
BALLS = ROOT / "graphics/balls"
ICONS = ROOT / "graphics/items/icons"
PALS = ROOT / "graphics/items/icon_palettes"

# name: top-half shades (dark to highlight), accents A B C, battle markings, icon markings.
# Battle markings cover rows 3-8 of a 16px frame; icon markings rows 4-13 of the 24px icon.
# A letter paints only where the top half is; '.' keeps the base colour.
DESIGNS = {
    "level": (  # black top with a yellow crown and a red centre stripe
        [(16, 16, 16), (40, 40, 40), (66, 66, 66), (120, 120, 120)],
        [(255, 205, 32), (230, 57, 41), (255, 238, 130)],
        ["......AAAA......",
         ".....AABBAA.....",
         "....AA.BB.AA....",
         "...AA..BB..AA...",
         "...A...BB...A..."],
        [".........AAAAAA.........",
         "........AACCAAAA........",
         ".......AAAABBAAAA.......",
         "......AAA..BB..AAA......",
         ".....AAA...BB...AAA.....",
         "....AAA....BB....AAA....",
         "....AA.....BB.....AA....",
         "....A......BB......A...."]),
    "lure": (  # blue top with red bands and yellow dots
        [(24, 57, 139), (41, 90, 189), (57, 123, 230), (139, 189, 255)],
        [(230, 57, 49), (255, 213, 57), (255, 140, 120)],
        ["................",
         ".....AAAAAA.....",
         "...AA......AA...",
         "....B......B....",
         "..AA........AA.."],
        ["........................",
         "........................",
         "........AAAAAAAA........",
         "......AAACCCAAAAAA......",
         "....AAA..........AAA....",
         "......BB........BB......",
         "......BB........BB......",
         "....AAA..........AAA...."]),
    "moon": (  # navy top with a yellow crescent and pale side patches
        [(16, 32, 82), (24, 49, 115), (41, 74, 156), (98, 131, 213)],
        [(255, 222, 65), (131, 205, 238), (255, 246, 180)],
        ["................",
         "......AAA.......",
         "...B.AA......B..",
         "...B.AA.....BB..",
         "..BB..AAA...BB.."],
        ["........................",
         "..........AAAA..........",
         "........AAAA............",
         ".......AAA.........B....",
         "....B..AAA........BB....",
         "....B..AAA........BBB...",
         "....BB..AAAA.....BBBB...",
         "....BB....AAAA...BBBB..."]),
    "friend": (  # green top with red side patches and a yellow ring on the front
        [(32, 98, 41), (49, 139, 57), (74, 180, 74), (164, 230, 139)],
        [(230, 65, 49), (255, 213, 57), (255, 246, 180)],
        ["................",
         "......BBBB......",
         "...A.B....B.A...",
         "..AA.B....B.AA..",
         "..AA..BBBB..AA.."],
        ["........................",
         "........................",
         ".........BBBBBB.........",
         "....AA.BB......BB.AA....",
         "....AAAB........BAAA....",
         "....AAAB........BAAA....",
         "....AAA.BB....BB.AAA....",
         "....AA....BBBB....AA...."]),
    "fast": (  # orange-red top with two yellow lightning bolts
        [(164, 57, 16), (213, 82, 16), (247, 123, 24), (255, 189, 98)],
        [(255, 230, 49), (255, 255, 180), (180, 32, 24)],
        ["................",
         ".....AA...AA....",
         "....AA...AA.....",
         "...AAAA.AAAA....",
         ".....AA...AA....",
         "....A....A......"],
        ["........................",
         "........AAA.....AAA.....",
         ".......AAA.....AAA......",
         "......AAA.....AAA.......",
         ".....AAAAAA..AAAAAA.....",
         "........AAA.....AAA.....",
         ".......AAA.....AAA......",
         "......AA......AA........"]),
    "heavy": (  # steel grey top with blue rivets
        [(74, 82, 98), (106, 115, 131), (148, 156, 172), (205, 213, 222)],
        [(49, 74, 180), (106, 148, 238), (24, 32, 90)],
        ["................",
         ".....BA..BA.....",
         "....BAA..AAB....",
         "..BA........BA..",
         "..AA...BA...AA.."],
        ["........................",
         "........BA....BA........",
         ".......BAAA..BAAA.......",
         "........AA....AA........",
         "....BA............BA....",
         "....AAA....BA....AAA....",
         "....AA....BAAA....AA....",
         "...........AA..........."]),
    "love": (  # pink top with a large heart
        [(189, 57, 115), (230, 90, 148), (255, 131, 180), (255, 197, 222)],
        [(255, 255, 255), (213, 24, 90), (255, 180, 210)],
        ["................",
         "....BB..BB......",
         "...BAABBAAB.....",
         "...BAAAAAAB.....",
         "....BAAAAB......",
         ".....BAAB......."],
        ["........................",
         "........................",
         ".......BBB....BBB.......",
         "......BAAAB..BAAAB......",
         "......BAAAABBAAAAB......",
         "......BAAAAAAAAAAB......",
         ".......BAAAAAAAAB.......",
         "........BAAAAAAB........",
         ".........BAAAAB.........",
         "..........BAAB.........."]),
}
# The heart is centred on the ball.
DESIGNS["love"] = (DESIGNS["love"][0], DESIGNS["love"][1],
                   ["." + r[:-1] for r in DESIGNS["love"][2]], DESIGNS["love"][3])


def overlay(pix, art, top, first_row, x0=0, rows=None):
    for dy, line in enumerate(art):
        y = first_row + dy
        for x, ch in enumerate(line):
            if ch != "." and pix[x0 + x, y] in top:
                pix[x0 + x, y] = {"A": top.accent, "B": top.accent + 1, "C": top.accent + 2}[ch]


class Top(set):
    def __init__(self, indices, accent):
        super().__init__(indices)
        self.accent = accent


def main():
    poke = Image.open(BALLS / "poke.png")
    open_ball = Image.open(BALLS / "open.png")
    icon = Image.open(ICONS / "poke_ball.png")
    base_pal = poke.getpalette()[:48]
    icon_pal = icon.getpalette()[:48]
    for name, (shades, accents, battle, big) in DESIGNS.items():
        pal = list(base_pal)
        for i, c in enumerate(shades):
            pal[(1 + i) * 3:(2 + i) * 3] = c
        for i, c in enumerate(accents):
            pal[(9 + i) * 3:(10 + i) * 3] = c
        sheet = poke.copy()
        sheet.paste(open_ball, (0, 32))
        sheet.putpalette(pal)
        pix = sheet.load()
        top = Top({1, 2, 3, 4}, 9)
        overlay(pix, battle, top, 3)
        overlay(pix, battle[:4], top, 19)
        sheet.save(BALLS / f"{name}.png", bits=4)

        ipal = list(icon_pal)
        ramp = [shades[0], shades[1], shades[2], shades[2], shades[3]]  # indices 7-11
        for i, c in enumerate(ramp):
            ipal[(7 + i) * 3:(8 + i) * 3] = c
        for i, c in enumerate(accents):
            ipal[(12 + i) * 3:(13 + i) * 3] = c
        out = icon.copy()
        out.putpalette(ipal)
        overlay(out.load(), big, Top({7, 8, 9, 10, 11}, 12), 4)
        out.save(ICONS / f"{name}_ball.png", bits=4)
        with open(PALS / f"{name}_ball.pal", "w", newline="\r\n") as f:
            f.write("JASC-PAL\n0100\n16\n")
            for i in range(16):
                f.write("%d %d %d\n" % tuple(ipal[i * 3:i * 3 + 3]))


if __name__ == "__main__":
    main()
