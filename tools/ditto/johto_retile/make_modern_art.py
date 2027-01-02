#!/usr/bin/env python3
"""Art for the big modern interiors (Department Store, Radio Tower, Lighthouse, ship, port, station):
pieces Crystal needs that FireRed has no metatile for, cut from FireRed's own or drawn in its colours.
Most are for Crystal's walls, which are one cell high where FireRed's are two.

    python3 tools/ditto/johto_retile/make_modern_art.py     # writes art/modern_*.png and modern_*.inc
"""
import modern_lib as m
from modern_lib import Image, ImageDraw

DS = "DepartmentStore:"
OUT = (82, 82, 107)          # FireRed's outline
WHITE = (247, 255, 255)
GREY = (115, 123, 132)


def stairs(wall, tones, rail, rail2):
    """Stairs in a one-cell wall: a flight going up to the right, and one going down into the dark.
    tones: back, step, step's edge, outline, deep."""
    back, step, edge, out, deep = tones
    up = wall.copy()
    m.rect(up, (0, 0, 15, 15), back)
    m.line(up, [(0, 0), (15, 0)], out)
    m.line(up, [(0, 0), (0, 15)], out)
    m.line(up, [(15, 0), (15, 15)], out)
    for k in range(5):
        x, y = 1 + k * 3, 13 - k * 3
        m.rect(up, (x, y, 14, y + 2), step)
        m.line(up, [(x, y), (14, y)], WHITE)
        m.line(up, [(x, y + 1), (14, y + 1)], edge)
        m.line(up, [(x, y), (x, y + 2)], out)
    m.line(up, [(1, 10), (11, 0)], out)
    m.line(up, [(1, 9), (10, 0)], rail)
    m.line(up, [(1, 8), (9, 0)], rail)
    m.line(up, [(1, 7), (8, 0)], out)
    m.rect(up, (1, 8, 2, 15), rail2)
    down = wall.copy()
    m.rect(down, (0, 0, 15, 15), out)
    for k, c in enumerate((edge, step, back, deep)):
        x, y = 1 + k * 3, 6 + k * 3
        m.rect(down, (x, y, min(14, x + 13), min(15, y + 2)), c)
        m.line(down, [(x, y), (14, y)], c)
    m.line(down, [(1, 2), (14, 13)], rail)
    m.line(down, [(1, 3), (14, 14)], rail2)
    m.line(down, [(1, 1), (14, 12)], out)
    m.rect(down, (1, 4, 2, 15), rail2)
    for xy in ([(0, 0), (0, 15)], [(15, 0), (15, 15)], [(0, 0), (15, 0)]):
        m.line(down, xy, WHITE)
    return up, down


def counter_set(s, floor, top, shine, edge, front, out, name="c"):
    """A counter one cell wide in every shape: 'c_<sides it goes on to>'."""
    for mask in range(16):
        sides = [d for n, d in enumerate("nesw") if mask >> n & 1]
        im = floor.copy()
        x0, x1 = (0 if "w" in sides else 2), (15 if "e" in sides else 13)
        y0, y1 = (0 if "n" in sides else 1), (15 if "s" in sides else 10)
        m.rect(im, (x0, y0, x1, y1), top)
        if "s" not in sides:                                  # its face
            m.rect(im, (x0, 11, x1, 14), front)
            m.line(im, [(x0, 11), (x1, 11)], edge)
            m.line(im, [(x0, 15), (x1, 15)], out)
        if "n" not in sides:
            m.line(im, [(x0, y0 - 1), (x1, y0 - 1)], out)
            m.line(im, [(x0, y0), (x1, y0)], shine)
        bottom = 15 if "s" in sides else 15
        if "w" not in sides:
            m.line(im, [(x0 - 1, max(0, y0 - 1)), (x0 - 1, bottom)], out)
            m.line(im, [(x0, y0), (x0, y1)], shine)
        if "e" not in sides:
            m.line(im, [(x1 + 1, max(0, y0 - 1)), (x1 + 1, bottom)], out)
            m.line(im, [(x1, y0), (x1, y1)], edge)
        s.add(f"{name}_{''.join(sides) or 'o'}", im)


def dept():
    s = m.Sheet("modern_dept", "d")
    lav, lav2, mauve = (214, 206, 231), (206, 173, 222), (156, 140, 173)
    gold, brown, orange = (140, 123, 82), (206, 115, 74), (239, 173, 82)
    # the wall: white cap over the lavender pattern; the row below (2B6) carries its skirting
    wall = m.pic(DS + "2AE")
    m.rect(wall, (0, 0, 15, 5), WHITE)
    m.line(wall, [(0, 0), (15, 0)], OUT)
    m.line(wall, [(0, 5), (15, 5)], (231, 231, 239))
    s.add("wall", wall)
    # the ends of the wall at the map's sides
    # the elevator's door, one cell wide
    door = wall.copy()
    m.box(door, (1, 0, 14, 16), gold, OUT)
    m.rect(door, (2, 1, 13, 2), (123, 123, 123))
    for x in (4, 7, 10):
        m.rect(door, (x, 1, x + 1, 2), (132, 189, 57))
    m.line(door, [(1, 3), (14, 3)], OUT)
    m.rect(door, (3, 4, 12, 15), orange)
    m.line(door, [(7, 4), (7, 15)], brown)
    m.line(door, [(8, 4), (8, 15)], OUT)
    for x in (3, 9):
        m.line(door, [(x, 4), (x, 15)], WHITE if x == 3 else brown)
        m.rect(door, (x + 1, 6, x + 1, 13), brown)
    m.line(door, [(2, 4), (2, 15)], OUT)
    m.line(door, [(13, 4), (13, 15)], OUT)
    s.add("lift", door)
    button = wall.copy()
    m.box(button, (4, 6, 11, 15), lav, OUT)
    m.line(button, [(5, 7), (10, 7)], WHITE)
    m.box(button, (6, 8, 9, 10), orange, OUT)
    m.box(button, (6, 11, 9, 13), WHITE, OUT)
    s.add("button", button)
    sign = wall.copy()
    m.box(sign, (2, 3, 13, 13), gold, OUT)
    m.rect(sign, (3, 4, 12, 12), WHITE)
    for y, c in ((5, brown), (7, GREY), (9, GREY), (11, GREY)):
        m.line(sign, [(4, y), (6, y)], c)
        m.line(sign, [(8, y), (11, y)], c)
    s.add("sign", sign)
    poster = wall.copy()
    m.box(poster, (2, 3, 13, 14), WHITE, OUT)
    ball = m.pic(DS + "2CF").crop((2, 1, 14, 11))
    poster.paste(ball.crop((0, 0, 10, 8)), (3, 4))
    m.line(poster, [(4, 12), (11, 12)], brown)
    s.add("poster", poster)
    window = wall.copy()
    m.box(window, (1, 3, 14, 13), (189, 231, 255), OUT)
    m.line(window, [(1, 2), (14, 2)], WHITE)
    m.rect(window, (2, 9, 13, 12), (140, 181, 222))
    m.line(window, [(8, 4), (8, 12)], OUT)
    m.line(window, [(4, 6), (6, 4)], (255, 255, 255))
    m.line(window, [(10, 8), (12, 6)], (255, 255, 255))
    m.line(window, [(1, 14), (14, 14)], GREY)
    s.add("window", window)
    # stairs through the wall
    up, down = stairs(wall, (mauve, lav2, lav, OUT, GREY), orange, brown)
    s.add("up", up)
    s.add("down", down)
    # the floor's number on the mat in front of the elevator
    for floor in "123456":
        mat = m.pic(DS + "2B6")
        m.box(mat, (1, 4, 14, 14), brown, OUT)
        m.line(mat, [(2, 5), (13, 5)], orange)
        m.text(mat, 3, 6, floor, WHITE)
        m.text(mat, 9, 6, "F", WHITE)
        s.add("f" + floor, mat)
    # a red runner into the counter of 5F
    red, pale, deep = (222, 82, 57), (255, 132, 115), (165, 57, 57)
    red2 = m.pic(DS + "2AB")
    red = max(m.colours(red2.crop((4, 6, 12, 14))), key=lambda c: red2.get_flattened_data().count(c + (255,)))
    floor = m.pic(DS + "2C0")
    for j in range(2):
        for i in range(2):
            c = floor.copy()
            x0, x1 = (2, 15) if i == 0 else (0, 13)
            m.rect(c, (x0, 0, x1, 15), red)
            edge = x0 if i == 0 else x1
            m.line(c, [(edge, 0), (edge, 15)], GREY)
            m.line(c, [(edge + (2 if i == 0 else -2), 0), (edge + (2 if i == 0 else -2), 15)], WHITE)
            if j == 0:
                m.line(c, [(x0, 0), (x1, 0)], GREY)
                m.line(c, [(x0 + (2 if i == 0 else 0), 2), (x1 - (2 if i else 0), 2)], WHITE)
            s.add(f"runner{i}{j}", c)
    # the roof: a skylight four wide, planters, binoculars on the railing
    sky = m.cell()
    big = Image.new("RGBA", (64, 32))
    roof = m.pic(DS + "2B8")
    for i in range(4):
        for j in range(2):
            big.paste(roof, (i * 16, j * 16))
    frame, pane, pane2 = (214, 206, 231), (90, 132, 239), (123, 165, 255)
    m.box(big, (1, 1, 62, 30), frame, OUT)
    m.line(big, [(2, 2), (61, 2)], WHITE)
    m.rect(big, (2, 27, 61, 29), (156, 140, 173))
    m.line(big, [(1, 31), (62, 31)], GREY)
    for i in range(4):
        x = 3 + i * 15
        m.box(big, (x, 4, x + 12, 24), pane, OUT)
        m.rect(big, (x + 1, 18, x + 11, 23), pane2)
        m.line(big, [(x + 2, 14), (x + 10, 6)], WHITE)
        m.line(big, [(x + 4, 16), (x + 11, 9)], (189, 231, 255))
    s.add("skylight", big)
    leaf, leaf2 = (107, 198, 107), (165, 255, 181)
    plant = Image.new("RGBA", (32, 16))
    for i in (0, 1):
        plant.paste(roof, (i * 16, 0))
    m.box(plant, (1, 8, 30, 15), brown, OUT)
    m.line(plant, [(2, 9), (29, 9)], orange)
    m.line(plant, [(2, 13), (29, 13)], gold)
    for x in (2, 9, 16, 23):
        d = ImageDraw.Draw(plant)
        d.ellipse([x, 1, x + 7, 9], fill=leaf, outline=OUT)
        d.point([(x + 2, 3), (x + 3, 3), (x + 2, 4), (x + 5, 5)], fill=leaf2)
    s.add("planter", plant)
    rail = m.pic(DS + "359")
    binoc = m.over(rail)
    m.box(binoc, (2, 2, 11, 7), lav, OUT)
    m.rect(binoc, (2, 3, 3, 6), OUT)
    m.line(binoc, [(4, 3), (10, 3)], WHITE)
    m.box(binoc, (9, 3, 13, 6), GREY, OUT)
    m.rect(binoc, (6, 8, 8, 13), GREY)
    m.line(binoc, [(6, 8), (6, 13)], OUT)
    m.box(binoc, (4, 13, 10, 15), lav, OUT)
    s.add("binoc", binoc)
    # the elevator car, one row of Celadon's two: the floor lights over the handrail
    car = m.join(m.pic("SilphCo:2F0"), m.pic("SilphCo:2F8"))
    m.line(car, [(0, 0), (15, 0)], OUT)
    s.add("car", car)
    panel = m.join(m.pic("SilphCo:2F0"), m.pic("SilphCo:2F8"))
    m.box(panel, (4, 2, 11, 13), lav, OUT)
    m.rect(panel, (6, 4, 9, 6), orange)
    m.rect(panel, (6, 8, 9, 10), WHITE)
    s.add("carbutton", panel)
    s.save()


