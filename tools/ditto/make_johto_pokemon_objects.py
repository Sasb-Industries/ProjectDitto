#!/usr/bin/env python3
"""Overworld pictures for Johto's Pokémon that Emerald and FireRed have no overworld sprite of: their own
party icons (graphics/pokemon/<name>/icon.png, both frames), moved down so they stand on their tile.

    python3 tools/ditto/make_johto_pokemon_objects.py

Writes the pictures, the palettes (the three the icons share, and a red one for the Lake of Rage's
GYARADOS) and the blocks marked ditto:johto_mons in include/constants/event_objects.h,
src/event_object_movement.c and src/data/object_events/. They look left; going right they are mirrored,
and they step with the icon's second frame. To add one, append it to POKEMON (never reorder: ids).
Used by crystal_gfx_map.py and by GFX_OVERRIDES in import_crystal_events.py."""

import re
from pathlib import Path

from PIL import Image

REPO = Path(__file__).resolve().parents[2]
PICS = REPO / "graphics/object_events/pics/misc"
PALS = REPO / "graphics/object_events/palettes"
OBJ = REPO / "src/data/object_events"
# name -> (species folder, palette)
POKEMON = {
    "Miltank": ("miltank", None), "Ampharos": ("ampharos", None), "RedGyarados": ("gyarados", "Red"),
    "Dragonite": ("dragonite", None), "Farfetchd": ("farfetchd", None), "Murkrow": ("murkrow", None),
    "Electrode": ("electrode", None), "Dratini": ("dratini", None), "Persian": ("persian", None),
    "Butterfree": ("butterfree", None), "Rattata": ("rattata", None),
}
RED = {(139, 123, 255): (222, 74, 65), (164, 197, 255): (255, 156, 131)}
FLOOR = 30  # the row just under the feet


def const(name):
    return re.sub(r"(?<=[a-z])(?=[A-Z])", "_", name).upper()


def block(path, mark, lines, before=None):
    """Replaces the marked block, or puts it in front of `before` the first time."""
    text = path.read_text()
    new = f"// ditto:johto_mons{mark} begin (make_johto_pokemon_objects.py)\n" + "\n".join(lines) + f"\n// ditto:johto_mons{mark} end\n"
    old = re.search(rf"// ditto:johto_mons{mark} begin.*?// ditto:johto_mons{mark} end\n", text, re.S)
    if old:
        text = text[:old.start()] + new + text[old.end():]
    else:
        assert text.count(before) >= 1, (path, before)
        text = text.replace(before, new + before, 1)
    path.write_text(text)


