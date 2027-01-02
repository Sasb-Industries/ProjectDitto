#!/usr/bin/env python3
"""Photograph maps from inside the running game.

    python3 tools/ditto/tour.py NewBarkTown Route29        # the whole of each map, in as few screens as cover it
    python3 tools/ditto/tour.py Route29:30,12 Route29:3,7  # the screen around a tile
    python3 tools/ditto/tour.py --hour 22 NewBarkTown      # at night (default: 12)
    python3 tools/ditto/tour.py --out DIR --max 8 ...      # DIR directly under build/ (default build/tour)

Writes one picture per map, DIR/<Map>.png: the screens put back where they belong on the map, so it can be
held against `retile_johto.py --show`. People stand where they stand in a new game. Spots given by hand
are saved as DIR/<Map>_<x>_<y>.png. Needs the ROM built with test hooks (test/README.md).
"""
import argparse
import concurrent.futures
import json
import shutil
import struct
import sys
import tempfile
from pathlib import Path

from PIL import Image

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools/ditto/test"))
import run  # noqa: E402


def layout_of(m):
    j = json.loads((REPO / "data/maps" / m / "map.json").read_text())
    l = next(l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l.get("id") == j["layout"])
    cells = struct.unpack(f"<{l['width'] * l['height']}H", (REPO / l["blockdata_filepath"]).read_bytes())
    return j, l["width"], l["height"], cells


def cover(m, limit):
    """Standable tiles whose screens together show the map (greedy)."""
    j, w, h, cells = layout_of(m)
    warps = {(e["x"], e["y"]) for e in j.get("warp_events") or []} | {(e["x"], e["y"]) for e in j.get("coord_events") or []}
    stand = [(x, y) for y in range(h) for x in range(w) if not cells[y * w + x] & 0xC00 and (x, y) not in warps]
    views = {(x, y): {(i, k) for i in range(max(0, x - 7), min(w, x + 8)) for k in range(max(0, y - 4), min(h, y + 5))}
             for x, y in stand[::max(1, len(stand) // 400)]}
    left, out = set(range(w * h)), []
    left = {(i % w, i // w) for i in left}
    while views and len(out) < limit:
        best = max(views, key=lambda p: len(views[p] & left))
        if len(views[best] & left) < 6:
            break
        left -= views[best]
        out.append(best)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("maps", nargs="+")
    ap.add_argument("--hour", type=int, default=12)
    ap.add_argument("--max", type=int, default=40)
    ap.add_argument("--out", default="build/tour")
    a = ap.parse_args()
    out = (REPO / a.out).resolve()
    out.mkdir(parents=True, exist_ok=True)
    spots = []
    for text in a.maps:
        m, _, at = text.partition(":")
        spots += [(m, tuple(int(v) for v in at.split(",")), True)] if at else [(m, p, False) for p in cover(m, a.max)]
    for f in out.glob("raw_*.png"):
        f.unlink()

    def play(m):
        """One map in an emulator of its own, so that one that gets stuck costs no other."""
        lua = ["test(function()", "newgame()", "setflag(C.FLAG_SYS_POKEMON_GET)", "setflag(C.FLAG_HIDE_MAP_NAME_POPUP)",
               "givemon(C.SPECIES_MEWTWO, 100)", f"kclkSet(1, {a.hour})", "kjtBeatAll()", "repel()"]
        const = json.loads((REPO / "data/maps" / m / "map.json").read_text())["id"]
        for n, (x, y), _ in spots:
            if n == m:
                lua.append(f'if pcall(warp, C.{const}, {x}, {y}) then wait(20); shot("raw_{m}_{x}_{y}") else log("no {m} {x},{y}") end')
        lua.append("end)")
        with tempfile.TemporaryDirectory() as d:
            (Path(d) / f"tour_{m}.lua").write_text("\n".join(lua))
            rom = Path(d) / "tour.gba"
            shutil.copy(run.ROM, rom)
            return run.run(Path(d) / f"tour_{m}.lua", out, rom)[1]

    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        lines = [l for part in pool.map(play, dict.fromkeys(s[0] for s in spots)) for l in part]
    print("\n".join(l for l in lines if not l.startswith("DONE")))
    for m in dict.fromkeys(s[0] for s in spots):
        mine = [s for s in spots if s[0] == m and (out / f"raw_{m}_{s[1][0]}_{s[1][1]}.png").exists()]
        for _, (x, y), single in mine:
            if single:
                (out / f"raw_{m}_{x}_{y}.png").replace(out / f"{m}_{x}_{y}.png")
                print(out / f"{m}_{x}_{y}.png")
        mine = [s for s in mine if not s[2]]
        if not mine:
            continue
        _, w, h, _ = layout_of(m)
        big = Image.new("RGB", ((w + 14) * 16, (h + 10) * 16), (255, 0, 255))
        for _, (x, y), _ in mine:
            f = out / f"raw_{m}_{x}_{y}.png"
            big.paste(Image.open(f).convert("RGB"), (x * 16, y * 16 + 8))  # the player's tile is at (112, 72)
            f.unlink()
        big.crop((7 * 16, 5 * 16, (7 + w) * 16, (5 + h) * 16)).save(out / f"{m}.png")
        print(out / f"{m}.png", f"{len(mine)} screens")


if __name__ == "__main__":
    main()
