#!/usr/bin/env python3
"""Compares the Pokedex's PLACES lists, read from the running game, with the encounter tables.

Run the test first:  python3 tools/ditto/test/run.py kdex_places_all
Usage: check_dex_places.py [kdex_places.txt]    (default build/ditto-test/kdex_places.txt)
The expected rows are worked out in Python (export_dex_sheet.wild_rows), not by the game's code."""
import sys
from collections import Counter
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dex  # noqa: E402
import check_dex_pages  # noqa: E402
import export_dex_sheet as sheet  # noqa: E402
import gen_dex_places  # noqa: E402

METHODS = ["Walking", "Surfing", "Rock Smash", "Old Rod", "Good Rod", "Super Rod", "Diving", "Any rod",
           "Headbutt, most trees", "Headbutt, rare trees"]


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else sheet.REPO / "build/ditto-test/kdex_places.txt"
    names = {v: k[8:] for k, v in check_dex_pages.SPECIES.items()}
    places = gen_dex_places.build()
    shown = Counter()
    for line in path.read_text().splitlines():
        sp, place, method, morning, day, night, low, high = map(int, line.split())
        p = places[place]
        shown[names[sp], p["region"], p["name"], METHODS[method], (morning, day, night), low, high] += 1
    maps = check_dex.Report().d.maps.reach
    expected = Counter((sp, region, name, method, shares, low, high)
                       for (sp, region, name, method, shares, _), (low, high) in sheet.wild_rows(maps).items())
    levels = [int(n) for n in sheet.re.search(r"sWildFeebas = \{(\d+), (\d+)", sheet.read("src/wild_encounter.c")).groups()]
    expected["FEEBAS", "HOENN", "ROUTE 119", "Any rod", (50, 50, 50), *levels] += 1
    for title, rows in (("shown but not in the tables", shown - expected), ("in the tables but not shown", expected - shown)):
        for row in list(rows)[:10]:
            print(f"{title}: {row}")
    bad = sum(((shown - expected) + (expected - shown)).values())
    print(f"{sum(shown.values())} rows shown, {sum(expected.values())} expected, {bad} differ")
    return 1 if bad or not shown else 0


if __name__ == "__main__":
    sys.exit(main())