def main():
    table = (REPO / "src/pokemon_icon.c").read_text()
    use = {}
    for name, (species, special) in POKEMON.items():
        icon = Image.open(REPO / f"graphics/pokemon/{species}/icon.png")
        frame = icon.crop((0, 0, 32, 32))
        bottom = max(y for y in range(32) for x in range(32) if frame.getpixel((x, y)))
        out = Image.new("P", (64, 32), 0)
        out.putpalette(icon.getpalette())
        for n in range(2):
            out.paste(icon.crop((0, 32 * n, 32, 32 * n + bottom + 1)), (32 * n, FLOOR - bottom - 1))
        out.save(PICS / f"johto_{const(name).lower()}.png")
        use[name] = special or re.search(rf"\[SPECIES_{species.upper()}\] = (\d)", table).group(1)
        print(name, "palette", use[name])
    for pal in sorted(set(use.values())):
        src = (REPO / f"graphics/pokemon/icon_palettes/icon_palette_{0 if pal == 'Red' else pal}.pal").read_text().split("\n")[3:19]
        colors = [tuple(map(int, line.split())) for line in src]
        if pal == "Red":
            near = lambda c: next((v for k, v in RED.items() if sum(abs(a - b) for a, b in zip(k, c)) < 12), c)
            colors = [near(c) for c in colors]
        (PALS / f"johto_mon_{pal.lower()}.pal").write_bytes(
            ("\r\n".join(["JASC-PAL", "0100", "16"] + ["%d %d %d" % c for c in colors]) + "\r\n").encode())
    names, pals = list(POKEMON), sorted(set(use.values()))
    ids, prev = [], "OBJ_EVENT_GFX_DITTO_SKY_ROCK"
    for n in names:
        ids.append(f"#define OBJ_EVENT_GFX_JOHTO_{const(n)} ({prev} + 1)")
        prev = f"OBJ_EVENT_GFX_JOHTO_{const(n)}"
    # make_johto_people_objects.py numbers its pictures from MONS_END and defines NUM_OBJ_EVENT_GFX
    block(REPO / "include/constants/event_objects.h", "", ids + [f"#define OBJ_EVENT_GFX_JOHTO_MONS_END ({prev} + 1)"])
    move = REPO / "src/event_object_movement.c"
    block(move, "_tags", [f"#define OBJ_EVENT_PAL_TAG_JOHTO_MON_{p.upper()} 0x{0x1151 + k:X}" for k, p in enumerate(pals)])
    block(move, "_palettes", [f"    {{gObjectEventPal_JohtoMon{p}, OBJ_EVENT_PAL_TAG_JOHTO_MON_{p.upper()}}}," for p in pals])
    block(OBJ / "object_event_graphics.h", "", [
        f'const u32 gObjectEventPic_Johto{n}[] = INCGFX_U32("graphics/object_events/pics/misc/johto_{const(n).lower()}.png", ".4bpp", "-mwidth 4 -mheight 4");'
        for n in names] + [
        f'const u16 gObjectEventPal_JohtoMon{p}[] = INCGFX_U16("graphics/object_events/palettes/johto_mon_{p.lower()}.pal", ".gbapal");' for p in pals])
    block(OBJ / "object_event_pic_tables.h", "", [
        f"static const struct SpriteFrameImage sPicTable_Johto{n}[] = {{\n    overworld_frame(gObjectEventPic_Johto{n}, 4, 4, 0),\n"
        f"    overworld_frame(gObjectEventPic_Johto{n}, 4, 4, 1),\n}};" for n in names])
    block(OBJ / "object_event_graphics_info_pointers.h", "_extern", [f"extern const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Johto{n};" for n in names])
    block(OBJ / "object_event_graphics_info_pointers.h", "", [f"    [OBJ_EVENT_GFX_JOHTO_{const(n)}] = &gObjectEventGraphicsInfo_Johto{n}," for n in names])
    anims, rows = [], []
    for flip, side in (("", "Left"), (", .hFlip = TRUE", "Right")):
        anims.append(f"static const union AnimCmd sAnim_JohtoMonStand{side}[] = {{ ANIMCMD_FRAME(0, 16{flip}), ANIMCMD_JUMP(0) }};")
        for speed, t in (("", 8), ("Fast", 4)):
            anims.append(f"static const union AnimCmd sAnim_JohtoMonGo{speed}{side}[] = {{ ANIMCMD_FRAME(1, {t}{flip}), ANIMCMD_FRAME(0, {t}{flip}), ANIMCMD_JUMP(0) }};")
    for way in ("SOUTH", "NORTH", "WEST", "EAST"):
        side = "Right" if way == "EAST" else "Left"
        rows.append(f"    [ANIM_STD_FACE_{way}] = sAnim_JohtoMonStand{side},")
        for go, speed in (("GO", ""), ("GO_FAST", "Fast"), ("GO_FASTER", "Fast"), ("GO_FASTEST", "Fast")):
            rows.append(f"    [ANIM_STD_{go}_{way}] = sAnim_JohtoMonGo{speed}{side},")
    block(OBJ / "object_event_anims.h", "", anims + ["static const union AnimCmd *const sAnimTable_JohtoMon[] = {"] + rows + ["};"],
          "static const union AnimCmd *const sAnimTable_HoOh[] = {")
    block(OBJ / "object_event_graphics_info.h", "", [f"""const struct ObjectEventGraphicsInfo gObjectEventGraphicsInfo_Johto{n} = {{
    .tileTag = TAG_NONE,
    .paletteTag = OBJ_EVENT_PAL_TAG_JOHTO_MON_{use[n].upper()},
    .reflectionPaletteTag = OBJ_EVENT_PAL_TAG_NONE,
    .size = 512,
    .width = 32,
    .height = 32,
    .paletteSlot = PALSLOT_NPC_1,
    .shadowSize = SHADOW_SIZE_M,
    .inanimate = FALSE,
    .disableReflectionPaletteLoad = FALSE,
    .tracks = TRACKS_NONE,
    .oam = &gObjectEventBaseOam_32x32,
    .subspriteTables = sOamTables_32x32,
    .anims = sAnimTable_JohtoMon,
    .images = sPicTable_Johto{n},
    .affineAnims = gDummySpriteAffineAnimTable,
}};""" for n in names])


if __name__ == "__main__":
    main()
