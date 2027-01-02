"""art/cave_rocks.png: the loose rocks of FireRed's caves without the floor they are drawn on, so one can
stand in water. A row a look (rules_cave.LOOKS), columns 282, 283, 29F.

    python3 tools/ditto/johto_retile/make_cave_art.py
"""
import sys
from pathlib import Path

from PIL import Image

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parent))
sys.path.insert(0, str(HERE))
import retile_johto as R  # noqa: E402
from rules_cave import LOOKS, ROCKS  # noqa: E402


def main():
    tok = R.Tokens("General", {})
    out = Image.new("RGBA", (16 * len(ROCKS), 16 * len(LOOKS)), (0, 0, 0, 0))
    for row, (tiles, _, _) in enumerate(LOOKS.values()):
        floor = R.paint([tok.pic(f"{tiles}:281")], 1, 1).load()
        for col, ident in enumerate(ROCKS):
            rock = R.paint([tok.pic(f"{tiles}:{ident}")], 1, 1).load()
            # the floor is what can be reached from the edge without crossing the rock
            same = {(x, y) for y in range(16) for x in range(16) if rock[x, y] == floor[x, y]}
            todo, out_of = [p for p in same if 0 in p or 15 in p], set()
            while todo:
                x, y = todo.pop()
                if (x, y) not in out_of:
                    out_of.add((x, y))
                    todo += [p for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)) if p in same]
            for y in range(16):
                for x in range(16):
                    if (x, y) not in out_of:
                        out.putpixel((col * 16 + x, row * 16 + y), rock[x, y] + (255,))
    (HERE / "art").mkdir(exist_ok=True)
    out.save(HERE / "art/cave_rocks.png")


if __name__ == "__main__":
    main()