def bookshelf(wall, floor, wood, dark, out, books):
    """A bookshelf two high: its top on the wall, its foot on the floor."""
    top, foot = wall.copy(), floor.copy()
    for im, y0, y1 in ((top, 2, 15), (foot, 0, 13)):
        m.rect(im, (1, y0, 14, y1), wood)
        m.line(im, [(0, y0), (0, y1)], out)
        m.line(im, [(15, y0), (15, y1)], out)
    m.line(top, [(1, 1), (14, 1)], out)
    m.line(top, [(1, 2), (14, 2)], WHITE)
    m.line(foot, [(1, 14), (14, 14)], out)
    m.line(foot, [(2, 15), (15, 15)], dark)
    for im, shelves in ((top, (4, 10)), (foot, (0, 6))):
        for n, y in enumerate(shelves):
            m.rect(im, (2, y, 13, y + 4), out)
            x = 2
            k = n
            while x < 13:
                c = books[(k * 5 + x) % len(books)]
                m.rect(im, (x, y + 1 + (k % 3 == 0), x + 1, y + 4), c)
                x += 2 + (k % 4 == 3)
                k += 1
            m.line(im, [(2, y + 5), (13, y + 5)], dark)
    return top, foot


def radio():
    s = m.Sheet("modern_radio", "r")
    wall = m.join(m.pic("SilphCo:330"), m.pic("SilphCo:338"))
    floor, wood = m.pic("SilphCo:334"), m.pic("B:001")
    cream, purple, pink, grey = (214, 214, 181), (181, 115, 165), (239, 181, 222), (123, 123, 123)
    yellow, khaki, silver = (247, 239, 148), (181, 181, 165), (198, 189, 214)
    blue, sky, pale = (99, 156, 239), (156, 206, 247), (231, 239, 247)
    orange, red = (231, 140, 99), (189, 99, 74)
    s.add("wall", wall)
    sign = wall.copy()
    m.box(sign, (2, 3, 13, 13), khaki, OUT)
    m.rect(sign, (3, 4, 12, 12), (255, 255, 255))
    for y, c in ((5, purple), (7, grey), (9, grey), (11, grey)):
        m.line(sign, [(4, y), (6, y)], c)
        m.line(sign, [(8, y), (11, y)], c)
    s.add("sign", sign)
    up, down = stairs(wall, (grey, silver, pale, OUT, khaki), (255, 206, 90), orange)
    s.add("up", up)
    s.add("down", down)
    # a pot plant against the wall
    leaves = m.differs(m.pic("SilphCo:34D"), floor)
    pot = m.differs(m.pic("SilphCo:355"), floor)
    s.add("planttop", m.over(wall, leaves))
    s.add("plantfoot", m.over(floor, pot))
    s.add("plantfoot_wood", m.over(wood, pot))
    # the bookshelves
    top, foot = bookshelf(wall, floor, khaki, grey, OUT, [orange, blue, (107, 198, 107), purple, yellow, red, sky])
    s.add("shelftop", top)
    s.add("shelffoot", foot)
    # the counter: yellow, as Silph Co.'s
    counter_set(s, floor, yellow, (255, 255, 255), khaki, grey, OUT)
    # things that lie on a counter or a desk
    paper = m.cell()
    m.box(paper, (4, 2, 11, 9), (255, 255, 255), grey)
    for y in (4, 6):
        m.line(paper, [(5, y), (10, y)], khaki)
    s.add("paper", paper)
    screen = m.cell()
    m.box(screen, (3, 0, 12, 8), silver, OUT)
    m.rect(screen, (4, 1, 11, 6), blue)
    m.line(screen, [(5, 3), (7, 1)], pale)
    m.line(screen, [(5, 9), (10, 9)], OUT)
    m.line(screen, [(4, 10), (11, 10)], grey)
    s.add("screen", screen)
    # the round seat, on either floor
    seat = m.differs(m.pic("SilphCo:312"), floor)
    s.add("stool", m.over(floor, seat))
    s.add("stool_wood", m.over(wood, seat))
    mic = m.cell()
    m.box(mic, (6, 1, 10, 6), silver, OUT)
    m.line(mic, [(7, 3), (9, 3)], OUT)
    m.line(mic, [(8, 7), (8, 11)], OUT)
    m.line(mic, [(6, 12), (10, 12)], OUT)
    s.add("mic", mic)
    # the void between the halves of a floor, with the wall's white edge toward the floor
    black = m.cell((0, 0, 0))
    for name, edges in (("void", ""), ("void_w", "w"), ("void_e", "e"), ("void_n", "n"), ("void_s", "s"),
                        ("void_we", "we"), ("void_ws", "ws"), ("void_es", "es"), ("void_wn", "wn"), ("void_en", "en")):
        im = black.copy()
        for d in edges:
            strip = {"w": (0, 0, 6, 15), "e": (9, 0, 15, 15), "n": (0, 0, 15, 6), "s": (0, 9, 15, 15)}[d]
            m.rect(im, strip, (255, 255, 255))
        for d in edges:
            m.line(im, {"w": [(7, 0), (7, 15)], "e": [(8, 0), (8, 15)], "n": [(0, 7), (15, 7)],
                        "s": [(0, 8), (15, 8)]}[d], khaki)
            m.line(im, {"w": [(0, 0), (0, 15)], "e": [(15, 0), (15, 15)], "n": [(0, 0), (15, 0)],
                        "s": [(0, 15), (15, 15)]}[d], OUT)
        s.add(name, im)
    # the card-key shutter of 3F: a barred gate seen from the side, its slot on a post
    def bars(im, y0, y1):
        m.rect(im, (4, y0, 11, y1), silver)
        m.line(im, [(3, y0), (3, y1)], OUT)
        m.line(im, [(12, y0), (12, y1)], OUT)
        m.line(im, [(5, y0), (5, y1)], (255, 255, 255))
        for y in range(y0 + 1, y1, 4):
            m.line(im, [(4, y), (11, y)], grey)
            m.line(im, [(4, y + 1), (11, y + 1)], pale)
    gate_top = wall.copy()
    bars(gate_top, 4, 15)
    m.box(gate_top, (2, 0, 13, 4), khaki, OUT)
    s.add("gatetop", gate_top)
    gate = floor.copy()
    bars(gate, 0, 15)
    s.add("gate", gate)
    gate_end = floor.copy()
    bars(gate_end, 0, 12)
    m.box(gate_end, (2, 12, 13, 15), khaki, OUT)
    s.add("gateend", gate_end)
    slot = wall.copy()
    m.box(slot, (3, 3, 12, 15), silver, OUT)
    m.line(slot, [(4, 4), (11, 4)], (255, 255, 255))
    m.box(slot, (5, 6, 10, 9), blue, OUT)
    m.line(slot, [(5, 12), (10, 12)], OUT)
    m.line(slot, [(5, 13), (10, 13)], (255, 206, 90))
    s.add("slot", slot)
    slot_foot = floor.copy()
    m.box(slot_foot, (3, 0, 12, 7), silver, OUT)
    m.line(slot_foot, [(4, 8), (13, 8)], (107, 156, 165))
    s.add("slotfoot", slot_foot)
    # the studio: a window two high, the desk with its microphones, a console, speakers, the partition
    wt = wall.copy()
    m.box(wt, (0, 2, 15, 16), silver, OUT)
    m.rect(wt, (2, 4, 13, 15), blue)
    m.line(wt, [(3, 12), (11, 4)], pale)
    m.line(wt, [(7, 13), (13, 7)], sky)
    s.add("wintop", wt)
    wf = floor.copy()
    m.box(wf, (0, -1, 15, 13), silver, OUT)
    m.rect(wf, (2, 0, 13, 9), blue)
    m.rect(wf, (2, 7, 13, 9), sky)
    m.line(wf, [(2, 11), (13, 11)], khaki)
    m.line(wf, [(1, 14), (15, 14)], grey)
    s.add("winfoot", wf)
    console = wf.copy()
    m.box(console, (2, 3, 13, 14), khaki, OUT)
    m.rect(console, (3, 4, 12, 6), OUT)
    for x in (4, 7, 10):
        m.line(console, [(x, 5), (x + 1, 5)], (132, 255, 165))
        m.line(console, [(x, 8), (x, 12)], grey)
        m.dot(console, x, 9 + x % 3, (255, 255, 255))
        m.dot(console, x + 1, 9 + x % 3, (255, 255, 255))
    s.add("console", console)
    speaker = wf.copy()
    m.box(speaker, (4, 2, 11, 14), OUT, OUT)
    m.box(speaker, (5, 3, 10, 7), grey, OUT)
    m.box(speaker, (5, 9, 10, 12), grey, OUT)
    m.line(speaker, [(6, 4), (7, 4)], khaki)
    m.line(speaker, [(6, 10), (7, 10)], khaki)
    s.add("speaker", speaker)
    for name, left, upper in (("tl", True, True), ("tr", False, True), ("bl", True, False), ("br", False, False)):
        im = wood.copy()
        x0, x1 = (2, 15) if left else (0, 13)
        y0, y1 = (1, 15) if upper else (0, 8)
        m.rect(im, (x0, y0, x1, y1), silver)
        outer = x0 if left else x1
        m.line(im, [(outer, y0), (outer, y1)], OUT)
        m.line(im, [(outer + (1 if left else -1), y0), (outer + (1 if left else -1), y1)], (255, 255, 255))
        if upper:
            m.line(im, [(x0, y0), (x1, y0)], OUT)
            m.line(im, [(x0, y0 + 1), (x1, y0 + 1)], (255, 255, 255))
        else:
            m.rect(im, (x0, 9, x1, 11), grey)
            m.line(im, [(x0, 12), (x1, 12)], OUT)
            m.rect(im, (x0 + 2, 13, x0 + 3, 15), OUT)
            m.rect(im, (x1 - 3, 13, x1 - 2, 15), OUT)
        s.add("table_" + name, im)
    shadow = wood.copy()
    m.rect(shadow, (0, 0, 15, 2), (132, 115, 16))
    s.add("tableshade", shadow)
    for name, base in (("post", floor), ("post_wood", wood)):
        im = base.copy()
        m.rect(im, (5, 0, 10, 15), silver)
        m.line(im, [(4, 0), (4, 15)], OUT)
        m.line(im, [(11, 0), (11, 15)], OUT)
        m.line(im, [(6, 0), (6, 15)], (255, 255, 255))
        m.line(im, [(12, 0), (12, 15)], grey)
        s.add(name, im)
    end = wood.copy()
    m.rect(end, (5, 0, 10, 11), silver)
    m.line(end, [(4, 0), (4, 12)], OUT)
    m.line(end, [(11, 0), (11, 12)], OUT)
    m.line(end, [(6, 0), (6, 11)], (255, 255, 255))
    m.box(end, (4, 11, 11, 14), khaki, OUT)
    s.add("postend", end)
    # a computer two high against the wall
    pct = wall.copy()
    m.box(pct, (2, 3, 13, 16), silver, OUT)
    m.line(pct, [(3, 4), (12, 4)], (255, 255, 255))
    m.box(pct, (4, 6, 11, 13), blue, OUT)
    m.line(pct, [(5, 10), (8, 7)], pale)
    m.dot(pct, 11, 15, (107, 198, 107))
    s.add("pctop", pct)
    pcf = floor.copy()
    m.box(pcf, (2, -1, 13, 4), silver, OUT)
    m.box(pcf, (1, 5, 14, 11), (255, 255, 255), OUT)
    for x in range(3, 13, 2):
        m.dot(pcf, x, 7, grey)
        m.dot(pcf, x + 1, 9, grey)
    m.box(pcf, (2, 12, 13, 14), khaki, OUT)
    s.add("pcfoot", pcf)
    s.save()


