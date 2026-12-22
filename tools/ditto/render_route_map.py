#!/usr/bin/env python3
"""Draw the whole-game overview: the three regions' overhead maps on one canvas, with the story
route (one colour per leg), gym order, region links and the main gates.

  python3 tools/ditto/render_world.py LittlerootTown build/ditto-world/hoenn.png --json build/ditto-world/hoenn.json
  python3 tools/ditto/render_world.py PalletTown     build/ditto-world/kanto.png --json build/ditto-world/kanto.json
  python3 tools/ditto/render_world.py NewBarkTown    build/ditto-world/johto.png --json build/ditto-world/johto.json
  python3 tools/ditto/render_route_map.py docs/ditto/overview/world_route.jpg

The route is the one in docs/ditto/route.md. Lines run from map to map, so they follow the roads
only roughly; cave and building stretches are straight hops. Edit LEGS, GYMS and GATES below when
the route changes.
"""
import json
import math
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

REPO = Path(__file__).resolve().parents[2]
SRC = REPO / "build/ditto-world"
FONT = "/System/Library/Fonts/Supplemental/Arial Bold.ttf"

LEG_COLOURS = {1: (255, 159, 28), 2: (231, 29, 54), 3: (199, 125, 255), 4: (255, 255, 255), 5: (255, 225, 77)}
LEG_NAMES = {
    1: "Leg 1  Hoenn: badges 1-5",
    2: "Leg 2  Kanto: badges 1-7 (+ Sevii 1-3)",
    3: "Leg 3  Johto: all 8 badges",
    4: "Leg 4  Kanto return: Viridian Gym, Indigo (+ Sevii 4-7)",
    5: "Leg 5  Hoenn return: badges 6-8, the league",
}
LEG_SHIFT = {1: (0, 0), 2: (0, 0), 3: (0, 0), 4: (9, 9), 5: (-9, -9)}

