#!/usr/bin/env python3
"""Overworld pictures for Johto's named people, so that they stop borrowing Hoenn's faces.

    python3 tools/ditto/make_johto_people_objects.py [--preview out.png]

Each picture is one of Emerald's or FireRed's nine-frame walking sheets (down, up and left standing,
then two steps each way) redrawn: its colours are moved to another palette, separately above and
below the neck, and hair, fringes, scarves and capes are drawn on top. Patches are given on the three
standing frames and follow the head through the walking frames. Nothing here is drawn from scratch.

Writes graphics/object_events/pics/people/johto/, the two palettes these people need of their own
(johto_silver, johto_violet and their reflections) and the blocks marked ditto:johto_people in
include/constants/event_objects.h, src/event_object_movement.c and src/data/object_events/. Everyone
else shares one of Emerald's or FireRed's palettes, because only eight NPC palettes fit on screen.
Run it after make_johto_pokemon_objects.py (these ids follow the Pokemon's).
Used by crystal_gfx_map.py and import_crystal_events.py; hand-made gym leaders name them in map.json.
"""

import re
import sys
from pathlib import Path

from PIL import Image

REPO = Path(__file__).resolve().parents[2]
PEOPLE = "graphics/object_events/pics/people/"
KANTO = "graphics/object_events/pics/kanto/people/"
OUT = PEOPLE + "johto/"
PALS = REPO / "graphics/object_events/palettes"
OBJ = REPO / "src/data/object_events"

# The palettes made here. 0 is see-through, 1-4 are skin, e white, f black, as in every NPC palette.
SKIN = "73c5a4 ffd5b4 ffc594 de9473 7b4141"
NEW_PALS = {
    # 5-7 navy, 8-a crimson, b-d grey
    "Silver": SKIN + " 52628b 313962 181829 ee5a52 bd2941 6a1020 d5d5d5 8b8b94 414152 ffffff 000000",
    # 5-7 violet, 8-a green, b-d gold
    "Violet": SKIN + " b49cee 8362bd 413173 73bd00 417b00 103900 f6d573 cd9c41 835210 ffffff 000000",
}
PAL_TAGS = {
    "npc_1": "OBJ_EVENT_PAL_TAG_NPC_1", "npc_2": "OBJ_EVENT_PAL_TAG_NPC_2",
    "npc_3": "OBJ_EVENT_PAL_TAG_NPC_3", "npc_4": "OBJ_EVENT_PAL_TAG_NPC_4",
    "kanto/npc_pink": "OBJ_EVENT_PAL_TAG_KANTO_NPC_PINK", "kanto/npc_blue": "OBJ_EVENT_PAL_TAG_KANTO_NPC_BLUE",
    "Silver": "OBJ_EVENT_PAL_TAG_JOHTO_SILVER", "Violet": "OBJ_EVENT_PAL_TAG_JOHTO_VIOLET",
}
STANDING = {0: "down", 1: "up", 2: "left"}
WAY = [0, 1, 2, 0, 0, 1, 1, 2, 2]  # the standing frame each of the nine frames follows


def swap(spec):
    """"5>8 6>9" as {5: 8, 6: 9} (hex digits)."""
    return {int(a, 16): int(b, 16) for a, b in (pair.split(">") for pair in spec.split())}


