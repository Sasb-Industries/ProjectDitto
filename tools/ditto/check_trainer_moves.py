#!/usr/bin/env python3
"""List every explicit trainer move that the species cannot learn in this game.

    python3 tools/ditto/check_trainer_moves.py               # the list
    python3 tools/ditto/check_trainer_moves.py --self-check

Learnable: level-up, TM/HM or tutor (the species or a pre-evolution), an egg move of
its family, or a gift move (as check_moves.py counts them).
Each line is marked: ORIGINAL (Emerald's own team already had it, per this repo's first
commit; FireRed's Trainer Tower too), VERBATIM (a boss whose moves are kept exactly), or
OURS. Exit status 1 if any OURS. Battle Frontier sets are not trainer parties and are
not checked. Generated parties are fixed in their tool, never in the generated file.
"""
import re, subprocess, sys
import check_moves as cm

FILES = ["src/data/trainer_parties.h", "src/data/trainer_parties_kanto.h",
         "src/data/trainer_parties_johto.h", "src/data/trainer_parties_ditto.h",
         "src/data/ditto_trainer_tower.h"]


def parties(text):
    """(party, species, [moves]) for every Pokemon with explicit moves."""
    name = "TrainerTower"
    for m in re.finditer(r"\b(sParty_\w+|sTrainerTower\w+)\b\s*\[|\.species\s*=\s*SPECIES_(\w+)|\.moves\s*=\s*\{(.*?)\}", text):
        if m.group(1):
            name, sp = m.group(1), None
        elif m.group(2):
            sp = m.group(2)
        elif sp:
            yield name, sp, [v for v in re.findall(r"MOVE_\w+", m.group(3)) if v != "MOVE_NONE"]


class Checker:
    def __init__(self):
        self.g = cm.Game()
        first = subprocess.check_output(["git", "rev-list", "--max-parents=0", "HEAD"], cwd=cm.ROOT, text=True).split()[0]
        old = subprocess.check_output(["git", "show", first + ":src/data/trainer_parties.h"], cwd=cm.ROOT, text=True)
        self.old = {(p, s, mv) for p, s, mvs in parties(old) for mv in mvs}
        teams = cm.read("tools/ditto/johto_trainer_teams.py")
        keys = re.findall(r'"(\w+)": dict\([^\n]*(?:\n[^"\n]*)?verbatim=True', teams)
        self.verbatim = {"sParty_Johto" + k.title() for k in keys}

    def can(self, species, move):
        g = self.g
        if species == "SMEARGLE":                       # Sketch copies anything
            return True
        return any(move in g.direct(x) or move in g.egg.get(x, ()) for x in g.line_back(species))

    def mark(self, path, party, species, move):
        if path.endswith("trainer_tower.h"):
            return "ORIGINAL"
        if party in self.verbatim:
            return "VERBATIM"
        if any((party, x, move) in self.old for x in self.g.line_back(species)):
            return "ORIGINAL"
        return "OURS"

    def run(self):
        out, count = [], 0
        for path in FILES:
            for party, species, moves in parties(cm.read(path)):
                count += 1
                out += [(self.mark(path, party, species, mv), party, species, mv)
                        for mv in moves if not self.can(species, mv)]
        return count, out


def self_check(c):
    checks = [
        c.can("LANTURN", "MOVE_SPARK"), not c.can("LANTURN", "MOVE_EARTHQUAKE"),
        c.can("RAICHU", "MOVE_THUNDER_SHOCK"),          # pre-evolution level-up
        c.can("BLASTOISE", "MOVE_SURF"),                # HM
        c.can("VILEPLUME", "MOVE_ACID"), c.can("BELLOSSOM", "MOVE_ACID"),  # two-line evolution entry
        c.can("CHARIZARD", "MOVE_BELLY_DRUM"),          # egg move of the family
        list(parties("sParty_A[] = { { .species = SPECIES_MEW, .moves = {MOVE_PSYCHIC, MOVE_NONE} } };"))
        == [("sParty_A", "MEW", ["MOVE_PSYCHIC"])],
        c.run()[0] > 500,
    ]
    print(f"{sum(checks)}/{len(checks)} checks pass")
    return all(checks)


def main():
    c = Checker()
    if "--self-check" in sys.argv:
        sys.exit(0 if self_check(c) else 1)
    count, out = c.run()
    for row in sorted(out):
        print("%-9s %-32s %-12s %s" % row)
    totals = {k: sum(r[0] == k for r in out) for k in ("OURS", "VERBATIM", "ORIGINAL")}
    print(f"{count} Pokemon with explicit moves; unlearnable moves: {totals}")
    sys.exit(1 if totals["OURS"] else 0)


if __name__ == "__main__":
    main()
