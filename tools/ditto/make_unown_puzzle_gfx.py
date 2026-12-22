#!/usr/bin/env python3
"""Writes graphics/unown_puzzle/*.png (the four Ruins of Alph sliding-panel pictures, 96x96, 16-colour) from Crystal's
48x48 pictures (gfx/unown_puzzle/), doubled as Crystal's own loader does. Palette index 1 is the lightest shade.
usage: make_unown_puzzle_gfx.py <pokecrystal checkout>"""
import sys
from pathlib import Path
from PIL import Image

repo = Path(__file__).resolve().parents[2]
src = Path(sys.argv[1]) / "gfx/unown_puzzle"
for name in ("kabuto", "omanyte", "aerodactyl", "hooh"):
    im = Image.open(src / f"{name}.png").convert("L").resize((96, 96), Image.NEAREST)
    out = Image.new("P", (96, 96))
    pal = [0, 0, 0, 248, 240, 208, 200, 168, 120, 128, 96, 64, 48, 32, 24]
    out.putpalette(pal + [0] * (48 - len(pal)))
    out.putdata([1 + 3 - round(v / 85) for v in im.getdata()])
    out.save(repo / f"graphics/unown_puzzle/{name}.png", bits=4)