# name -> sheet, palette, colour moves in the head (the top `neck` rows of the figure) and below it,
# and patches per direction: (x, y, rows). In a row "." keeps the pixel, "_" clears it, a hex digit
# paints it. y counts from the top of the standing frame.
PEOPLE_DEFS = {
    # Crimson hair to the neck, dark blue-black jacket with a red front, grey trousers.
    "Silver": dict(
        src=PEOPLE + "boy_3.png", pal="Silver", neck=11,
        head="5>8 6>9 7>a 8>5 9>6 a>7", body="8>5 9>6 a>7 d>7",
        down=[(1, 21, "a"), (1, 22, "a9"), (2, 23, "a9"), (3, 24, "a"), (13, 22, "9a"), (12, 23, "9a"), (12, 24, "a"),
              (14, 21, "a"), (5, 23, "9"), (10, 23, "9"), (7, 24, "99"), (7, 25, "99"), (7, 26, "aa"),
              (4, 28, "7cccccc7"), (4, 29, "7cd77dc7")],
        up=[(3, 22, "a9899889"), (11, 22, "9a"), (3, 23, "a999999999"), (4, 24, "a99aa99a"),
            (5, 25, "aa..aa"), (4, 28, "7cccccc7")],
        left=[(10, 21, "999a"), (10, 22, "999a"), (10, 23, "99a"), (11, 24, "aa"), (5, 24, "9"), (5, 25, "9")]),
    # Brown hair with a tuft, glasses, a white coat over green, brown trousers.
    "Elm": dict(
        src=KANTO + "scientist.png", pal="npc_3", neck=11,
        head="5>b 6>c 7>d b>5 c>6 d>7", body="5>8 6>9 7>a b>5 c>6 d>7",
        down=[(9, 9, "dd"), (8, 10, "dbd")],
        up=[(6, 9, "dd"), (6, 10, "dbd")],
        left=[(8, 9, "dd"), (7, 10, "dbd")]),
    # Blue hair falling over one eye, a pale blue and white kimono top, blue hakama.
    "Falkner": dict(
        src=PEOPLE + "boy_2.png", pal="npc_1", neck=10,
        head="b>8 c>9 d>a", body="5>e 6>8 7>9 b>8 c>9 d>a",
        down=[(3, 17, "99998"), (3, 18, "a9998"), (3, 19, "a999"), (3, 20, "a99"), (4, 21, "a")],
        up=[],
        left=[(3, 18, "99a"), (3, 19, "a99"), (4, 20, "999"), (4, 21, "a9")]),
    # Violet bob, green tunic and shorts.
    "Bugsy": dict(
        src=PEOPLE + "boy_1.png", pal="Violet", neck=10,
        head="b>5 c>6 d>7 5>8 6>9 7>a", body="5>8 6>9 7>a b>5 c>6 d>7",
        down=[], up=[], left=[]),
    # Pink hair in two bunches, a white top with pink trim, blue shorts.
    "Whitney": dict(
        src=PEOPLE + "woman_1.png", pal="npc_1", neck=11,
        head="b>5 c>6 d>7 8>5 9>6 a>7", body="5>6 6>7 b>6 c>7 d>7",
        down=[(0, 15, "77............77"), (0, 16, "655..........556"), (0, 17, "766..........667"), (0, 18, "77............77"),
              (6, 18, "f..f"), (6, 19, "f..f"), (4, 23, "e8ee8e"), (3, 24, "..e8ee8e"), (4, 25, "5eeee5"), (4, 27, "9aaaaaa9"), (4, 28, "a22aa22a")],
        up=[(0, 15, "77............77"), (0, 16, "655..........556"), (0, 17, "766..........667"), (0, 18, "77............77"),
            (4, 23, "e8ee8e"), (4, 24, "e8ee8e"), (4, 25, "eeeeee"), (4, 27, "9aaaaaa9"), (4, 28, "a22aa22a")],
        left=[(5, 18, "f"), (5, 19, "f"), (5, 23, "7ee"), (5, 24, "ee8"), (5, 25, "eee")]),
    # Blond hair under a violet headband, a violet scarf, shirt and trousers.
    "Morty": dict(
        src=PEOPLE + "man_3.png", pal="Violet", neck=10,
        head="5>b 6>c 7>d", body="5>b 6>c 7>d 8>6 9>7 a>7 b>6 c>7 d>7",
        down=[(3, 15, "7555555557"), (3, 16, "6666666666"), (4, 21, "75555557"), (4, 22, "76555567"), (9, 23, "56"),
              (9, 24, "65"), (9, 25, "7")],
        up=[(3, 15, "7555555557"), (3, 16, "7666666667"), (4, 21, "75555557"), (5, 22, "766667")],
        left=[(4, 15, "5555555567"), (5, 16, "6666666"), (10, 17, "67"), (11, 18, "67"), (4, 21, "7555557"),
              (5, 22, "766655"), (9, 23, "667")]),
    # A big bare-chested man with dark hair and a moustache, in white trousers.
    "Chuck": dict(
        src=PEOPLE + "fat_man.png", pal="Silver", neck=10,
        head="b>c c>d d>7 8>2 9>3 a>4", body="8>2 9>3 a>4 5>e 6>b 7>c b>c c>d d>7",
        down=[(6, 18, "dddd"), (5, 19, "d....d"), (4, 22, "31........13"), (5, 23, "333333"), (7, 24, "33"),
              (4, 25, "dddddddd")],
        up=[(7, 22, "33"), (7, 23, "33"), (4, 25, "dddddddd")],
        left=[(3, 19, "dd"), (3, 20, "d")]),
    # Light brown hair with two tufts, a white dress.
    "Jasmine": dict(
        src=PEOPLE + "beauty.png", pal="Violet", neck=11,
        head="8>b 9>c a>d 5>e 6>5 7>6", body="8>b 9>c a>d 5>e 6>5 7>6 b>8 c>9 d>a",
        down=[(3, 10, "dd......dd"), (3, 11, "dbd....dbd"), (4, 12, "cc....cc")],
        up=[(3, 10, "dd......dd"), (3, 11, "dbd....dbd"), (4, 12, "cc....cc")],
        left=[(10, 10, "dd"), (10, 11, "dbd"), (10, 12, "cc")]),
    # White hair and moustache, a blue and white striped sweater, brown-grey trousers.
    "Pryce": dict(
        src=KANTO + "old_man_2.png", pal="kanto/npc_pink", neck=10,
        head="5>8 6>9 7>a", body="5>8 6>9 7>a",
        down=[(3, 24, "..8eeeeee8"), (4, 25, ".99999999."), (4, 26, "eeeeeeee")],
        up=[(3, 23, "..eeeeeeee"), (3, 25, "..eeeeeeee")],
        left=[(5, 24, "eee"), (5, 26, "eee")]),
    # Light blue hair down her back, a dark blue suit and cape.
    "Clair": dict(
        src=PEOPLE + "girl_2.png", pal="npc_1", neck=11,
        head="b>8 c>8 d>9 8>e 9>8 a>9 5>9 6>a 7>a", body="b>8 c>8 d>9 8>e 9>8 a>9 5>a 6>a 7>f",
        down=[(2, 25, "a9........9a"), (2, 26, "a9........9a"), (2, 27, "a9........9a"), (3, 28, "a........a")],
        # from behind, a tied-back tail down the middle of the cape (else the hair is one blue dome)
        up=[(0, 19, "..998898898899.."),
            (0, 20, "_.a9988898899a._"),
            (0, 21, "_.aa99888899aa._"),
            (0, 22, "_.aaaa9889aaaa._"),
            (0, 23, ".faaaa9889aaaaf."),
            (0, 24, ".4faaa9889aaaf4."),
            (0, 25, ".43a9a9889a9a34."),
            (0, 26, "..4a9aa99aa9a4.."),
            (0, 27, "..a99a9aa9a99a.."),
            (0, 28, "..aa9a9aa9a9aa..")],
        left=[(10, 24, "9a"), (10, 25, "9aa"), (10, 26, "99a"), (10, 27, "9aaa"), (10, 28, "aaa")]),
    # Black hair with gold pins and a flower, a long-sleeved red kimono with a gold sash.
    "KimonoGirl": dict(
        src=PEOPLE + "girl_3.png", pal="npc_2", neck=11,
        head="b>c c>d d>f", body="b>c c>d d>f",
        down=[(6, 11, "5885"), (6, 12, "8888"), (4, 23, "89999998"), (2, 24, "a89e99998a8a"),
              (2, 25, "a895555559 8a".replace(" ", "")), (2, 26, "a87666666 78a".replace(" ", "")), (4, 27, "99e99999"),
              (4, 28, "89999e98"), (4, 29, "a555555a")],
        up=[(6, 11, "5885"), (6, 12, "8888"), (4, 23, "89999998"), (2, 24, "a8999999998a"), (2, 25, "a8955555598a"),
            (2, 26, "a8a566665a8a"), (4, 27, "99999999"), (4, 28, "89999998"), (4, 29, "a555555a")],
        left=[(9, 11, "85"), (10, 12, "88"), (6, 23, "9999"), (5, 24, "899999a"), (5, 25, "955999a"),
              (5, 26, "a66899a"), (6, 27, "9999a"), (6, 28, "8999a"), (6, 29, "55555")]),
    # A shaven monk in a dark blue robe.
    "Sage": dict(
        src=KANTO + "mr_fuji.png", pal="Silver", neck=9,
        head="5>6 6>7 7>7", body="b>6 c>7 d>7",
        down=[(5, 19, "11..11")], up=[], left=[(5, 19, "11")]),
    # Brown hair, a violet suit, white shirt and white cape.
    "Eusine": dict(
        src=PEOPLE + "rich_boy.png", pal="Violet", neck=11,
        head="b>c c>d d>4 8>6 9>7 a>7", body="8>6 9>7 a>7 5>e 6>5 7>6 b>c c>d d>4",
        down=[(2, 23, "7e........e7"), (2, 24, "5e........e5"), (1, 25, "7e..........e7"), (1, 26, "7e..........e7"),
              (2, 27, "77........77"), (7, 23, "77")],
        up=[(4, 22, "5eeeeee5"), (3, 23, "5eeeeeeee5"), (3, 24, "5eeeeeeee5"), (2, 25, "5eeeee5eeee5"),
            (2, 26, "5eeeee5eeee5"), (2, 27, "55ee5555ee55"), (3, 28, "55......55")],
        left=[(9, 22, "ee5"), (10, 23, "ee5"), (10, 24, "eee5"), (10, 25, "eee5"), (10, 26, "eee5"), (10, 27, "555")]),
    # Bald on top, white hair and moustache, a dark blue work jacket.
    "Kurt": dict(
        src=KANTO + "balding_man.png", pal="Silver", neck=10,
        head="5>e 6>b 7>c", body="5>e 6>b 7>c b>5 c>6 d>7 e>5",
        down=[(6, 20, "ebbe"), (5, 21, "c.ee.c"), (7, 23, "ee"), (4, 27, "7dddddd7")],
        up=[(4, 27, "7dddddd7")],
        left=[(3, 20, "eb"), (3, 21, "c")]),
}


