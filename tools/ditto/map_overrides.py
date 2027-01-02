"""Hand-made changes to imported maps, re-applied by the importers on every run.

import_frlg.py and import_crystal.py rewrite layouts (map.bin) and warps each time
they run, so a change made by hand to those would be lost. Changes that must
survive go here instead. Both importers apply this file after generating a
layout or a map's warps; edit it, not the generated files, then apply the same
change to the generated file by hand (or re-run the importer).

Keys are map or layout folder names (data/maps/<Name>, data/layouts/<Name>).
"""

# --------------------------------------------------------------- the Kanto-Johto link
# As in Gold/Silver/Crystal: Route 22's west end leads into the Pokemon League
# reception gate (Crystal's VictoryRoadGate), which opens onto Route 26 (south)
# and Route 28 (west). Route 22 gets a FireRed side-entry gatehouse at the west
# end of its lower path, built from the gatehouse on FireRed's Route 8; its east
# doorway (7,17) is a west arrow warp into the gate's Route 22 exit.

# Rectangles of metatiles written over an imported layout. Each entry is either
#   ("tiles", x, y, rows)       rows of raw map.bin values (metatile | collision << 10 | elevation << 12)
#   ("wall", x, y, width, height)  keep the metatiles, set collision to impassable
LAYOUT_PATCHES = {
    "Route22": [
        # cliff above the gatehouse ends one row higher; nook of grass beside it
        ("tiles", 0, 13, [[0x0479, 0x047A, 0x3010, 0x3011]]),
        # the gatehouse (FireRed Route 8, x 0-7, y 7-11), replacing the cliff and the
        # west end of the ledge and lower path
        ("tiles", 0, 14, [
            [0x04E7, 0x0444, 0x0445, 0x0445, 0x0445, 0x0445, 0x0446, 0x04E7],
            [0x318D, 0x044C, 0x044D, 0x044D, 0x044D, 0x044D, 0x044E, 0x318E],
            [0x3138, 0x0583, 0x0584, 0x0584, 0x0584, 0x0584, 0x0585, 0x313C],
            [0x3140, 0x05B6, 0x05B5, 0x05B5, 0x05B5, 0x05B5, 0x05B7, 0x3144],
            [0x3148, 0x0464, 0x0465, 0x0465, 0x0465, 0x0465, 0x0466, 0x314C],
        ]),
        # the cliff below the lower path now runs straight under the gatehouse
        ("tiles", 0, 19, [[0x0469] * 4, [0x046C] * 4]),
    ],
    # The Rock Climb gate into Victory Road. A rock face three tiles tall (FireRed's
    # mountain top edge, interior and bottom face) is drawn across the foot of the badge
    # gate, x 8-18, y 62-64, between the stone walls on either side. Everything north of
    # it, both Victory Road doors and Indigo Plateau included, is reached only by climbing
    # it where the gate's path meets it (x 13 and 14; see src/data/ditto_rock_climb_spots.h).
    # The path through the gate now ends one row higher, at y 61.
    "Route23": [
        ("tiles", 12, 61, [[0x3291, 0x3292, 0x3293]]),
        ("tiles", 8, 62, [[0x0469] * 11, [0x0471] * 11, [0x0479] * 11]),
    ],
    # The League gate's north door led to Crystal's Victory Road; here it would warp onto
    # itself. Its two door tiles become walls, and a sign on them says it is sealed.
    "VictoryRoadGate": [
        ("wall", 9, 0, 2, 1),
    ],
}

# Route 27 (Sasha, 2027-01-02: Kanto to Johto is a dead end without WATERFALL, both ways). Crystal's one-way
# ledges at (30,8), west, and (31..35,9), south, let a player from Kanto land east of Tohjo Falls, hop down
# and walk to New Bark. They become solid cliff (a plateau edge), so Tohjo Falls is the only way through.
LAYOUT_PATCHES["Route27"] = [
    ("tiles", 30, 8, [[0x0471]]),
    ("tiles", 30, 9, [[0x0477, 0x0478, 0x0478, 0x0478, 0x0478, 0x047A]]),
]

# Navel Rock's top room: a ridge of rock shuts off the way east, to the stairs down to the Base. It is
# climbed with ROCK CLIMB (src/data/ditto_rock_climb_spots.h). Three Strength boulders shut off the way
# west, to the summit (objects in the map, not tiles).
LAYOUT_PATCHES["Kanto_NavelRock_Fork"] = [("tiles", 20, 1, [[0x0690, 0x0692]] * 3)]

# The New Bark bedroom: Crystal draws the bed there through its decoration system, which is not
# imported, so the feathery bed is put back where Crystal places it (top and bottom half, solid).
LAYOUT_PATCHES["PlayersHouse2F"] = [("tiles", 0, 4, [[0x0421], [0x0422]])]

