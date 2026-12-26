#!/usr/bin/env python3
"""Compares the Pokedex MOVES lists read from the running game with the source tables.

Run the test first:  python3 tools/ditto/test/run.py kdex_lists
It writes build/ditto-test/kdex_lists.txt (species, list, move:key ...)."""
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]


def read(path):
    return re.sub(r"/\*.*?\*/|//[^\n]*", "", (REPO / path).read_text(), flags=re.S)


def defines(path, prefix):
    return {n: int(v) for n, v in re.findall(rf"#define\s+({prefix}\w+)\s+(\d+)\b", read(path))}


MOVES = defines("include/constants/moves.h", "MOVE_")
SPECIES = defines("include/constants/species.h", "SPECIES_")


def blocks(text):
    parts = re.split(r"\[(SPECIES_\w+)\]\s*=", text)
    return dict(zip(parts[1::2], parts[2::2]))


def tables():
    levels = {}
    text = read("src/data/pokemon/level_up_learnsets.h")
    arrays = {n: re.findall(r"LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)", body)
              for n, body in re.findall(r"(\w+)\[\]\s*=\s*\{(.*?)\};", text, re.S)}
    for species, array in re.findall(r"\[(SPECIES_\w+)\]\s*=\s*(\w+)", read("src/data/pokemon/level_up_learnset_pointers.h")):
        levels[species] = [(MOVES[m], int(lv)) for lv, m in arrays[array]]

    text = (REPO / "include/constants/tms_hms.h").read_text()
    order = []
    for group in ("FOREACH_TM(F)", "FOREACH_TM_JOHTO(F)", "FOREACH_TM_LATE(F)", "FOREACH_HM(F)"):
        body = text.split("#define " + group)[1].split("\n\n")[0]
        order += re.findall(r"F\((\w+)\)", re.sub(r"/\*.*?\*/", "", body))
    # Secret Power is HM12, listed last, and keeps TM43's place only in the learnset bits.
    order[order.index("SECRET_POWER")] = None
    order.append("SECRET_POWER")
    tmhm = {s: set(re.findall(r"\.(\w+)\s*=\s*TRUE", b)) for s, b in blocks(read("src/data/pokemon/tmhm_learnsets.h")).items()}
    tms = {s: [(MOVES["MOVE_" + n], i) for i, n in enumerate(order) if n in names] for s, names in tmhm.items()}

    text = read("src/data/pokemon/tutor_learnsets.h")
    tutor_order = sorted(defines("include/constants/party_menu.h", "TUTOR_MOVE_").items(), key=lambda kv: kv[1])
    learns = {s: set(re.findall(r"TUTOR\((MOVE_\w+)\)", b)) for s, b in blocks(text.split("sTutorLearnsets")[1]).items()}
    cape = {"SPECIES_VENUSAUR": "FRENZY_PLANT", "SPECIES_CHARIZARD": "BLAST_BURN", "SPECIES_BLASTOISE": "HYDRO_CANNON"}
    moon = set(re.findall(r"SPECIES_\w+", read("src/party_menu.c").split("sMoonlightTutorSpecies[] =", 1)[1].split("};", 1)[0]))
    tutors = {}
    for s in SPECIES:
        out = []
        for name, number in tutor_order:
            if name == "TUTOR_MOVE_COUNT":
                continue
            short = name.replace("TUTOR_MOVE_", "")
            if short.startswith("COIN_"):
                ok = short[5:] in tmhm.get(s, ())
                short = short[5:]
            elif short in ("FRENZY_PLANT", "BLAST_BURN", "HYDRO_CANNON"):
                ok = cape.get(s) == short
            elif short == "MOONLIGHT":
                ok = s in moon or "SPECIES_" + s in moon
            else:
                ok = "MOVE_" + short in learns.get(s, ())
            if ok and MOVES["MOVE_" + short] not in out:
                out.append(MOVES["MOVE_" + short])
        tutors[s] = [(m, 0) for m in out]

    egg = {}
    for name, body in re.findall(r"egg_moves\((\w+),(.*?)\)", read("src/data/pokemon/egg_moves.h"), re.S):
        egg["SPECIES_" + name] = [MOVES[m] for m in re.findall(r"MOVE_\w+", body)]
    prevo = {}
    for s, body in blocks(read("src/data/pokemon/evolution.h")).items():
        for target in re.findall(r"\{EVO_\w+,\s*\w+,\s*(SPECIES_\w+)\}", body):
            prevo[target] = s

    def eggs(s):
        while s in prevo:
            s = prevo[s]
        out = list(egg.get(s, []))
        extra = {"SPECIES_AZURILL": "SPECIES_MARILL", "SPECIES_WYNAUT": "SPECIES_WOBBUFFET"}.get(s)
        out += [m for m in egg.get(extra, []) if m not in out]
        if s == "SPECIES_PICHU" and MOVES["MOVE_VOLT_TACKLE"] not in out:
            out.append(MOVES["MOVE_VOLT_TACKLE"])
        return [(m, 0) for m in out]

    return [lambda s: levels.get(s, []), lambda s: tms.get(s, []), lambda s: tutors.get(s, []), eggs]


def main():
    lists = tables()
    names = {v: k for k, v in SPECIES.items()}
    path = REPO / "build/ditto-test/kdex_lists.txt"
    checked, bad, species = 0, 0, set()
    for line in path.read_text().splitlines():
        fields = line.split(" ")
        number, which = int(fields[0]), int(fields[1])
        shown = [tuple(map(int, p.split(":"))) for p in fields[2].split(",") if p] if len(fields) > 2 else []
        expected = lists[which](names[number])
        species.add(number)
        checked += 1
        if shown != expected:
            bad += 1
            print(f"{names[number]} list {which}: shown {shown}\n  tables {expected}")
    print(f"{len(species)} species, {checked} lists checked, {bad} differ")
    return 1 if bad or len(species) < 20 else 0


if __name__ == "__main__":
    sys.exit(main())