def const(name):
    return "OBJ_EVENT_GFX_JOHTO_" + re.sub(r"(?<=[a-z])(?=[A-Z])", "_", name).upper()


def palette(name):
    if name in NEW_PALS:
        return [tuple(bytes.fromhex(c)) for c in NEW_PALS[name].split()]
    lines = (PALS / f"{name}.pal").read_text().split("\n")[3:19]
    return [tuple(map(int, line.split())) for line in lines]


def reflect(colors):
    """A paler, bluer copy, as Emerald's reflection palettes are."""
    return [colors[0]] + [(0x73, 0x83, 0x94) if c == (0, 0, 0) else
                          (min(255, c[0] + 0x42), min(255, c[1] + 0x52), min(255, c[2] + 0x5a)) for c in colors[1:]]


def top(frame):
    return min(y for y in range(32) for x in range(16) if frame.getpixel((x, y)))


def build(name, spec):
    sheet = Image.open(REPO / spec["src"])
    frames = [sheet.crop((16 * i, 0, 16 * i + 16, 32)).copy() for i in range(9)]
    tops = [top(f) for f in frames]
    head, body = swap(spec["head"]), swap(spec["body"])
    out = Image.new("P", (144, 32), 0)
    out.putpalette([v for c in palette(spec["pal"]) for v in c])
    for i, frame in enumerate(frames):
        dy = tops[i] - tops[WAY[i]]
        neck = tops[i] + spec["neck"]
        for y in range(32):
            for x in range(16):
                v = frame.getpixel((x, y))
                frame.putpixel((x, y), (head if y < neck else body).get(v, v))
        for x0, y0, row in spec[STANDING[WAY[i]]]:
            for k, ch in enumerate(row):
                if ch != "." and 0 <= y0 + dy < 32:
                    assert x0 + k < 16, (name, x0, y0, row)
                    frame.putpixel((x0 + k, y0 + dy), 0 if ch == "_" else int(ch, 16))
        out.paste(frame, (16 * i, 0))
    return out