# Seafoam B4F: the ladder up to ARTICUNO's ice ledge (10-11, 4) becomes two rough boulders to
# climb with ROCK CLIMB, straight out of the water below them (route.md, leg 4; Sasha, 2026-12-21).
for _layout in ("SeafoamIslands_B4F", "SeafoamIslands_B4F_CurrentStopped"):
    LAYOUT_PATCHES[_layout] = [("tiles", 10, 4, [[0x0682, 0x0682], [0x1123, 0x1123]])]

# Warps added after a map's imported warps, so imported warp ids stay stable.
EXTRA_WARPS = {
    "Route22": [
        {"x": 7, "y": 17, "elevation": 0, "dest_map": "MAP_VICTORY_ROAD_GATE", "dest_warp_id": "0"},  # warp 2
    ],
}

# Imported warps whose destination is replaced: (map, warp index) -> (dest_map, dest_warp_id).
WARP_DESTINATIONS = {
    # the gate's Route 22 exit pointed at Crystal's Route 22, which is not imported
    ("VictoryRoadGate", 0): ("MAP_ROUTE22", "2"),
    ("VictoryRoadGate", 1): ("MAP_ROUTE22", "2"),
    # FireRed's elevators leave by the dynamic warp, which the floor menu sets (area 4)
    ("CeladonCity_DepartmentStore_Elevator", 0): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    ("CeladonCity_DepartmentStore_Elevator", 1): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    ("RocketHideout_Elevator", 0): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    ("RocketHideout_Elevator", 1): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    # Pokemon Mansion: FireRed's landing pads on 1F (19,22), (20,22) and 2F (27,17), where a fall
    # from a 3F hole ends, are warp events whose own destination is the hole they came from
    # (3F (18,18), (19,18), (23,18)). Those holes became step-on warps with a wall below, which
    # push a player arriving on them into the wall. Nothing walks onto a pad (a pad is plain
    # floor), so the pads now lead to 3F's staircase landing at (11,11) instead.
    ("PokemonMansion_1F", 7): ("MAP_POKEMON_MANSION_3F", "2"),
    ("PokemonMansion_1F", 8): ("MAP_POKEMON_MANSION_3F", "2"),
    ("PokemonMansion_2F", 4): ("MAP_POKEMON_MANSION_3F", "2"),
    # Trainer Tower's elevator (it warped to itself and trapped the player)
    ("TrainerTower_Elevator", 0): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    # the Silph Co. elevator (area 6)
    ("SilphCo_Elevator", 0): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    # Goldenrod Dept. Store's elevator (Johto area 3), same idea
    ("GoldenrodDeptStoreElevator", 0): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
    ("GoldenrodDeptStoreElevator", 1): ("MAP_DYNAMIC", "WARP_ID_DYNAMIC"),
}


# --------------------------------------------------------------- railway: Saffron station
# The Goldenrod-Saffron-Mauville railway (docs/ditto/route.md). FireRed's Saffron
# has no station; Crystal's stood in the north-west of the city. The doorless
# house at the west end of the north-west row (x 17-20, y 10-14) gets the front
# of its neighbour, Copycat's house (x 21-24), so it has a door at (18, 14).
# That door is Saffron warp 15, into SaffronCity_RailwayStation (a hand-made map
# in gMapGroup_DittoRailway, not touched by the importer).
LAYOUT_PATCHES["SaffronCity"] = [
    ("tiles", 17, 13, [
        [0x06BE, 0x06BF, 0x06AF],
        [0x06AE, 0x0684, 0x068C],
    ]),
]
EXTRA_WARPS["SaffronCity"] = [
    {"x": 18, "y": 14, "elevation": 0, "dest_map": "MAP_SAFFRON_CITY_RAILWAY_STATION", "dest_warp_id": "0"},  # warp 15
]


# Overworld weather (decided 2026-12-21). Rain, sandstorm and snow carry into battle
# (snow starts hail); ash does not.
MAP_WEATHER = {
    "LakeOfRage": "WEATHER_RAIN",
    "Route33": "WEATHER_RAIN",
    "SevenIsland_SevaultCanyon": "WEATHER_SANDSTORM",
    "SilverCaveOutside": "WEATHER_SNOW",
    "FourIsland_IcefallCave_Entrance": "WEATHER_SNOW",
    "MtEmber_Exterior": "WEATHER_VOLCANIC_ASH",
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
    # Crystal's Pokémon Centers have stairs to a cable club floor that does not exist here (the attendant
    # is on the ground floor): a warp onto itself, always the last one. The stairs are drawn as floor.
    if name.endswith("Pokecenter1F") and len(warps) > 2 and warps[-1]["dest_warp_id"] == str(len(warps) - 1):
        warps.pop()
    return warps
