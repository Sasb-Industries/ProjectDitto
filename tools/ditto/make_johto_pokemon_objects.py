#!/usr/bin/env python3
"""Overworld pictures for Johto's Pokemon that had no sprite at all: their own party icon
(graphics/pokemon/<name>/icon.png, first frame), moved down so it stands on its tile.

    python3 tools/ditto/make_johto_pokemon_objects.py

MILTANK (the MooMoo herd and the barn) was drawn as a Doduo and AMPHY (the Lighthouse) as a
Zigzagoon. Used by GFX_OVERRIDES in import_crystal_events.py."""

from pathlib import Path

from PIL import Image

REPO = Path(__file__).resolve().parents[2]
PICS = REPO / "graphics/object_events/pics/misc"
PALS = REPO / "graphics/object_events/palettes"
POKEMON = ["miltank", "ampharos"]
FLOOR = 30  # the row just under the feet


def main():
    for name in POKEMON:
        icon = Image.open(REPO / f"graphics/pokemon/{name}/icon.png")
        frame = icon.crop((0, 0, 32, 32))
        bottom = max(y for y in range(32) for x in range(32) if frame.getpixel((x, y)))
        out = Image.new("P", (32, 32), 0)
        out.putpalette(icon.getpalette())
        out.paste(frame.crop((0, 0, 32, bottom + 1)), (0, FLOOR - bottom - 1))
        out.save(PICS / f"johto_{name}.png")
        pal = icon.getpalette()[:48]
        lines = ["JASC-PAL", "0100", "16"] + ["%d %d %d" % tuple(pal[i:i + 3]) for i in range(0, 48, 3)]
        (PALS / f"johto_{name}.pal").write_bytes(("\r\n".join(lines) + "\r\n").encode())
        print("wrote", name)


if __name__ == "__main__":
    main()
