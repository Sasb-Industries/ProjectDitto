"""Hand-made changes to imported maps, re-applied by the importers on every run.

import_frlg.py and import_crystal.py rewrite layouts (map.bin) and warps each time
they run, so a change made by hand to those would be lost. Changes that must
survive go here instead. Both importers apply this file after generating a
layout or a map's warps; edit it, not the generated files, then apply the same
change to the generated file by hand (or re-run the importer).

Keys are map or layout folder names (data/maps/<Name>, data/layouts/<Name>).
"""

# Rectangles of metatiles written over an imported layout. Each entry is either
#   ("tiles", x, y, rows)       rows of raw map.bin values (metatile | collision << 10 | elevation << 12)
#   ("wall", x, y, width, height)  keep the metatiles, set collision to impassable
LAYOUT_PATCHES = {
}

# Warps added after a map's imported warps, so imported warp ids stay stable.
EXTRA_WARPS = {
}

# Imported warps whose destination is replaced: (map, warp index) -> (dest_map, dest_warp_id).
WARP_DESTINATIONS = {
}


def patch_layout(name, cells, width):
    """Apply LAYOUT_PATCHES[name] to a layout's list of map.bin values, in place."""
    height = len(cells) // width
    for patch in LAYOUT_PATCHES.get(name, []):
        if patch[0] == "tiles":
            _, x, y, rows = patch
            area = [(x + dx, y + dy, v) for dy, row in enumerate(rows) for dx, v in enumerate(row)]
        elif patch[0] == "wall":
            _, x, y, w, h = patch
            area = [(x + dx, y + dy, None) for dy in range(h) for dx in range(w)]
        else:
            raise SystemExit(f"map_overrides: unknown patch kind {patch[0]!r} for {name}")
        for cx, cy, v in area:
            if not (0 <= cx < width and 0 <= cy < height):
                raise SystemExit(f"map_overrides: patch for {name} reaches ({cx}, {cy}), outside {width}x{height}")
            i = cy * width + cx
            cells[i] = v if v is not None else (cells[i] & ~(3 << 10)) | (1 << 10)
    return cells


def patch_warps(name, warps):
    """Apply WARP_DESTINATIONS and EXTRA_WARPS to a map's list of warp dicts, in place."""
    for (m, i), (dest_map, dest_id) in WARP_DESTINATIONS.items():
        if m == name:
            if i >= len(warps):
                raise SystemExit(f"map_overrides: {name} has no warp {i}")
            warps[i]["dest_map"], warps[i]["dest_warp_id"] = dest_map, dest_id
    warps.extend(dict(w) for w in EXTRA_WARPS.get(name, []))
    return warps
