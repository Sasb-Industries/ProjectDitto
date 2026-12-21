#!/usr/bin/env python3
"""Stitch a region's outdoor maps into one overhead picture.

Starting from a seed map, follows every map connection (map.json "connections"), places each
map at its tile offset and renders it with render_map.py's renderer. Maps joined only by warps
(caves, buildings) are not included: this is the overworld as the player sees it scroll.

  python3 tools/ditto/render_world.py <SeedMap> out.png [--px N] [--json places.json]

--px is the size of one tile in the output (default 4; the game's own is 16).
--json writes each placed map's rectangle in output pixels: {"MapName": [x, y, w, h], ...}.

Seeds: LittlerootTown (Hoenn), PalletTown (Kanto), NewBarkTown (Johto).
"""
import argparse
import json
import sys
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import render_map  # noqa: E402

REPO = render_map.REPO


def all_maps():
    by_id = {}
    for p in (REPO / "data/maps").glob("*/map.json"):
        m = json.loads(p.read_text())
        by_id[m["id"]] = (p.parent.name, m)
    return by_id


def place(seed):
    """Return {name: (x, y, w, h)} in tiles, following connections from the seed."""
    by_id = all_maps()
    layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"]}
    by_name = {name: m for name, m in by_id.values()}

    def size(m):
        l = layouts[m["layout"]]
        return l["width"], l["height"]

    placed = {seed: (0, 0) + size(by_name[seed])}
    todo = [seed]
    while todo:
        name = todo.pop()
        x, y, w, h = placed[name]
        for c in by_name[name].get("connections") or []:
            if c["map"] not in by_id or c["direction"] not in ("up", "down", "left", "right"):
                continue
            other, om = by_id[c["map"]]
            if other in placed:
                continue
            ow, oh = size(om)
            off = c["offset"]
            if c["direction"] == "up":
                pos = (x + off, y - oh)
            elif c["direction"] == "down":
                pos = (x + off, y + h)
            elif c["direction"] == "left":
                pos = (x - ow, y + off)
            else:
                pos = (x + w, y + off)
            placed[other] = pos + (ow, oh)
            todo.append(other)
    return placed, by_name, layouts


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("seed")
    ap.add_argument("out")
    ap.add_argument("--px", type=int, default=4)
    ap.add_argument("--json")
    ap.add_argument("--sea", default="56,104,168", help="background colour r,g,b")
    args = ap.parse_args()

    placed, by_name, layouts = place(args.seed)
    minx = min(p[0] for p in placed.values())
    miny = min(p[1] for p in placed.values())
    maxx = max(p[0] + p[2] for p in placed.values())
    maxy = max(p[1] + p[3] for p in placed.values())
    px = args.px
    world = Image.new("RGB", ((maxx - minx) * px, (maxy - miny) * px), tuple(int(v) for v in args.sea.split(",")))
    rects = {}
    for i, (name, (x, y, w, h)) in enumerate(sorted(placed.items())):
        img = render_map.render(layouts[by_name[name]["layout"]], None)
        if px != 16:
            img = img.resize((w * px, h * px), Image.BOX)
        world.paste(img, ((x - minx) * px, (y - miny) * px))
        rects[name] = [(x - minx) * px, (y - miny) * px, w * px, h * px]
        print(f"{i + 1}/{len(placed)} {name}", flush=True)
    world.save(args.out)
    if args.json:
        Path(args.json).write_text(json.dumps(rects, indent=1))
    print(f"{args.out}: {world.width}x{world.height}, {len(placed)} maps")


if __name__ == "__main__":
    main()