def cap_names():
    """Every way a block of wall can lie among other blocks: sides N E S W that go on, and the inner
    corners (both sides go on, the diagonal does not)."""
    names = []
    for sides in range(16):
        have = [d for n, d in enumerate("nesw") if sides >> n & 1]
        corners = [d for d in ("ne", "es", "sw", "wn") if d[0] in have and d[1] in have]
        for mask in range(1 << len(corners)):
            cut = [d for n, d in enumerate(corners) if mask >> n & 1]
            names.append(("".join(have) or "o") + ("_" + "_".join(cut) if cut else ""))
    return names


def cap(name, fill, rim, shade, out, width=5):
    """The top of a wall: a white rim on every side that looks down on something."""
    parts = name.split("_")
    have = "" if parts[0] == "o" else parts[0]
    im = m.cell(fill)
    strips = {"n": (0, 0, 15, width - 1), "s": (0, 16 - width, 15, 15), "w": (0, 0, width - 1, 15),
              "e": (16 - width, 0, 15, 15)}
    for d in "nesw":
        if d not in have:
            m.rect(im, strips[d], rim)
    inner = {"n": width, "s": 15 - width, "w": width, "e": 15 - width}
    a = lambda d: 0 if d in have else width
    for d in "nesw":
        if d in have:
            continue
        x0, x1 = a("w"), 15 - a("e")
        y0, y1 = a("n"), 15 - a("s")
        if d == "n":
            m.line(im, [(x0, width), (x1, width)], shade)
            m.line(im, [(0, 0), (15, 0)], out)
        if d == "s":
            m.line(im, [(x0, 15 - width), (x1, 15 - width)], shade)
            m.line(im, [(0, 15), (15, 15)], out)
        if d == "w":
            m.line(im, [(width, y0), (width, y1)], shade)
            m.line(im, [(0, 0), (0, 15)], out)
        if d == "e":
            m.line(im, [(15 - width, y0), (15 - width, y1)], shade)
            m.line(im, [(15, 0), (15, 15)], out)
    for corner in parts[1:]:
        x = 16 - width if "e" in corner else 0
        y = 16 - width if "s" in corner else 0
        m.rect(im, (x, y, x + width - 1, y + width - 1), rim)
        m.line(im, [(x if "e" in corner else x + width, y), (x if "e" in corner else x + width, y + width - 1)], shade)
        m.line(im, [(x, y if "s" in corner else y + width), (x + width - 1, y if "s" in corner else y + width)], shade)
        m.dot(im, 15 if "e" in corner else 0, 15 if "s" in corner else 0, out)
    return im


