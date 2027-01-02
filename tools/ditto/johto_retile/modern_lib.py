"""Helpers of make_modern_art.py: 16x16 cells cut from FireRed's metatiles or drawn in their colours,
saved as a sheet (art/<name>.png) with an alias for every cell (<name>.inc: '<prefix>.<cell>')."""
import functools
import sys
from pathlib import Path

from PIL import Image, ImageDraw

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[0]))
import retile_johto as r  # noqa: E402

CLEAR = (0, 0, 0, 0)


@functools.lru_cache(maxsize=None)
def tokens(base):
    return r.Tokens(base)


def pic(tok, base="Building"):
    """A FireRed metatile (or any token) as a 16x16 picture."""
    return r.paint([tokens(base).pic(tok)], 1, 1).convert("RGBA")


def upper(tok, base="Building"):
    """Only what the metatile draws in its upper layer, see-through elsewhere."""
    p = tokens(base).pic(tok)
    im = Image.new("RGBA", (16, 16), CLEAR)
    for n, q in enumerate(p.hi):
        ox, oy = n % 2 * 8, n // 2 * 8
        for k, c in enumerate(q.px):
            if c is not None:
                im.putpixel((ox + k % 8, oy + k // 8), r.c24(c) + (255,))
    return im


def cell(colour=None):
    return Image.new("RGBA", (16, 16), colour + (255,) if colour else CLEAR)


def join(top, bottom, at=8):
    """The top rows of one cell over the bottom rows of another."""
    im = top.copy()
    im.paste(bottom.crop((0, at, 16, 16)), (0, at))
    return im


def sides(left, right, at=8):
    im = left.copy()
    im.paste(right.crop((at, 0, 16, 16)), (at, 0))
    return im


def without(im, colours):
    """The picture with these colours see-through."""
    colours = {c[:3] for c in colours}
    out = im.copy()
    out.putdata([CLEAR if p[:3] in colours else p for p in out.get_flattened_data()])
    return out


def colours(im):
    return {p[:3] for p in im.get_flattened_data() if p[3]}


def differs(im, ground):
    """What is drawn on the ground."""
    out = im.copy()
    out.putdata([CLEAR if a == b else a for a, b in zip(im.get_flattened_data(), ground.get_flattened_data())])
    return out


def over(base, *tops):
    im = base.copy()
    for t in tops:
        im.alpha_composite(t)
    return im


def rect(im, box, colour):
    ImageDraw.Draw(im).rectangle(box, fill=colour + (255,))


def box(im, b, fill, edge):
    ImageDraw.Draw(im).rectangle(b, fill=fill + (255,), outline=edge + (255,))


def line(im, xy, colour):
    ImageDraw.Draw(im).line(xy, fill=colour + (255,))


def dot(im, x, y, colour):
    im.putpixel((x, y), colour + (255,))


def art(im, x0, y0, rows, key):
    """Pixels by letter: rows of characters, '.' leaves the pixel."""
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch != "." and 0 <= x0 + x < im.width and 0 <= y0 + y < im.height:
                im.putpixel((x0 + x, y0 + y), key[ch] + (255,))


FONT = {
    "1": ["..#..", ".##..", "..#..", "..#..", "..#..", "..#..", ".###."],
    "2": [".###.", "#...#", "....#", "...#.", "..#..", ".#...", "#####"],
    "3": ["####.", "....#", "....#", ".###.", "....#", "....#", "####."],
    "4": ["...#.", "..##.", ".#.#.", "#..#.", "#####", "...#.", "...#."],
    "5": ["#####", "#....", "####.", "....#", "....#", "#...#", ".###."],
    "6": [".###.", "#....", "#....", "####.", "#...#", "#...#", ".###."],
    "B": ["####.", "#...#", "#...#", "####.", "#...#", "#...#", "####."],
    "F": ["#####", "#....", "#....", "####.", "#....", "#....", "#...."],
}


def text(im, x, y, s, colour):
    for n, ch in enumerate(s):
        art(im, x + n * 6, y, FONT[ch], {"#": colour})


class Sheet:
    """Named cells, eight to a row. A picture wider or taller than a cell becomes name_<column><row>."""

    def __init__(self, name, prefix):
        self.name, self.prefix, self.cells = name, prefix, []

    def add(self, name, im):
        if im.size == (16, 16):
            self.cells.append((name, im))
            return
        for j in range(im.height // 16):
            for i in range(im.width // 16):
                self.cells.append((f"{name}_{i}{j}", im.crop((i * 16, j * 16, i * 16 + 16, j * 16 + 16))))

    def save(self):
        out = Image.new("RGBA", (128, -(-len(self.cells) // 8) * 16), CLEAR)
        lines = [f"# Made by make_modern_art.py (art/{self.name}.png)."]
        for n, (name, im) in enumerate(self.cells):
            out.paste(im, (n % 8 * 16, n // 8 * 16))
            lines.append(f"alias {self.prefix}.{name} = art:{self.name}@{n % 8},{n // 8}")
        assert len({c[0] for c in self.cells}) == len(self.cells), "two cells of one name"
        out.save(HERE / "art" / f"{self.name}.png")
        (HERE / f"{self.name}.inc").write_text("\n".join(lines) + "\n")
        print(self.name, len(self.cells), "cells")
