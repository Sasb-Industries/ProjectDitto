#!/usr/bin/env python3
"""Checks that Tidal Hollow's two trainers use only Pokemon the player cannot have met before.

    python3 tools/ditto/check_crossing_trainers.py          # exit 1 if one could have been met
    python3 tools/ditto/check_crossing_trainers.py --free   # also list every species still free

"Met" means: in a wild table, in a trainer's team (rematches too) or named by a script on any
Hoenn map open before the return (check_hoenn_reach.py), a starter's family, or in the
crossing's own wild tables. No species may be in both teams either, and a relative (another
stage of the same family) counts as met.
"""
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_hoenn_reach as H  # noqa: E402
import check_level_curve as L  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
TEAMS = ("DITTO_TIDAL_SAILOR", "DITTO_TIDAL_POKEMANIAC")
STARTERS = "TREECKO TORCHIC MUDKIP"


def met(parties):
    w = H.HoennWorld()
    folders = {w.maps[i].name for i in H.search(w).maps_reached()}
    link = json.loads((REPO / "data/maps/map_groups.json").read_text())["gMapGroup_DittoSeaLink"]
    ids = {json.loads((REPO / "data/maps" / f / "map.json").read_text())["id"] for f in folders | set(link)}
    seen = {s: "starter" for s in STARTERS.split()}
    for e in json.loads((REPO / "src/data/wild_encounters.json").read_text())["wild_encounter_groups"][0]["encounters"]:
        if e["map"] in ids:
            for k, v in e.items():
                if isinstance(v, dict):
                    for m in v["mons"]:
                        seen.setdefault(m["species"][8:], f"wild, {e['map']}")
    trainers = set()
    for f in folders - set(link):
        text = (REPO / "data/maps" / f / "scripts.inc").read_text()
        trainers |= {t for t in re.findall(r"\bTRAINER_(\w+)", text) if t in parties}
        for s in re.findall(r"\bSPECIES_(\w+)", text):
            seen.setdefault(s, f"script, {f}")
    base = {re.sub(r"_\d$", "", t) for t in trainers}
    for t, party in parties.items():
        if t not in TEAMS and re.sub(r"_\d$", "", t) in base:
            for s, _ in party:
                seen.setdefault(s[8:], f"trainer {t}")
    return seen


def main():
    parties = L.trainer_parties()
    seen = met(parties)
    before = {}
    text = (REPO / "src/data/pokemon/evolution.h").read_text()
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\{(.*?)\}\},?\n", text, re.S):
        for t in re.findall(r"SPECIES_(\w+)", m[2]):
            before[t] = m[1]

    def family(s):
        while s in before:
            s = before[s]
        return s
    families = {family(s): f"{s}: {why}" for s, why in seen.items()}
    bad, used = [], {}
    for t in TEAMS:
        team = [s[8:] for s, _ in parties[t]]
        print(f"{t}: {', '.join(f'{s[8:]} {lv}' for s, lv in parties[t])}")
        for s in team:
            if family(s) in families:
                bad.append(f"{t}: {s} is not new ({families[family(s)]})")
            if s in used:
                bad.append(f"{s} is in both {used[s]} and {t}")
            used[s] = t
    if "--free" in sys.argv:
        species = re.findall(r"\[SPECIES_(\w+)\]\s*=\s*\n?\s*\{", (REPO / "src/data/pokemon/species_info.h").read_text())
        print("free:", " ".join(s for s in species if family(s) not in families and not s.startswith("OLD_") and s not in ("NONE", "EGG")))
    print("\n".join(bad) or f"all new ({len(seen)} species could have been met)")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