def holes(s, floor, dark, deep, edge, lip):
    """A hole in the floor, and stairs in the floor going up and down."""
    hole = floor.copy()
    m.box(hole, (1, 2, 14, 13), deep, dark)
    m.line(hole, [(2, 3), (13, 3)], edge)
    m.line(hole, [(2, 4), (13, 4)], edge)
    m.line(hole, [(2, 5), (13, 5)], dark)
    m.line(hole, [(2, 14), (13, 14)], lip)
    for x, y in ((3, 13), (9, 13), (12, 2), (5, 2)):
        m.dot(hole, x, y, deep)
    s.add("hole", hole)


def floor_stairs(floor, tones, rail, rail2):
    """Stairs in the middle of a floor: a flight going up, and a well going down. tones: light to deep."""
    white, mist, mid, dark, deep = tones
    up = floor.copy()
    for k in range(5):
        y = 13 - 3 * k
        x = 1 + k
        m.rect(up, (x, y - 1, 13, y + 2), white)
        m.line(up, [(x, y + 1), (13, y + 1)], mist)
        m.line(up, [(x, y + 2), (13, y + 2)], deep)
        m.line(up, [(x - 1, y), (x - 1, y + 2)], OUT)
    m.line(up, [(5, 0), (13, 0)], OUT)
    m.rect(up, (13, 0, 15, 15), rail)
    m.line(up, [(12, 0), (12, 15)], OUT)
    m.line(up, [(15, 0), (15, 15)], OUT)
    m.line(up, [(14, 1), (14, 14)], rail2)
    down = floor.copy()
    m.box(down, (1, 0, 14, 15), (57, 57, 82), OUT)
    for k, c in enumerate((white, mist, mid, dark, deep)):
        y = 12 - 3 * k
        m.rect(down, (2, y, 13 - k, y + 2), c)
        m.line(down, [(2, y + 2), (13 - k, y + 2)], OUT)
    m.rect(down, (0, 0, 1, 15), rail)
    m.line(down, [(0, 0), (0, 15)], rail2)
    return up, down