# (region, map) or (region, map, fx, fy): a point inside that map, as fractions of its size.
H, K, J = "hoenn", "kanto", "johto"
LEGS = {
    1: [(H, "LittlerootTown"), (H, "Route101"), (H, "OldaleTown"), (H, "Route102"), (H, "PetalburgCity"),
        (H, "Route104", .5, .75), (H, "Route104", .5, .2), (H, "RustboroCity"), (H, "Route104", .35, .3),
        (H, "Route105"), (H, "DewfordTown"), (H, "Route107"), (H, "Route108"), (H, "Route109"),
        (H, "SlateportCity"), (H, "Route110"), (H, "MauvilleCity"), (H, "Route111", .5, .75),
        (H, "Route111", .5, .15), (H, "Route113"), (H, "FallarborTown"), (H, "Route114"),
        (H, "Route115", .6, .1), (H, "RustboroCity", .7, .3), (H, "Route116"), (H, "VerdanturfTown"),
        (H, "Route117"), (H, "MauvilleCity", .4, .6), (H, "Route111", .35, .8), (H, "Route112"),
        (H, "LavaridgeTown"), (H, "Route112", .7, .8), (H, "Route111", .3, .9), (H, "Route117", .5, .7),
        (H, "VerdanturfTown", .5, .7), (H, "Route116", .5, .7), (H, "RustboroCity", .4, .8),
        (H, "Route104", .65, .5), (H, "PetalburgCity", .4, .4), (H, "Route104", .3, .85),
        (H, "Route105", .3, .6), (H, "Route106", .3, .5), (H, "Route135")],
    2: [(K, "Route21_TidalIsle"), (K, "Route21_North"), (K, "PalletTown"), (K, "Route1"), (K, "ViridianCity"),
        (K, "Route2"), (K, "PewterCity"), (K, "Route3"), (K, "Route4"), (K, "CeruleanCity"), (K, "Route24"),
        (K, "Route25"), (K, "Route24", .3, .6), (K, "CeruleanCity", .4, .7), (K, "Route5"),
        (K, "SaffronCity_Connection", .2, .1), (K, "Route6", .3, .5), (K, "VermilionCity"),
        (K, "Route6", .7, .5), (K, "SaffronCity_Connection", .85, .1), (K, "Route5", .8, .5),
        (K, "CeruleanCity", .8, .6), (K, "Route9"), (K, "Route10", .5, .2), (K, "Route10", .5, .85),
        (K, "LavenderTown"), (K, "Route8"), (K, "SaffronCity_Connection", .9, .6), (K, "Route7"),
        (K, "CeladonCity"), (K, "Route7", .5, .8), (K, "Route8", .5, .8), (K, "LavenderTown", .5, .8),
        (K, "Route12"), (K, "Route13"), (K, "Route14"), (K, "Route15"), (K, "FuchsiaCity"),
        (K, "Route18"), (K, "Route17"), (K, "Route16"), (K, "CeladonCity", .3, .7), (K, "Route7", .3, .3),
        (K, "SaffronCity_Connection"), (K, "Route7", .7, .3), (K, "CeladonCity", .15, .5),
        (K, "Route16", .6, .7), (K, "Route17", .7, .5), (K, "Route18", .5, .7), (K, "FuchsiaCity", .5, .8),
        (K, "Route19"), (K, "Route20"), (K, "CinnabarIsland")],
    3: [(K, "CinnabarIsland", .5, .3), (K, "Route21_South", .7, .5), (K, "Route21_North", .7, .5),
        (K, "PalletTown", .7, .5), (K, "Route1", .7, .5), (K, "ViridianCity", .3, .6), (K, "Route22", .5, .8),
        (J, "Route26", .5, .05), (J, "Route26"), (J, "Route27"), (J, "NewBarkTown"), (J, "Route29"),
        (J, "CherrygroveCity"), (J, "Route30"), (J, "Route31"), (J, "VioletCity"), (J, "Route32"),
        (J, "Route33"), (J, "AzaleaTown"), (J, "Route34", .5, .8), (J, "Route34", .5, .2),
        (J, "GoldenrodCity"), (J, "Route35"), (J, "Route36"), (J, "Route37"), (J, "EcruteakCity"),
        (J, "Route38"), (J, "Route39"), (J, "OlivineCity"), (J, "Route40"), (J, "Route41", .6, .5),
        (J, "CianwoodCity"), (J, "Route41", .7, .35), (J, "Route40", .6, .5), (J, "OlivineCity", .6, .4),
        (J, "Route39", .6, .5), (J, "Route38", .5, .7), (J, "EcruteakCity", .7, .7), (J, "Route42"),
        (J, "MahoganyTown"), (J, "Route43"), (J, "LakeOfRage"), (J, "Route43", .6, .5),
        (J, "MahoganyTown", .7, .6), (J, "Route44"), (J, "BlackthornCity")],
    4: [(J, "BlackthornCity", .5, .8), (J, "Route45"), (J, "Route46"), (J, "Route29", .5, .3),
        (J, "NewBarkTown", .5, .3), (J, "Route27", .5, .3), (J, "Route26", .3, .5), (J, "Route26", .3, .05),
        (K, "Route22", .4, .3), (K, "ViridianCity", .6, .3), (K, "Route22", .6, .25), (K, "Route23", .5, .9),
        (K, "Route23", .5, .2), (K, "IndigoPlateau_Exterior")],
    5: [(K, "IndigoPlateau_Exterior", .7, .5), (K, "Route23", .75, .5), (K, "Route22", .8, .5),
        (K, "ViridianCity", .45, .8), (K, "Route1", .3, .5), (K, "PalletTown", .3, .5),
        (K, "Route21_North", .3, .5), (K, "Route21_TidalIsle", .5, .7),
        (H, "Route135", .5, .3), (H, "Route106", .6, .3), (H, "Route105", .7, .5), (H, "Route104", .8, .8),
        (H, "PetalburgCity", .6, .7), (H, "Route102", .5, .7), (H, "OldaleTown", .5, .7), (H, "Route103"),
        (H, "Route110", .7, .2), (H, "MauvilleCity", .7, .4), (H, "Route118"), (H, "Route119", .5, .9),
        (H, "Route119", .5, .15), (H, "FortreeCity"), (H, "Route120"), (H, "Route121"), (H, "LilycoveCity"),
        (H, "Route124"), (H, "MossdeepCity"), (H, "Route125", .5, .8), (H, "Route127", .3, .3),
        (H, "Route126"), (H, "Route127", .5, .7), (H, "Route128"), (H, "EverGrandeCity")],
}

