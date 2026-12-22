#!/usr/bin/env python3
"""Draws the egg incubator's overworld sprite (our own drawing) in the NPC 3 palette, which it
takes from the Johto fruit tree. Run from the repository root."""
from PIL import Image

PICS = "graphics/object_events/pics/misc/"
# K black, W white, G glass, D glass shadow, N dark steel, R red, M dark red, E egg shade, . clear
COLOURS = {".": 0, "E": 2, "G": 5, "D": 6, "N": 7, "R": 11, "M": 12, "W": 14, "K": 15}
ART = [
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    "................",
    ".....KKKKKK.....",
    "...KKNNNNNNKK...",
    "..KGWWGGGGGGDK..",
    ".KGWGGGKKGGGGDK.",
    ".KGWGGKWWKGGGDK.",
    ".KGGGKWWWEKGGDK.",
    ".KGGGKWRWEKGGDK.",
    ".KGGKWWWWWEKGDK.",
    ".KGGKWWWWREKGDK.",
    ".KGGGKWWWEKGGDK.",
    ".KDGGGKKKKGGDDK.",
    "KNNNNNNNNNNNNNNK",
    "KRRRRRRRRRRRRRRK",
    "KRWWRRRRRRKKRRMK",
    "KRRRRRRRRRKKRMMK",
    "KMMMMMMMMMMMMMMK",
    ".KKKKKKKKKKKKKK.",
    "..KK........KK..",
]


def main():
    assert len(ART) == 32 and all(len(row) == 16 for row in ART)
    image = Image.new("P", (16, 32))
    image.putpalette(Image.open(PICS + "johto_fruit_tree.png").getpalette())
    image.putdata([COLOURS[c] for row in ART for c in row])
    image.save(PICS + "ditto_incubator.png", bits=4)


if __name__ == "__main__":
    main()