def preview(path, pictures):
    k = 4
    sheet = Image.new("RGB", (144 * k * 2 + 30, ((len(pictures) + 1) // 2) * (32 * k + 16)), (150, 200, 170))
    from PIL import ImageDraw
    draw = ImageDraw.Draw(sheet)
    for i, (name, image) in enumerate(pictures.items()):
        x, y = (i % 2) * (144 * k + 30), (i // 2) * (32 * k + 16)
        draw.text((x + 2, y), f"{name} ({PEOPLE_DEFS[name]['pal']}, from {Path(PEOPLE_DEFS[name]['src']).stem})", fill=(0, 0, 0))
        sheet.paste(image.convert("RGB").resize((144 * k, 32 * k), Image.NEAREST), (x, y + 12))
    sheet.save(path)


def write_pal(path, colors):
    path.write_bytes(("\r\n".join(["JASC-PAL", "0100", "16"] + ["%d %d %d" % c for c in colors]) + "\r\n").encode())


def block(path, mark, lines, before=None, after=None):
    """Replaces the marked block, or puts it in front of `before` or behind `after` the first time."""
    text = path.read_text()
    new = f"// ditto:johto_people{mark} begin (make_johto_people_objects.py)\n" + "\n".join(lines) + \
          f"\n// ditto:johto_people{mark} end\n"
    pat = rf"// ditto:johto_people{mark} begin.*?// ditto:johto_people{mark} end\n"
    if re.search(pat, text, re.S):
        text = re.sub(pat, lambda m: new, text, flags=re.S)
    elif before:
        assert before in text, (path, before)
        text = text.replace(before, new + before, 1)
    elif after:
        assert after in text, (path, after)
        text = text.replace(after, after + new, 1)
    else:
        text = text.rstrip("\n") + "\n" + new
    path.write_text(text)


def wire():
    names = list(PEOPLE_DEFS)
    ids, prev = [], "OBJ_EVENT_GFX_JOHTO_MONS_END"
    for n in names:
        ids.append(f"#define {const(n)} ({prev} + {0 if not ids else 1})")
        prev = const(n)
    header = REPO / "include/constants/event_objects.h"
    block(header, "", ids + [f"#define NUM_OBJ_EVENT_GFX ({prev} + 1)"],
          "\n// These are dynamic object gfx ids.")
    move = REPO / "src/event_object_movement.c"
    tags = []
    for k, n in enumerate(NEW_PALS):
        tags += [f"#define OBJ_EVENT_PAL_TAG_JOHTO_{n.upper()} 0x{0x1160 + 2 * k:X}",
                 f"#define OBJ_EVENT_PAL_TAG_JOHTO_{n.upper()}_REFLECTION 0x{0x1161 + 2 * k:X}"]
    block(move, "_tags", tags, "#define OBJ_EVENT_PAL_TAG_NONE ")
    block(move, "_palettes", [f"    {{gObjectEventPal_Johto{n}{r}, OBJ_EVENT_PAL_TAG_JOHTO_{n.upper()}{s}}},"
                              for n in NEW_PALS for r, s in (("", ""), ("Reflection", "_REFLECTION"))],
          after="// ditto:kanto_palettes end\n")  # outside FireRed's block, which its tool rewrites
    block(move, "_reflections", [f"    {{OBJ_EVENT_PAL_TAG_JOHTO_{n.upper()}, OBJ_EVENT_PAL_TAG_JOHTO_{n.upper()}_REFLECTION}},"
                                 for n in NEW_PALS],
          "    {OBJ_EVENT_PAL_TAG_NONE, OBJ_EVENT_PAL_TAG_NONE},")
    block(OBJ / "object_event_graphics.h", "", [
        f'const u32 gObjectEventPic_JohtoPerson{n}[] = INCGFX_U32("{OUT}{const(n)[len("OBJ_EVENT_GFX_JOHTO_"):].lower()}.png", '
        f'".4bpp", "-mwidth 2 -mheight 4");' for n in names] + [
        f'const u16 gObjectEventPal_Johto{n}{r}[] = INCGFX_U16("graphics/object_events/palettes/johto_{n.lower()}{f}.pal", ".gbapal");'
        for n in NEW_PALS for r, f in (("", ""), ("Reflection", "_reflection"))])
    block(OBJ / "object_event_pic_tables.h", "", [
        f"static const struct SpriteFrameImage sPicTable_JohtoPerson{n}[] = {{\n" +
        "".join(f"    overworld_frame(gObjectEventPic_JohtoPerson{n}, 2, 4, {i}),\n" for i in range(9)) + "};"
        for n in names])
    pointers = OBJ / "object_event_graphics_info_pointers.h"
    block(pointers, "_extern", [f"extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_JohtoPerson{n};" for n in names],
          "const struct ObjectEventGraphicsInfo *const gObjectEventGraphicsInfoPointers")
    block(pointers, "", [f"    [{const(n)}] = &gObjectEventGraphicsInfo_JohtoPerson{n}," for n in names], "};\n")
    block(OBJ / "object_event_graphics_info.h", "", [f"""const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_JohtoPerson{n} = {{
    .tileTag = TAG_NONE,
    .paletteTag = {PAL_TAGS[PEOPLE_DEFS[n]["pal"]]},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 256,
    .width = 16,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_1,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .disableReflectionPaletteLoad = FALSE,
    .tracks = TRACKS_FOOT,
    .oam = &gObjectEventBaseOam_16x32,
    .subspriteTables = sOamTables_16x32,
    .anims = sAnimTable_Standard,
    .images = sPicTable_JohtoPerson{n},
    .affineAnims = gDummySpriteAffineAnimTable,
}};""" for n in names])


def main():
    pictures = {name: build(name, spec) for name, spec in PEOPLE_DEFS.items()}
    if "--preview" in sys.argv:
        preview(sys.argv[sys.argv.index("--preview") + 1], pictures)
        if "--only-preview" in sys.argv:
            return
    (REPO / OUT).mkdir(exist_ok=True)
    for name, image in pictures.items():
        image.save(REPO / OUT / f"{const(name)[len('OBJ_EVENT_GFX_JOHTO_'):].lower()}.png")
    for name in NEW_PALS:
        write_pal(PALS / f"johto_{name.lower()}.pal", palette(name))
        write_pal(PALS / f"johto_{name.lower()}_reflection.pal", reflect(palette(name)))
    wire()
    print(f"{len(pictures)} people written")


if __name__ == "__main__":
    main()