# region, map, fx, fy, badge number in that region, leader
GYMS = [
    (H, "RustboroCity", .5, .5, 1, "Roxanne"), (H, "DewfordTown", .5, .5, 2, "Brawly"),
    (H, "MauvilleCity", .5, .5, 3, "Wattson"), (H, "LavaridgeTown", .5, .5, 4, "Flannery"),
    (H, "PetalburgCity", .5, .5, 5, "Norman"), (H, "FortreeCity", .5, .5, 6, "Winona"),
    (H, "MossdeepCity", .5, .5, 7, "Tate & Liza"), (H, "Route126", .5, .5, 8, "Juan"),
    (K, "PewterCity", .5, .5, 1, "Brock"), (K, "CeruleanCity", .5, .5, 2, "Misty"),
    (K, "VermilionCity", .5, .5, 3, "Lt. Surge"), (K, "CeladonCity", .5, .5, 4, "Erika"),
    (K, "FuchsiaCity", .5, .5, 5, "Koga"), (K, "SaffronCity_Connection", .5, .5, 6, "Sabrina"),
    (K, "CinnabarIsland", .5, .5, 7, "Blaine"), (K, "ViridianCity", .5, .5, 8, "Giovanni"),
    (J, "VioletCity", .5, .5, 1, "Falkner"), (J, "AzaleaTown", .5, .5, 2, "Bugsy"),
    (J, "GoldenrodCity", .5, .5, 3, "Whitney"), (J, "EcruteakCity", .5, .5, 4, "Morty"),
    (J, "CianwoodCity", .5, .5, 5, "Chuck"), (J, "OlivineCity", .5, .5, 6, "Jasmine"),
    (J, "MahoganyTown", .5, .5, 7, "Pryce"), (J, "BlackthornCity", .5, .5, 8, "Clair"),
]

# Other places worth a name on the map.
PLACES = [
    (H, "LittlerootTown", .5, .5, "Littleroot (START)"), (H, "SlateportCity", .5, .5, "Slateport"),
    (H, "LilycoveCity", .5, .5, "Lilycove"), (H, "EverGrandeCity", .5, .5, "Hoenn League (FINALE)"),
    (H, "FallarborTown", .5, .5, "Fallarbor"), (H, "VerdanturfTown", .5, .5, "Verdanturf"),
    (K, "PalletTown", .5, .5, "Pallet (Oak, home)"), (K, "LavenderTown", .5, .5, "Lavender"),
    (K, "IndigoPlateau_Exterior", .5, .5, "Indigo League"),
    (J, "NewBarkTown", .5, .5, "New Bark (Elm)"), (J, "CherrygroveCity", .5, .5, "Cherrygrove"),
    (J, "LakeOfRage", .5, .5, "Lake of Rage"),
]

# region, map, fx, fy, label: gates and blockers.
GATES = [
    (H, "Route118", .65, .0, "Storm blocker: eastern Hoenn shut until leg 5 (Dig)"),
    (K, "Route21_South", .5, .55, "Rocket sea blockade (until Silph Co.)"),
    (K, "Route19", .5, .2, "Rocket sea blockade"),
    (K, "Route2", .9, .45, "Hikers at Diglett's Cave (until Surge)"),
    (K, "Route9", .1, .5, "Camper (until Surge)"),
    (K, "Route10", .7, .45, "Boats (until Koga)"),
    (K, "Route12", .5, .55, "Snorlax + nets"),
    (K, "Route16", .8, .9, "Snorlax"),
    (K, "VermilionCity", .25, .75, "Gym waits for S.S. Anne"),
    (K, "Route22", .1, .9, "League gate: 7 Kanto badges"),
    (K, "Route23", .5, .45, "Rock Climb cliff"),
    (J, "Route36", .9, .5, "Sudowoodo"),
    (J, "Route34", .5, .1, "Ilex Forest quest"),
    (J, "Route27", .1, .5, "Tohjo Falls (Waterfall to go east)"),
]


def font(size):
    return ImageFont.truetype(FONT, size)