def light():
    s = m.Sheet("modern_light", "l")
    white, pale, mist = (255, 255, 255), (222, 231, 239), (189, 214, 231)
    mid, dark, deep = (156, 181, 206), (123, 156, 181), (90, 123, 156)
    sky, sky2 = (140, 189, 247), (173, 214, 255)
    red, orange = (231, 99, 49), (255, 140, 74)
    floor = m.pic("TrainerTower:281")
    for name in cap_names():
        s.add("t_" + name, cap(name, mid, white, mist, OUT))
    # the face of a wall: plaster over a blue skirting; its ends where the wall stops
    def face(left, right):
        im = m.cell(white)
        m.line(im, [(0, 0), (15, 0)], OUT)
        m.rect(im, (0, 1, 15, 3), pale)
        m.line(im, [(0, 4), (15, 4)], mist)
        m.rect(im, (0, 10, 15, 13), dark)
        m.line(im, [(0, 10), (15, 10)], mid)
        m.line(im, [(0, 9), (15, 9)], mist)
        m.line(im, [(0, 14), (15, 14)], deep)
        m.line(im, [(0, 15), (15, 15)], OUT)
        for x, end, d in ((0, left, 1), (15, right, -1)):
            if end:
                m.line(im, [(x, 0), (x, 15)], OUT)
                m.line(im, [(x + d, 1), (x + d, 14)], mist)
        return im
    for name, left, right in (("", False, False), ("w", True, False), ("e", False, True), ("we", True, True)):
        s.add("face" + ("_" + name if name else ""), face(left, right))
        win = face(left, right)
        d = ImageDraw.Draw(win)
        d.polygon([(3, 12), (3, 5), (6, 2), (9, 2), (12, 5), (12, 12)], fill=sky, outline=OUT)
        m.line(win, [(4, 11), (11, 11)], deep)
        m.line(win, [(5, 8), (9, 4)], white)
        m.line(win, [(7, 10), (10, 7)], sky2)
        m.line(win, [(8, 2), (8, 11)], white)
        m.line(win, [(3, 13), (12, 13)], white)
        s.add("window" + ("_" + name if name else ""), win)
    # the shaft: darkness, with the edge of the floor above it
    void = m.cell((57, 57, 82))
    s.add("void", void)
    lipped = void.copy()
    m.rect(lipped, (0, 0, 15, 2), mid)
    m.line(lipped, [(0, 3), (15, 3)], deep)
    m.line(lipped, [(0, 4), (15, 4)], OUT)
    s.add("void_lip", lipped)
    # stairs on the floor: up a flight with a rail, or down a well
    up, down = floor_stairs(floor, (white, mist, mid, dark, deep), orange, red)
    s.add("up", up)
    s.add("down", down)
    holes(s, floor, OUT, (57, 57, 82), deep, white)
    door = floor.copy()
    m.box(door, (0, 3, 15, 13), red, OUT)
    m.line(door, [(1, 4), (14, 4)], orange)
    m.line(door, [(1, 12), (14, 12)], orange)
    s.add("mat", door)
    # the lamp room: a red carpet, the lamp's brass-bound glass, a bed and a table
    carpet = m.cell(orange)
    for y in range(0, 16, 4):
        for x in range((y // 4 % 2) * 4, 16, 8):
            m.rect(carpet, (x + 1, y + 1, x + 2, y + 2), red)
    s.add("carpet", carpet)
    bed = m.cell()
    big = Image.new("RGBA", (16, 32))
    big.paste(carpet, (0, 0)), big.paste(carpet, (0, 16))
    m.box(big, (1, 2, 14, 30), dark, OUT)
    m.rect(big, (3, 4, 12, 10), white)
    m.line(big, [(3, 10), (12, 10)], mist)
    m.rect(big, (2, 12, 13, 27), sky)
    m.line(big, [(2, 12), (13, 12)], white)
    m.line(big, [(2, 13), (13, 13)], sky2)
    m.line(big, [(2, 27), (13, 27)], deep)
    m.line(big, [(1, 31), (14, 31)], OUT)
    s.add("bed", big)
    # the table beside it, with its cloth
    big = Image.new("RGBA", (32, 48))
    for i in range(2):
        for j in range(3):
            big.paste(carpet, (i * 16, j * 16))
    m.box(big, (1, 2, 30, 38), sky, OUT)
    m.box(big, (3, 4, 28, 36), sky, deep)
    m.line(big, [(2, 3), (29, 3)], white)
    m.rect(big, (1, 39, 30, 43), dark)
    m.line(big, [(1, 43), (30, 43)], OUT)
    m.rect(big, (3, 44, 5, 47), OUT)
    m.rect(big, (26, 44, 28, 47), OUT)
    d = ImageDraw.Draw(big)
    d.ellipse([8, 10, 15, 17], fill=white, outline=OUT)
    m.line(big, [(9, 13), (14, 13)], deep)
    d.rectangle([17, 20, 25, 29], fill=white, outline=OUT)
    for y in (23, 26):
        m.line(big, [(19, y), (23, y)], mid)
    d.ellipse([7, 23, 12, 28], fill=orange, outline=OUT)
    s.add("table", big)
    stool = carpet.copy()
    m.box(stool, (4, 4, 11, 10), red, OUT)
    m.line(stool, [(5, 5), (10, 5)], orange)
    m.rect(stool, (5, 11, 6, 13), OUT)
    m.rect(stool, (9, 11, 10, 13), OUT)
    s.add("stool", stool)
    s.save()


def cellar():
    s = m.Sheet("modern_cellar", "k")
    white, light_, grey, mid, dark = (206, 214, 214), (181, 189, 189), (148, 156, 156), (123, 123, 132), (107, 115, 115)
    floor = m.pic("IslandHarbor:281")
    for name in cap_names():
        s.add("t_" + name, cap(name, mid, white, grey, OUT, width=4))

    def face(left, right):
        im = m.cell(grey)
        m.rect(im, (0, 0, 15, 3), white)
        m.line(im, [(0, 0), (15, 0)], OUT)
        m.line(im, [(0, 4), (15, 4)], OUT)
        for y, off in ((5, 0), (9, 8), (13, 0)):
            m.line(im, [(0, y + 3), (15, y + 3)] if y < 12 else [(0, 14), (15, 14)], dark)
            for x in (off % 16, (off + 16) % 16):
                m.line(im, [(x, y), (x, min(14, y + 3))], dark)
                m.line(im, [(x + 1, y), (x + 1, min(14, y + 2))], light_)
        m.line(im, [(0, 15), (15, 15)], OUT)
        for x, end in ((0, left), (15, right)):
            if end:
                m.line(im, [(x, 0), (x, 15)], OUT)
        return im
    for name, left, right in (("", False, False), ("w", True, False), ("e", False, True), ("we", True, True)):
        s.add("face" + ("_" + name if name else ""), face(left, right))
    s.add("void", m.cell((0, 0, 0)))
    # a wooden crate, one cell
    tan, wood, brown, rust = (214, 198, 132), (173, 148, 74), (132, 99, 41), (82, 82, 107)
    crate = floor.copy()
    m.box(crate, (1, 0, 14, 5), tan, OUT)
    m.line(crate, [(2, 3), (13, 3)], wood)
    m.box(crate, (1, 5, 14, 15), wood, OUT)
    m.box(crate, (3, 7, 12, 13), brown, brown)
    m.line(crate, [(3, 7), (12, 13)], tan)
    m.line(crate, [(4, 7), (12, 12)], wood)
    m.line(crate, [(12, 7), (3, 13)], tan)
    m.line(crate, [(11, 7), (3, 12)], wood)
    s.add("crate", crate)
    # the elevator's doors, two cells wide in the wall
    big = Image.new("RGBA", (32, 16))
    m.box(big, (0, 0, 31, 15), (82, 82, 107), OUT)
    m.rect(big, (1, 1, 30, 2), (132, 189, 57))
    m.rect(big, (2, 4, 29, 15), (206, 115, 74))
    m.rect(big, (3, 5, 28, 15), (239, 173, 82))
    m.line(big, [(15, 5), (15, 15)], (82, 82, 107))
    m.line(big, [(16, 5), (16, 15)], (206, 115, 74))
    for x in (12, 19):
        m.line(big, [(x, 8), (x, 12)], (206, 115, 74))
    m.box(big, (13, 0, 18, 3), (57, 57, 82), OUT)
    m.line(big, [(14, 1), (17, 1)], (239, 173, 82))
    s.add("lift", big)
    # the way out into the daylight, two cells wide
    big = Image.new("RGBA", (32, 16))
    m.rect(big, (0, 0, 31, 15), (255, 255, 255))
    m.rect(big, (0, 12, 31, 15), white)
    m.rect(big, (0, 14, 31, 15), light_)
    for x in (0, 1, 30, 31):
        m.line(big, [(x, 0), (x, 15)], mid)
    m.line(big, [(0, 0), (0, 15)], OUT)
    m.line(big, [(31, 0), (31, 15)], OUT)
    m.line(big, [(2, 0), (2, 15)], white)
    m.line(big, [(29, 0), (29, 15)], white)
    s.add("exit", big)
    # steps in the floor
    up, down = floor_stairs(floor, (white, light_, grey, mid, dark), (173, 148, 74), (132, 99, 41))
    s.add("up", up)
    s.add("down", down)
    for name, n, w in (("shade_n", True, False), ("shade_w", False, True), ("shade_nw", True, True)):
        im = floor.copy()
        if n:
            m.rect(im, (0, 0, 15, 3), grey)
        if w:
            m.rect(im, (0, 0, 3, 15), grey)
        s.add(name, im)
    parquet = m.pic("B:001")
    leaves = m.differs(m.pic("B:047"), parquet)
    pot = m.differs(m.pic("B:04F"), parquet)
    s.add("planttop", m.over(floor, leaves))
    s.add("plantfoot", m.over(floor, pot))
    s.save()


def table_set(s, top, weave, rim, side, out, name="tb"):
    """A table of any size: 'tb_<sides it goes on to>', see-through round it."""
    for mask in range(16):
        sides = [d for n, d in enumerate("nesw") if mask >> n & 1]
        im = m.cell()
        x0, x1 = (0 if "w" in sides else 1), (15 if "e" in sides else 14)
        y0, y1 = (0 if "n" in sides else 1), (15 if "s" in sides else 9)
        m.rect(im, (x0, y0, x1, y1), top)
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if (x // 2 + y // 2) % 2 == 0 and (x + y) % 2 == 0:
                    m.dot(im, x, y, weave)
        if "w" not in sides:
            m.line(im, [(x0, y0), (x0, y1)], out)
            m.line(im, [(x0 + 1, y0), (x0 + 1, y1)], rim)
        if "e" not in sides:
            m.line(im, [(x1, y0), (x1, y1)], out)
            m.line(im, [(x1 - 1, y0), (x1 - 1, y1)], rim)
        if "n" not in sides:
            m.line(im, [(x0, y0), (x1, y0)], out)
            m.line(im, [(x0 + 1, y0 + 1), (x1 - 1, y0 + 1)], rim)
        if "s" not in sides:
            m.line(im, [(x0, 9), (x1, 9)], out)
            m.rect(im, (x0, 10, x1, 12), side)
            m.line(im, [(x0, 13), (x1, 13)], out)
            for x, edge in ((1, "w"), (12, "e")):
                if edge not in sides:
                    m.rect(im, (x, 13, x + 2, 15), out)
        s.add(f"{name}_{''.join(sides) or 'o'}", im)


def ship():
    s = m.Sheet("modern_ship", "h")

    def pic(tok):
        return m.pic(tok, "General")
    white, mist, lav = (255, 255, 255), (222, 222, 231), (189, 189, 206)
    purple, grey, dark = (132, 132, 214), (115, 115, 140), (82, 82, 107)
    tan, weave, brown = (231, 222, 165), (198, 173, 107), (132, 99, 41)
    yellow = (255, 255, 99)
    for name in cap_names():
        s.add("t_" + name, cap(name, white, lav, mist, dark, width=3))
    up, down = floor_stairs(m.cell(), (white, mist, lav, grey, dark), purple, dark)
    s.add("up", up)
    s.add("down", down)
    table_set(s, tan, weave, (239, 231, 140), grey, OUT)
    cup = m.cell()
    d = ImageDraw.Draw(cup)
    d.ellipse([3, 2, 12, 9], fill=white, outline=dark)
    d.ellipse([5, 4, 10, 7], fill=mist, outline=lav)
    s.add("plate", cup)
    vase = m.cell()
    d = ImageDraw.Draw(vase)
    d.ellipse([4, 3, 11, 10], fill=purple, outline=dark)
    m.rect(vase, (6, 1, 9, 3), (165, 165, 255))
    m.line(vase, [(6, 0), (9, 0)], dark)
    m.line(vase, [(6, 5), (6, 7)], white)
    s.add("vase", vase)
    book = m.cell()
    m.box(book, (2, 2, 13, 9), white, dark)
    m.line(book, [(8, 2), (8, 9)], grey)
    for y in (4, 6):
        m.line(book, [(4, y), (6, y)], lav)
        m.line(book, [(10, y), (12, y)], lav)
    s.add("book", book)
    can = m.cell()
    m.box(can, (4, 4, 11, 14), lav, OUT)
    m.line(can, [(6, 6), (6, 12)], grey)
    m.line(can, [(9, 6), (9, 12)], grey)
    m.box(can, (3, 2, 12, 5), mist, OUT)
    m.line(can, [(6, 1), (9, 1)], OUT)
    m.line(can, [(5, 15), (12, 15)], dark)
    s.add("bin", can)
    seat = m.cell()
    m.box(seat, (3, 2, 12, 16), purple, OUT)
    m.line(seat, [(5, 4), (5, 15)], (165, 165, 255))
    s.add("chairtop", seat)
    foot = m.cell()
    m.box(foot, (3, -1, 12, 3), purple, OUT)
    m.box(foot, (2, 3, 13, 9), (165, 165, 255), OUT)
    m.line(foot, [(7, 10), (7, 13)], OUT)
    m.line(foot, [(8, 10), (8, 13)], OUT)
    m.line(foot, [(4, 14), (11, 14)], OUT)
    s.add("chairfoot", foot)
    top, foot = bookshelf(pic("SSAnne:291"), pic("SSAnne:31C"), (173, 148, 74), brown, OUT,
                          [purple, (255, 132, 115), (107, 198, 107), white, yellow, grey])
    s.add("shelftop", top)
    s.add("shelffoot", foot)
    pct = m.cell()
    m.box(pct, (2, 3, 13, 16), lav, OUT)
    m.box(pct, (4, 5, 11, 12), (99, 156, 239), OUT)
    m.line(pct, [(5, 9), (8, 6)], white)
    m.dot(pct, 11, 14, (107, 198, 107))
    s.add("pctop", pct)
    pcf = m.cell()
    m.box(pcf, (2, -1, 13, 3), lav, OUT)
    m.box(pcf, (1, 4, 14, 11), white, OUT)
    for x in range(3, 13, 2):
        m.dot(pcf, x, 6, grey)
        m.dot(pcf, x + 1, 8, grey)
    m.box(pcf, (2, 12, 13, 14), grey, OUT)
    s.add("pcfoot", pcf)
    # the orange floor under a wall (the S.S. Anne's own has a bed post in it)
    shade = pic("SSAnne:308").crop((0, 0, 8, 8))
    for name, base in (("shade_n", "SSAnne:324"), ("shade_nw", "SSAnne:327")):
        im = pic(base).copy()
        im.paste(shade, (0, 0))
        im.paste(shade, (8, 0))
        s.add(name, im)
    s.save()


def port():
    """Olivine's pilings and the S.S. Aqua at her gangway, in Vermilion's colours."""
    s = m.Sheet("modern_port", "q")
    white, mist, lav = (247, 247, 255), (206, 222, 239), (173, 189, 206)
    grey, dark, navy = (123, 123, 132), (66, 74, 107), (49, 99, 181)
    red, brown, wood, tan = (222, 107, 99), (90, 57, 66), (123, 74, 74), (148, 107, 107)
    plank, plank2 = (214, 198, 132), (173, 148, 74)
    post = m.cell()
    d = ImageDraw.Draw(post)
    d.ellipse([2, 9, 13, 15], fill=navy)
    d.ellipse([2, 10, 13, 14], outline=mist)
    m.rect(post, (4, 4, 11, 12), wood)
    m.line(post, [(4, 4), (4, 12)], brown)
    m.line(post, [(11, 4), (11, 12)], brown)
    m.line(post, [(6, 5), (6, 12)], tan)
    d.ellipse([4, 1, 11, 6], fill=plank, outline=brown)
    m.line(post, [(6, 3), (9, 3)], plank2)
    m.line(post, [(5, 13), (10, 13)], brown)
    s.add("post", post)
    ship = Image.new("RGBA", (128, 64))
    d = ImageDraw.Draw(ship)
    # the shadow on the water and the hull, her bow to the west
    d.polygon([(4, 44), (116, 44), (112, 61), (24, 61)], fill=navy)
    d.polygon([(1, 30), (111, 28), (117, 34), (111, 55), (24, 56), (9, 45)], fill=white, outline=dark)
    d.polygon([(10, 46), (112, 45), (111, 55), (24, 55)], fill=dark)
    d.line([(9, 45), (113, 44)], fill=red, width=3)
    d.line([(4, 35), (113, 33)], fill=lav)
    for x in range(20, 106, 10):
        d.ellipse([x, 37, x + 4, 41], fill=navy, outline=grey)
    d.line([(3, 31), (110, 29)], fill=mist)
    # the deck
    d.polygon([(6, 29), (20, 20), (108, 20), (110, 27)], fill=mist, outline=dark)
    for x in range(22, 108, 6):
        d.line([(x, 25), (x, 28)], fill=grey)
    d.line([(16, 24), (108, 24)], fill=grey)
    # the superstructure
    d.rectangle([34, 12, 100, 27], fill=white, outline=dark)
    d.rectangle([35, 13, 99, 15], fill=mist)
    for x in range(40, 96, 9):
        d.rectangle([x, 18, x + 5, 23], fill=navy, outline=grey)
        d.point((x + 1, 19), fill=white)
    d.rectangle([50, 5, 86, 13], fill=white, outline=dark)
    for x in range(54, 82, 7):
        d.rectangle([x, 7, x + 4, 10], fill=navy)
    # the funnel and the mast
    d.polygon([(88, 13), (90, 2), (101, 2), (103, 13)], fill=red, outline=dark)
    d.rectangle([90, 1, 101, 3], fill=dark)
    d.line([(91, 6), (101, 6)], fill=white)
    d.line([(68, 0), (68, 5)], fill=dark)
    d.line([(64, 2), (72, 2)], fill=dark)
    # the gangway down to the pier, at her third cell... (7, 24) is 48..63 of her own picture
    d.rectangle([50, 0, 61, 21], fill=plank, outline=dark)
    for y in range(3, 21, 4):
        d.line([(51, y), (60, y)], fill=plank2)
    d.line([(49, 0), (49, 21)], fill=white)
    d.line([(62, 0), (62, 21)], fill=white)
    d.rectangle([50, 22, 61, 26], fill=dark)
    s.add("ship", ship)
    down = floor_stairs(m.cell(), (white, mist, lav, grey, dark), lav, dark)[1]
    s.add("down", down)
    s.save()


def station():
    """Goldenrod's Magnet Train and the station round it, in FireRed's colours."""
    s = m.Sheet("modern_station", "g")
    white, mist, lav = (247, 247, 255), (222, 231, 231), (173, 189, 206)
    grey, dark = (123, 123, 132), (82, 82, 107)
    cream, cream2 = (231, 231, 198), (198, 206, 165)
    sky, sky2, teal = (140, 189, 247), (173, 214, 255), (99, 156, 181)
    gold, red = (255, 206, 90), (222, 107, 99)
    blue, blue2 = (74, 123, 222), (49, 99, 181)
    gravel, gravel2, tie = (99, 99, 115), (123, 123, 132), (123, 74, 74)

    def wall(window, pillar):
        im = Image.new("RGBA", (16, 32))
        m.rect(im, (0, 0, 15, 31), cream)
        m.line(im, [(0, 0), (15, 0)], OUT)
        m.line(im, [(0, 1), (15, 1)], white)
        m.line(im, [(0, 2), (15, 2)], cream2)
        m.rect(im, (0, 25, 15, 29), teal)
        m.line(im, [(0, 25), (15, 25)], mist)
        m.line(im, [(0, 30), (15, 30)], dark)
        m.line(im, [(0, 31), (15, 31)], OUT)
        if window:
            m.box(im, (1, 6, 14, 22), sky, dark)
            m.rect(im, (2, 7, 13, 9), blue)
            m.line(im, [(3, 18), (10, 11)], white)
            m.line(im, [(6, 20), (12, 14)], sky2)
            m.line(im, [(1, 23), (14, 23)], white)
        if pillar:
            m.rect(im, (3, 3, 12, 30), mist)
            m.line(im, [(3, 3), (3, 30)], dark)
            m.line(im, [(12, 3), (12, 30)], dark)
            m.line(im, [(5, 3), (5, 29)], white)
            m.line(im, [(11, 3), (11, 29)], lav)
            m.box(im, (2, 27, 13, 31), lav, OUT)
            m.box(im, (2, 2, 13, 5), lav, OUT)
        return im
    s.add("window", wall(True, False))
    s.add("pillar", wall(False, True))
    floor = m.pic("IslandHarbor:281")
    # the platform's two edges
    far = floor.copy()                       # platform above the track: the edge is at the bottom
    m.rect(far, (0, 6, 15, 8), gold)
    m.line(far, [(0, 5), (15, 5)], dark)
    m.line(far, [(0, 9), (15, 9)], dark)
    for x in (3, 11):
        m.rect(far, (x, 7, x + 1, 7), white)
    m.rect(far, (0, 12, 15, 15), grey)
    m.line(far, [(0, 12), (15, 12)], white)
    s.add("edge_far", far)
    near = floor.copy()
    m.rect(near, (0, 0, 15, 2), dark)
    m.line(near, [(0, 3), (15, 3)], white)
    m.rect(near, (0, 7, 15, 9), gold)
    m.line(near, [(0, 6), (15, 6)], dark)
    m.line(near, [(0, 10), (15, 10)], dark)
    for x in (3, 11):
        m.rect(near, (x, 8, x + 1, 8), white)
    s.add("edge_near", near)
    for name, y in (("rail_a", 9), ("rail_b", 5)):
        im = m.cell(gravel)
        for x, j in ((2, 2), (9, 4), (13, 13), (5, 14), (11, 1), (1, 10)):
            m.dot(im, x, j, gravel2)
        for x in (1, 9):
            m.rect(im, (x, y - 3, x + 3, y + 4), tie)
            m.line(im, [(x, y + 5), (x + 3, y + 5)], dark)
        m.line(im, [(0, y), (15, y)], mist)
        m.line(im, [(0, y + 1), (15, y + 1)], lav)
        m.line(im, [(0, y + 2), (15, y + 2)], OUT)
        s.add(name, im)
    # the train: ten cells long, its doors in the third cell and the eighth
    t = Image.new("RGBA", (160, 32))
    d = ImageDraw.Draw(t)
    d.polygon([(8, 30), (152, 30), (150, 31), (10, 31)], fill=OUT)
    d.polygon([(1, 24), (6, 14), (18, 5), (30, 2), (130, 2), (142, 5), (154, 14), (159, 24), (154, 28), (6, 28)],
              fill=white, outline=dark)
    d.polygon([(19, 6), (30, 3), (130, 3), (141, 6)], fill=mist)
    d.line([(9, 13), (150, 13)], fill=lav)
    d.rectangle([3, 21, 156, 24], fill=blue)
    d.line([(4, 24), (155, 24)], fill=blue2)
    d.line([(6, 20), (153, 20)], fill=gold)
    # the drivers' windows
    d.polygon([(8, 15), (16, 8), (24, 8), (24, 17), (8, 17)], fill=sky, outline=dark)
    d.polygon([(152, 15), (144, 8), (136, 8), (136, 17), (152, 17)], fill=sky, outline=dark)
    d.line([(13, 14), (18, 9)], fill=white)
    d.line([(146, 10), (149, 13)], fill=white)
    for x0, x1 in ((52, 108),):
        for x in range(x0, x1, 11):
            d.rectangle([x, 7, x + 8, 16], fill=sky, outline=dark)
            d.line([(x + 2, 13), (x + 5, 9)], fill=white)
    for x in (32, 112):                      # doors
        d.rectangle([x + 1, 6, x + 14, 27], fill=lav, outline=OUT)
        d.line([(x + 7, 7), (x + 7, 26)], fill=dark)
        d.line([(x + 8, 7), (x + 8, 26)], fill=white)
        d.rectangle([x + 3, 9, x + 5, 16], fill=sky, outline=dark)
        d.rectangle([x + 10, 9, x + 12, 16], fill=sky, outline=dark)
        d.line([(x + 1, 28), (x + 14, 28)], fill=gold)
    for x in (48, 110):                      # the joints between the cars
        d.line([(x, 3), (x, 27)], fill=dark)
        d.line([(x + 1, 3), (x + 1, 27)], fill=grey)
    s.add("train", t)
    # the barrier between the platform and the hall, and its gate
    fence = floor.copy()
    m.line(fence, [(0, 13), (15, 13)], dark)
    for x in (2, 10):
        m.rect(fence, (x, 2, x + 3, 13), mist)
        m.line(fence, [(x - 1, 2), (x - 1, 13)], OUT)
        m.line(fence, [(x + 4, 2), (x + 4, 13)], OUT)
        m.line(fence, [(x, 1), (x + 3, 1)], OUT)
        m.line(fence, [(x, 14), (x + 3, 14)], OUT)
    m.rect(fence, (0, 5, 15, 6), lav)
    m.line(fence, [(0, 4), (15, 4)], white)
    m.line(fence, [(0, 7), (15, 7)], dark)
    s.add("fence", fence)
    post = Image.new("RGBA", (16, 32))
    post.paste(floor, (0, 0)), post.paste(floor, (0, 16))
    m.box(post, (3, 2, 12, 30), mist, OUT)
    m.line(post, [(4, 3), (4, 29)], white)
    m.line(post, [(11, 3), (11, 29)], lav)
    m.box(post, (5, 6, 10, 11), blue, dark)
    m.line(post, [(6, 15), (9, 15)], red)
    m.line(post, [(5, 18), (10, 18)], dark)
    s.add("gate", post)
    lobby = m.pic("TrainerTower:281")
    seat = lobby.copy()
    m.box(seat, (2, 1, 13, 9), red, OUT)
    m.line(seat, [(3, 2), (12, 2)], (255, 156, 132))
    m.box(seat, (1, 8, 14, 12), gold, OUT)
    m.rect(seat, (3, 13, 4, 15), OUT)
    m.rect(seat, (11, 13, 12, 15), OUT)
    s.add("seat", seat)
    for name, end in (("screen", False), ("screenend", True)):
        im = m.cell(mist)
        m.line(im, [(0, 0), (0, 15)], OUT)
        m.line(im, [(1, 0), (1, 15)], white)
        m.box(im, (3, 2, 12, 13 if not end else 11), sky, dark)
        m.line(im, [(5, 9), (9, 5)], white)
        m.line(im, [(15, 0), (15, 15)], dark)
        if end:
            m.line(im, [(0, 14), (15, 14)], grey)
            m.line(im, [(0, 15), (15, 15)], OUT)
        s.add(name, im)
    parquet = m.pic("B:001")
    s.add("planttop", m.over(lobby, m.differs(m.pic("B:047"), parquet)))
    s.add("plantfoot", m.over(lobby, m.differs(m.pic("B:04F"), parquet)))
    s.save()


def ball(size, ring, light, upper, lower, line):
    """A ball drawn flat on a floor, as the battle rooms have it."""
    im = Image.new("RGBA", (size, size))
    d = ImageDraw.Draw(im)
    n = size - 1
    d.ellipse([1, 1, n - 1, n - 1], fill=lower, outline=line)
    d.pieslice([1, 1, n - 1, n - 1], 180, 360, fill=upper, outline=line)
    d.ellipse([3, 3, n - 3, n - 3], outline=ring)
    half, r = size // 2, size // 7
    d.rectangle([2, half - 2, n - 2, half + 1], fill=line)
    d.ellipse([half - r - 1, half - r - 1, half + r, half + r], fill=light, outline=line, width=2)
    return im


def tower():
    """What the Battle Tower's own rooms want beside Emerald's Battle Frontier."""
    s = m.Sheet("modern_tower", "x")
    white, mist, lav = (255, 255, 255), (222, 214, 231), (206, 189, 198)
    grey, dark = (148, 148, 165), (82, 82, 107)
    orange, red = (255, 99, 49), (222, 74, 33)
    sky, blue = (115, 222, 255), (0, 115, 255)
    tan, tan2, cream = (214, 181, 107), (165, 132, 74), (255, 255, 173)
    s.add("ball", ball(64, tan2, white, orange, mist, dark))
    s.add("mark", ball(32, sky, white, blue, sky, blue))
    s.add("mark_t", ball(32, tan, white, tan2, cream, tan2))
    for name, ends in (("bench_w", "w"), ("bench", ""), ("bench_e", "e"), ("bench_we", "we")):
        im = m.cell()
        x0, x1 = (1 if "w" in ends else 0), (14 if "e" in ends else 15)
        m.rect(im, (x0, 2, x1, 11), orange)
        m.line(im, [(x0, 2), (x1, 2)], OUT)
        m.line(im, [(x0, 3), (x1, 3)], (255, 156, 115))
        m.line(im, [(x0, 8), (x1, 8)], red)
        m.line(im, [(x0, 12), (x1, 12)], OUT)
        m.line(im, [(x0, 13), (x1, 13)], blue)
        if "w" in ends:
            m.line(im, [(x0, 2), (x0, 12)], OUT)
            m.rect(im, (2, 13, 3, 15), OUT)
        if "e" in ends:
            m.line(im, [(x1, 2), (x1, 12)], OUT)
            m.rect(im, (12, 13, 13, 15), OUT)
        s.add(name, im)
    rail = m.cell()
    m.rect(rail, (0, 5, 15, 7), mist)
    m.line(rail, [(0, 4), (15, 4)], dark)
    m.line(rail, [(0, 5), (15, 5)], white)
    m.line(rail, [(0, 8), (15, 8)], dark)
    m.rect(rail, (3, 9, 4, 13), grey)
    m.rect(rail, (11, 9, 12, 13), grey)
    m.line(rail, [(2, 14), (13, 14)], dark)
    s.add("rail", rail)
    panel = m.cell()
    m.box(panel, (4, 2, 11, 13), mist, dark)
    for y in (4, 7, 10):
        m.rect(panel, (7, y, 8, y + 1), orange)
    s.add("panel", panel)
    s.save()


def office():
    """The Pokemon Communication Center's admin floor, beside the Trainer Tower's lobby pieces."""
    s = m.Sheet("modern_office", "z")
    white, mist, lav = (255, 255, 255), (214, 214, 206), (181, 181, 165)
    grey, dark = (123, 123, 132), (82, 82, 107)
    sky, sky2, blue, blue2 = (140, 189, 247), (173, 214, 255), (99, 181, 231), (107, 148, 214)
    red, red2, gold = (255, 132, 115), (206, 82, 82), (247, 239, 165)
    green = (132, 255, 165)
    upper, lower = m.pic("TrainerTower:289"), m.pic("TrainerTower:291")
    counter_set(s, m.pic("TrainerTower:281"), red, gold, red2, lav, OUT)
    # a window two cells each way
    win = Image.new("RGBA", (32, 32))
    for x in (0, 16):
        win.paste(upper, (x, 0)), win.paste(lower, (x, 16))
    m.box(win, (3, 6, 28, 26), sky, dark)
    m.line(win, [(4, 7), (27, 7)], blue2)
    m.line(win, [(15, 7), (15, 25)], white)
    m.line(win, [(16, 7), (16, 25)], dark)
    for x in (6, 19):
        m.line(win, [(x, 22), (x + 6, 16)], white)
        m.line(win, [(x + 2, 23), (x + 7, 18)], sky2)
    m.line(win, [(3, 27), (28, 27)], white)
    m.line(win, [(3, 28), (28, 28)], dark)
    s.add("window", win)
    small = lower.copy()
    m.box(small, (2, 2, 13, 13), sky, dark)
    m.line(small, [(4, 11), (10, 5)], white)
    m.line(small, [(6, 12), (11, 7)], sky2)
    s.add("pane", small)
    # a desk with its computer, two cells wide
    desk = m.cell()
    desk = Image.new("RGBA", (32, 16))
    m.box(desk, (0, 7, 31, 13), red, OUT)
    m.line(desk, [(1, 8), (30, 8)], gold)
    m.line(desk, [(1, 11), (30, 11)], red2)
    m.rect(desk, (2, 14, 3, 15), OUT)
    m.rect(desk, (28, 14, 29, 15), OUT)
    m.box(desk, (2, 0, 13, 9), mist, OUT)
    m.rect(desk, (4, 2, 11, 7), blue2)
    m.line(desk, [(5, 5), (7, 3)], white)
    m.box(desk, (17, 7, 29, 11), white, OUT)
    for x in range(19, 28, 2):
        m.dot(desk, x, 9, grey)
    s.add("desk", desk)
    for name, colour, points in (("arrow_down", blue2, [(3, 7), (12, 7), (8, 12), (7, 12)]),
                                 ("arrow_up", red2, [(7, 3), (8, 3), (12, 8), (3, 8)])):
        im = m.cell()
        d = ImageDraw.Draw(im)
        d.polygon(points, fill=colour, outline=white)
        m.rect(im, (6, 3, 9, 6) if colour == blue2 else (6, 9, 9, 12), colour)
        s.add(name, im)
    for name, left in (("sofa_w", True), ("sofa_e", False)):
        im = m.cell()
        x0, x1 = (1, 15) if left else (0, 14)
        m.rect(im, (x0, 1, x1, 12), (255, 206, 90))
        m.line(im, [(x0, 1), (x1, 1)], OUT)
        m.line(im, [(x0, 2), (x1, 2)], gold)
        m.line(im, [(x0, 8), (x1, 8)], (231, 140, 99))
        m.line(im, [(x0, 13), (x1, 13)], OUT)
        edge = x0 if left else x1
        m.line(im, [(edge, 1), (edge, 13)], OUT)
        m.rect(im, (2, 14, 3, 15) if left else (12, 14, 13, 15), OUT)
        s.add(name, im)
    sign = m.cell()
    m.box(sign, (2, 2, 13, 9), white, dark)
    for y in (4, 6):
        m.line(sign, [(4, y), (11, y)], blue2)
    m.line(sign, [(7, 10), (7, 13)], dark)
    m.line(sign, [(8, 10), (8, 13)], dark)
    m.line(sign, [(5, 14), (10, 14)], OUT)
    s.add("sign", sign)
    door = lower.copy()
    m.box(door, (2, 1, 13, 15), (231, 140, 99), OUT)
    m.line(door, [(3, 2), (12, 2)], gold)
    m.box(door, (4, 4, 11, 9), (231, 140, 99), (189, 99, 74))
    m.dot(door, 11, 11, gold)
    s.add("door", door)
    # the machine that runs it all: six cells wide, twelve deep
    big = Image.new("RGBA", (96, 192))
    d = ImageDraw.Draw(big)
    # its head against the window wall
    d.rectangle([1, 2, 94, 47], fill=mist, outline=dark)
    d.rectangle([2, 3, 93, 6], fill=white)
    d.rectangle([8, 10, 87, 40], fill=dark, outline=grey)
    for x in range(12, 84, 12):
        d.rectangle([x, 14, x + 8, 22], fill=blue2)
        d.line([(x + 1, 19), (x + 5, 15)], fill=sky2)
        for k, colour in enumerate((green, gold, red)):
            d.rectangle([x + 1 + k * 3, 28, x + 2 + k * 3, 30], fill=colour)
        d.line([(x, 35), (x + 8, 35)], fill=lav)
    d.line([(1, 47), (94, 47)], fill=OUT)
    # the trunk, its sides stepping out to the foot
    d.polygon([(4, 48), (91, 48), (91, 168), (80, 179), (15, 179), (4, 168)], fill=lav, outline=dark)
    d.rectangle([16, 50, 79, 142], fill=mist, outline=dark)
    d.rectangle([17, 51, 78, 53], fill=white)
    d.rectangle([32, 62, 63, 132], fill=dark, outline=grey)
    for y in range(66, 128, 8):
        d.rectangle([35, y, 60, y + 4], fill=grey)
        d.rectangle([37, y + 1, 39, y + 2], fill=green if y % 16 else gold)
        d.line([(44, y + 2), (58, y + 2)], fill=blue)
    for y in range(52, 160, 12):
        for x in (7, 82):
            d.rectangle([x, y, x + 6, y + 8], fill=blue2, outline=dark)
            d.line([(x + 2, y + 2), (x + 2, y + 5)], fill=sky2)
    # the consoles along its foot
    for x in range(16, 80, 16):
        d.rectangle([x, 144, x + 15, 178], fill=mist, outline=dark)
        d.rectangle([x + 3, 147, x + 12, 155], fill=dark)
        d.rectangle([x + 4, 148, x + 11, 153], fill=sky)
        d.ellipse([x + 5, 160, x + 10, 165], fill=red, outline=dark)
        for y in (169, 172, 175):
            d.line([(x + 3, y), (x + 12, y)], fill=grey)
    d.line([(15, 180), (80, 180)], fill=OUT)
    # the two posts it stands between at the very foot
    for x in (2, 82):
        d.rectangle([x, 176, x + 11, 188], fill=lav, outline=OUT)
        d.line([(x + 1, 177), (x + 10, 177)], fill=white)
    s.add("machine", big)
    s.save()


def corner():
    """The Game Corner's and the cafe's odd pieces."""
    s = m.Sheet("modern_corner", "v")
    white, pale, sky = (255, 255, 255), (222, 231, 239), (173, 206, 239)
    blue, dark = (123, 165, 239), (82, 82, 107)
    grey, mist = (123, 123, 123), (181, 181, 165)
    red, red2, orange = (231, 99, 66), (173, 74, 33), (255, 165, 115)
    yellow, green = (247, 239, 140), (165, 255, 181)
    upper, lower = m.pic("GameCorner:281"), m.pic("GameCorner:289")
    wall = m.join(upper, lower)
    floor = m.pic("GameCorner:291")

    def machine(body, shine, shade, kind):
        im = Image.new("RGBA", (16, 32))
        im.paste(wall, (0, 0)), im.paste(floor, (0, 16))
        m.box(im, (1, 2, 14, 29), body, OUT)
        m.line(im, [(2, 3), (13, 3)], shine)
        m.line(im, [(2, 4), (2, 28)], shine)
        m.line(im, [(13, 4), (13, 28)], shade)
        m.box(im, (3, 6, 12, 16), pale, OUT)
        if kind == "drinks":
            for y in (8, 12):
                for x, c in ((4, blue), (7, yellow), (10, green)):
                    m.rect(im, (x, y, x + 1, y + 2), c)
                    m.dot(im, x, y, white)
        else:
            d = ImageDraw.Draw(im)
            d.ellipse([5, 8, 10, 13], fill=yellow, outline=(173, 148, 74))
            m.line(im, [(7, 10), (8, 10)], white)
        m.box(im, (4, 19, 11, 22), mist, OUT)
        m.line(im, [(5, 20), (8, 20)], OUT)
        m.box(im, (4, 24, 11, 27), dark, OUT)
        m.line(im, [(2, 30), (15, 30)], (148, 99, 0))
        return im
    s.add("vend", machine(red, orange, red2, "drinks"))
    s.add("coins", machine(blue, sky, dark, "coins"))
    # the little table by the wall, someone's drink left on it
    big = Image.new("RGBA", (32, 32))
    for x in (0, 16):
        big.paste(wall, (x, 0)), big.paste(floor, (x, 16))
    m.box(big, (1, 8, 30, 24), sky, OUT)
    m.line(big, [(2, 9), (29, 9)], white)
    m.rect(big, (1, 25, 30, 27), blue)
    m.line(big, [(1, 28), (30, 28)], OUT)
    m.rect(big, (3, 29, 5, 31), OUT)
    m.rect(big, (26, 29, 28, 31), OUT)
    for x, c in ((6, green), (21, orange)):
        m.box(big, (x, 11, x + 4, 20), c, OUT)
        m.box(big, (x + 1, 8, x + 3, 11), pale, OUT)
        m.line(big, [(x + 1, 13), (x + 1, 18)], white)
    s.add("table", big)
    till = m.cell()
    m.box(till, (3, 1, 12, 9), mist, OUT)
    m.box(till, (5, 3, 10, 6), green, dark)
    m.line(till, [(5, 11), (10, 11)], dark)
    s.add("till", till)
    parquet = m.pic("B:001")
    s.add("leaves", m.differs(m.pic("B:047"), parquet))
    s.add("pot", m.differs(m.pic("B:04F"), parquet))
    s.save()


dept()
radio()
light()
cellar()
ship()
port()
station()
tower()
office()
corner()