def main():
    out = Path(sys.argv[1] if len(sys.argv) > 1 else REPO / "docs/ditto/overview/world_route.jpg")
    imgs = {r: Image.open(SRC / f"{r}.png") for r in (H, K, J)}
    rects = {r: json.loads((SRC / f"{r}.json").read_text()) for r in (H, K, J)}

    margin, gap, top = 220, 220, 330
    k_r22 = rects[K]["Route22"]
    j_r26 = rects[J]["Route26"]
    # Johto sits west of Kanto; the top of Route 26 (the League gate) lines up with Route 22.
    j_y = (k_r22[1] + k_r22[3] // 2) - j_r26[1]
    shift = max(0, -j_y)
    origin = {
        J: (margin, top + j_y + shift),
        K: (margin + imgs[J].width + gap, top + shift),
    }
    north_bottom = max(origin[J][1] + imgs[J].height, origin[K][1] + imgs[K].height)
    width = max(origin[K][0] + imgs[K].width, margin + imgs[H].width) + margin
    origin[H] = ((width - imgs[H].width) // 2, north_bottom + gap + 60)
    height = origin[H][1] + imgs[H].height + 460
    sea = (36, 72, 124)
    canvas = Image.new("RGB", (width, height), sea)
    for r in (H, K, J):
        canvas.paste(imgs[r], origin[r])
    d = ImageDraw.Draw(canvas, "RGBA")

    def pt(spec, leg=None):
        r, name = spec[0], spec[1]
        fx, fy = (spec[2], spec[3]) if len(spec) >= 4 and isinstance(spec[2], float) else (.5, .5)
        x, y, w, h = rects[r][name]
        sx, sy = LEG_SHIFT.get(leg, (0, 0))
        return origin[r][0] + x + w * fx + sx, origin[r][1] + y + h * fy + sy

    def text(xy, s, size=30, fill=(255, 255, 255), anchor="la", halo=(0, 0, 0)):
        f = font(size)
        d.text(xy, s, font=f, fill=fill, anchor=anchor, stroke_width=max(3, size // 8), stroke_fill=halo)

    def dashed(a, b, colour, width=8, dash=26):
        n = max(1, int(math.dist(a, b) // dash))
        for i in range(0, n, 2):
            p = (a[0] + (b[0] - a[0]) * i / n, a[1] + (b[1] - a[1]) * i / n)
            q = (a[0] + (b[0] - a[0]) * min(i + 1, n) / n, a[1] + (b[1] - a[1]) * min(i + 1, n) / n)
            d.line([p, q], fill=(0, 0, 0), width=width + 6)
            d.line([p, q], fill=colour, width=width)

    def arrow(a, b, colour):
        L = math.dist(a, b)
        if L < 70:
            return
        ux, uy = (b[0] - a[0]) / L, (b[1] - a[1]) / L
        mx, my = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2
        s = 15
        tip = (mx + ux * s, my + uy * s)
        l = (mx - ux * s - uy * s, my - uy * s + ux * s)
        rr = (mx - ux * s + uy * s, my - uy * s - ux * s)
        d.polygon([tip, l, rr], fill=colour, outline=(0, 0, 0))

    # Region titles.
    for r, title in ((J, "JOHTO"), (K, "KANTO"), (H, "HOENN")):
        text((origin[r][0], origin[r][1] - 70), title, 64)

    # Region links (dashed): sea link, League gate, railway.
    link = (120, 230, 255)
    a, b = pt((H, "Route135", .1, .5)), pt((K, "Route21_TidalIsle", .5, .9))
    via = [(origin[H][0] - 120, a[1]), (origin[H][0] - 120, north_bottom + gap // 2 + 30), (b[0], north_bottom + gap // 2 + 30)]
    chain = [a] + via + [b]
    for p, q in zip(chain, chain[1:]):
        dashed(p, q, link)
    text((via[1][0] + 30, via[1][1] - 52), "SEA LINK: Route 135 -> Tidal Hollow cave -> Route 21  (needs Surf + Norman's badge)", 30, link)
    a, b = pt((J, "Route26", .5, .0)), pt((K, "Route22", .0, .8))
    dashed(a, b, link)
    text(((a[0] + b[0]) / 2, a[1] - 62), "LEAGUE GATE", 28, link, "ma")
    rail = (255, 140, 200)
    stations = [pt((J, "GoldenrodCity", .2, .3)), pt((K, "SaffronCity_Connection", .5, .3)), pt((H, "MauvilleCity", .5, .2))]
    rail_y = north_bottom + gap // 2 - 40
    for p, q in ((stations[0], (stations[0][0], rail_y)), ((stations[0][0], rail_y), (stations[1][0], rail_y)),
                 (stations[1], (stations[1][0], rail_y)), ((stations[2][0], rail_y), stations[2])):
        dashed(p, q, rail, width=6, dash=16)
    text((stations[0][0] + 30, rail_y - 48), "RAILWAY: Goldenrod - Saffron - Mauville  (opens on leg 5, after Indigo)", 28, rail)

    # The route, one colour per leg.
    for leg in (1, 2, 3, 4, 5):
        colour = LEG_COLOURS[leg]
        pts = LEGS[leg]
        for s, t in zip(pts, pts[1:]):
            a, b = pt(s, leg), pt(t, leg)
            if s[0] != t[0]:
                continue  # the region links are drawn on their own
            d.line([a, b], fill=(0, 0, 0), width=13)
            d.line([a, b], fill=colour, width=7)
        for s, t in zip(pts, pts[1:]):
            if s[0] == t[0]:
                arrow(pt(s, leg), pt(t, leg), colour)

    # Gates.
    for g in GATES:
        x, y = pt(g)
        d.regular_polygon((x, y, 17), 4, rotation=45, fill=(0, 0, 0))
        d.regular_polygon((x, y, 12), 4, rotation=45, fill=(255, 70, 70))
        text((x + 22, y - 14), g[4], 22, (255, 210, 210))

    # Places and gyms.
    for p in PLACES:
        x, y = pt(p)
        d.ellipse([x - 9, y - 9, x + 9, y + 9], fill=(255, 255, 255), outline=(0, 0, 0), width=3)
        text((x + 16, y - 16), p[4], 26)
    for g in GYMS:
        x, y = pt(g)
        d.ellipse([x - 26, y - 26, x + 26, y + 26], fill=(20, 20, 20), outline=(255, 255, 255), width=4)
        d.text((x, y), str(g[4]), font=font(32), fill=(255, 255, 255), anchor="mm")
        label = g[1].replace("City", "").replace("Town", "").replace("Island", "").replace("_Connection", "")
        label = {"Route126": "Sootopolis"}.get(label, label)
        text((x + 32, y - 40), f"{label}", 28)
        text((x + 32, y - 8), g[5], 22, (220, 220, 220))

    # Title and legend.
    text((margin, 40), "PROJECT DITTO: the whole route", 84)
    text((margin, 150), "Overhead maps are the game's own tiles (Kanto: FireRed's, Johto: Crystal's placeholders). "
         "Lines follow the roads only roughly.", 30, (210, 225, 245))
    lx, ly = margin, height - 420
    for leg in (1, 2, 3, 4, 5):
        y = ly + (leg - 1) * 54
        d.line([(lx, y + 18), (lx + 120, y + 18)], fill=(0, 0, 0), width=15)
        d.line([(lx, y + 18), (lx + 120, y + 18)], fill=LEG_COLOURS[leg], width=9)
        text((lx + 145, y), LEG_NAMES[leg], 34)
    kx = lx + 1250
    d.ellipse([kx, ly - 4, kx + 52, ly + 48], fill=(20, 20, 20), outline=(255, 255, 255), width=4)
    d.text((kx + 26, ly + 22), "3", font=font(32), fill=(255, 255, 255), anchor="mm")
    text((kx + 75, ly), "Gym, numbered by badge within its region", 34)
    d.regular_polygon((kx + 26, ly + 80, 17), 4, rotation=45, fill=(0, 0, 0))
    d.regular_polygon((kx + 26, ly + 80, 12), 4, rotation=45, fill=(255, 70, 70))
    text((kx + 75, ly + 58), "Gate or blocker that enforces the order", 34)
    dashed((kx, ly + 136), (kx + 52, ly + 136), link)
    text((kx + 75, ly + 114), "Walkable link between regions", 34)
    dashed((kx, ly + 190), (kx + 52, ly + 190), rail, width=6, dash=16)
    text((kx + 75, ly + 168), "Railway loop (late game)", 34)
    text((kx, ly + 226), "Not on this map: caves and buildings, the Sevii Islands (not imported yet), Mt. Silver.", 28, (210, 225, 245))

    out.parent.mkdir(parents=True, exist_ok=True)
    if out.suffix.lower() in (".jpg", ".jpeg"):
        canvas.save(out, quality=86, optimize=True)
    else:
        canvas.save(out)
    print(out, canvas.size)


if __name__ == "__main__":
    main()
