#!/usr/bin/env python3
"""How a player can get every Gen 3 move in this game, and what the four originals allowed
through a TM or tutor that this game no longer does.

    python3 tools/ditto/check_moves.py                 # summary
    python3 tools/ditto/check_moves.py --self-check    # known cases
    python3 tools/ditto/check_moves.py --move NAME     # every source of one move
    python3 tools/ditto/check_moves.py --shops         # TM shop check: every TM in exactly one shop
    python3 tools/ditto/check_moves.py --markdown > docs/ditto/moves.md

--frlg and --crystal give the pokefirered and pokecrystal checkouts (defaults below).
Emerald's own TM and tutor tables are read from this repo's first commit.

What counts as a source (every species is taken as obtainable, see check_dex.py; gates are
ignored): level-up (also by a pre-evolution), TM/HM, tutor (three times in all, or repeatable), breeding
(egg moves, with a father that can really have the move), a gift or event Pokemon (Dratini's
EXTREMESPEED, the Odd Egg, Volt Tackle by Light Ball) and Sketch (Smeargle copying a move
some trainer or wild Pokemon uses, which is reported separately and not counted for pairs).
"""
import argparse, glob, json, os, re, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
FRLG = "/Users/sashajohnson/projects/.ditto-tools/pokefirered"
CRYSTAL = "/Users/sashajohnson/Documents/roms/pokeCrystal/pokecrystal"


def read(path):
    with open(path if os.path.isabs(path) else os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


def norm(s):
    return re.sub(r"[^A-Z0-9]", "", s.upper())


def pretty(const):
    return const.split("_", 1)[1].replace("_", " ")


class Game:
    def __init__(self):
        self.moves = [m for m, n in re.findall(r"#define (MOVE_\w+) (\d+)\b", read("include/constants/moves.h"))
                      if 0 < int(n) < 355]
        self.species = {s: int(n) for s, n in re.findall(r"#define SPECIES_(\w+) (\d+)\b",
                        read("include/constants/species.h"))}
        self.species = {s: n for s, n in self.species.items() if 1 <= n <= 251 or 277 <= n <= 411}
        self.load_tms()
        self.load_learnsets()
        self.load_evolutions()
        self.load_tutors()
        self.load_eggs()
        self.load_gifts()
        self.solve()

    def load_tms(self):
        t = read("include/constants/tms_hms.h")

        def block(name):
            m = re.search(r"#define %s\(F\)(.*?)(\n\n|\n#)" % name, t, re.S)
            return re.findall(r"F\((\w+)\)", m.group(1))
        names = []
        order = re.search(r"#define FOREACH_TMHM\(F\)(.*?)(\n\n|\n#endif)", t, re.S).group(1)
        for part in re.findall(r"(FOREACH_\w+)\(F\)", order):
            names += block(part)
        hms = block("FOREACH_HM") + ["SECRET_POWER"]    # HM12, in TM43's place in the list
        self.hm_moves = ["MOVE_" + n for n in hms]
        self.tm_moves = []          # TM01.. in number order
        for n in names:
            if n == "SECRET_POWER":
                self.tm_moves.append(None)  # there is no TM43
            elif n not in hms:
                self.tm_moves.append("MOVE_" + n)

    def load_learnsets(self):
        ptr = dict(re.findall(r"\[SPECIES_(\w+)\]\s*=\s*(\w+),", read("src/data/pokemon/level_up_learnset_pointers.h")))
        lv = {m.group(1): set(re.findall(r"(MOVE_\w+)\)", m.group(2))) for m in re.finditer(
            r"static const u16 (\w+)\[\] = \{(.*?)LEVEL_UP_END", read("src/data/pokemon/level_up_learnsets.h"), re.S)}
        self.levelup = {s: lv.get(ptr.get(s), set()) for s in self.species}
        self.tmhm = parse_tmhm(read("src/data/pokemon/tmhm_learnsets.h"))
        self.tutor = parse_tutor(read("src/data/pokemon/tutor_learnsets.h"))

    def load_evolutions(self):
        self.evo = {}
        for block in re.split(r"(?=\[SPECIES_\w+\]\s*=)", read("src/data/pokemon/evolution.h"))[1:]:
            self.evo[re.match(r"\[SPECIES_(\w+)", block).group(1)] = set(re.findall(r"SPECIES_(\w+)\}", block))
        self.pre = {s: set() for s in self.species}
        for a, targets in self.evo.items():
            for b in targets:
                if b in self.pre:
                    self.pre[b].add(a)

    def line_back(self, s):
        """s and every pre-evolution."""
        out, todo = [], [s]
        while todo:
            x = todo.pop()
            if x not in out:
                out.append(x)
                todo += self.pre.get(x, ())
        return out

    def load_tutors(self):
        """self.tutor_kind[move] = 'repeatable' / 'limited' (three lessons in all), self.tutor_places[move] = [map...]."""
        self.tutor_kind, self.tutor_places = {}, {}

        def add(move, kind, place):
            if self.tutor_kind.get(move) != "repeatable":
                self.tutor_kind[move] = kind
            self.tutor_places.setdefault(move, []).append(place)
        files = glob.glob(os.path.join(ROOT, "data/maps/*/scripts.inc"))
        used = "".join(read(p) for p in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")))
        for p in files:
            place = os.path.basename(os.path.dirname(p))
            if place == "TwoIsland_CapeBrink_House":  # added below
                continue
            for mv in re.findall(r"setvar VAR_0x8005, TUTOR_(MOVE_\w+)", read(p)):
                if not mv.startswith("MOVE_COIN_"):
                    add(mv, "limited", place)
        shared = read("data/scripts/move_tutors.inc")
        for label, body in re.findall(r"^(\w+_EventScript_\w+Tutor)::(.*?)(?=^\w+::|\Z)", shared, re.S | re.M):
            m = re.search(r"setvar VAR_0x8005, TUTOR_(MOVE_\w+)", body)
            if m and '"%s"' % label in used:
                add(m.group(1), "limited", label.split("_EventScript")[0])
        for mv in re.findall(r"MOVE_\w+", "".join(re.findall(
                r"sBattleFrontier_TutorMoves\d\[\] =\s*\{(.*?)\};", read("src/field_specials.c"), re.S))):
            add(mv, "repeatable", "Battle Frontier (BP)")
        for mv in re.findall(r"TUTOR_MOVE_COIN_(\w+)", read("data/maps/GoldenrodCity/scripts.inc")):
            add("MOVE_" + mv, "repeatable", "Goldenrod coin tutor (Wed/Sat, after Indigo)")
        # The Cape Brink starter moves are not in the tutor learnsets (party_menu.c).
        for mv, sp in (("MOVE_FRENZY_PLANT", "VENUSAUR"), ("MOVE_BLAST_BURN", "CHARIZARD"),
                       ("MOVE_HYDRO_CANNON", "BLASTOISE")):
            add(mv, "limited", "Cape Brink")
            self.tutor.setdefault(sp, set()).add(mv)
        for mv in ("MOVE_FLAMETHROWER", "MOVE_THUNDERBOLT", "MOVE_ICE_BEAM"):  # as the TM (party_menu.c)
            for s in self.tmhm:
                if mv in self.tmhm[s]:
                    self.tutor.setdefault(s, set()).add(mv)

        moon = read("src/party_menu.c").split("sMoonlightTutorSpecies[] =", 1)[1].split("};", 1)[0]
        for sp in re.findall(r"SPECIES_(\w+)", moon):
            self.tutor.setdefault(sp, set()).add("MOVE_MOONLIGHT")

    def load_eggs(self):
        self.egg = {}
        t = read("src/data/pokemon/egg_moves.h")
        t = t[t.index("gEggMoves[]"):]
        for m in re.finditer(r"egg_moves\((\w+),(.*?)\),?\s*(?=egg_moves|EGG_MOVES_TERMINATOR|\};)", t, re.S):
            self.egg[m.group(1)] = set(re.findall(r"MOVE_\w+", m.group(2)))
        info = read("src/data/pokemon/species_info.h")
        self.groups, self.male = {}, {}
        for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\n?\s*\{(.*?)\n    \},", info, re.S):
            body = m.group(2)
            g = re.search(r"\.eggGroups = \{(.*?)\}", body)
            r = re.search(r"\.genderRatio = ([^,\n]+)", body)
            if g and r:
                self.groups[m.group(1)] = set(re.findall(r"EGG_GROUP_\w+", g.group(1))) - {"EGG_GROUP_NO_EGGS_DISCOVERED"}
                self.male[m.group(1)] = r.group(1).strip() not in ("MON_FEMALE", "MON_GENDERLESS")

    def load_gifts(self):
        self.gift = {}              # species -> {move: how}
        for mv in re.findall(r"setmonmove 7, \d, (MOVE_\w+)", read("data/maps/DragonShrine/scripts.inc")):
            self.gift.setdefault("DRATINI", {})[mv] = "Dragon Shrine gift"
        daycare = read("src/daycare.c")
        for s in re.findall(r"\{ SPECIES_(\w+),\s*\d+, \d+ \}", daycare):
            # GiveOddEgg hatches with level 5 moves; DIZZY PUNCH is Crystal's extra and is checked here
            if "MOVE_DIZZY_PUNCH" in daycare:
                self.gift.setdefault(s, {})["MOVE_DIZZY_PUNCH"] = "Odd Egg"
        self.gift.setdefault("PICHU", {})["MOVE_VOLT_TACKLE"] = "egg from a Pikachu or Raichu holding a Light Ball"
        self.used_by_others = set()
        for p in glob.glob(os.path.join(ROOT, "src/data/trainer_parties*.h")):
            self.used_by_others |= set(re.findall(r"MOVE_\w+", read(p)))
        for s in self.species:
            self.used_by_others |= self.levelup[s]

    def direct(self, s):
        """Moves species s can have without breeding, Sketch or pre-evolution."""
        return (self.levelup[s] | self.tmhm.get(s, set()) | self.tutor.get(s, set())
                | set(self.gift.get(s, {})))

    def solve(self):
        """self.has[species]: every move it can have. self.bred[species]: the egg moves it can get."""
        base = {s: set() for s in self.species}
        for s in self.species:
            for x in self.line_back(s):
                base[s] |= self.direct(x)
        self.has = {s: set(v) for s, v in base.items()}
        self.bred = {s: set() for s in self.species}
        forward = {s: [t for t in self.species if s in self.line_back(t)] for s in self.species}
        changed = True
        while changed:
            changed = False
            for baby, moves in self.egg.items():
                if baby not in self.species:
                    continue
                groups = set()
                for x in forward[baby]:
                    groups |= self.groups.get(x, set())
                for mv in moves - self.bred[baby]:
                    if any(mv in self.has[f] and self.male.get(f) and self.groups.get(f, set()) & groups
                           for f in self.species if f != "SMEARGLE") or (
                            "EGG_GROUP_FIELD" in groups and mv in self.used_by_others):  # Smeargle father
                        self.bred[baby].add(mv)
                        for x in forward[baby]:
                            self.has[x].add(mv)
                        changed = True

    def tm_number(self, move):
        return self.tm_moves.index(move) + 1 if move in self.tm_moves else None

    def sources(self, move):
        out = []
        lv = [s for s in self.species if move in self.levelup[s]]
        if lv:
            out.append("level-up (%d species)" % len(lv))
        if move in self.tm_moves:
            out.append("TM%02d" % self.tm_number(move))
        if move in self.hm_moves:
            out.append("HM%02d" % (self.hm_moves.index(move) + 1))
        if move in self.tutor_kind:
            out.append("%s tutor (%s)" % (self.tutor_kind[move], ", ".join(sorted(set(self.tutor_places[move])))))
        egg = [s for s in self.species if move in self.bred.get(s, ())]
        if egg:
            out.append("egg move (%d species)" % len(egg))
        gifts = sorted({"%s: %s" % (s, h) for s, d in self.gift.items() for m, h in d.items() if m == move})
        out += ["gift " + g for g in gifts[:3]]
        return out

    def sketchable(self, move):
        return move in self.used_by_others and move not in ("MOVE_SKETCH", "MOVE_STRUGGLE")


def parse_tmhm(text):
    out = {}
    for m in re.finditer(r"\[SPECIES_(\w+)\] = \{ \.learnset = \{\n(.*?)\} \},", text, re.S):
        out[m.group(1)] = {"MOVE_" + x for x in re.findall(r"\.(\w+) = TRUE", m.group(2))}
    return out


def parse_tutor(text):
    body = text[text.index("sTutorLearnsets"):]
    return {m.group(1): set(re.findall(r"TUTOR\((MOVE_\w+)\)", m.group(2)))
            for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\((.*?)\),\n", body, re.S)}


def original_tables(game, frlg, crystal):
    """{game name: {species: set(moves allowed by TM, HM or tutor)}}"""
    first = subprocess.check_output(["git", "-C", ROOT, "rev-list", "--max-parents=0", "HEAD"], text=True).split()[0]

    def show(path):
        return subprocess.check_output(["git", "-C", ROOT, "show", first + ":" + path], text=True)
    em = parse_tmhm(show("src/data/pokemon/tmhm_learnsets.h"))
    for s, v in parse_tutor(show("src/data/pokemon/tutor_learnsets.h")).items():
        em[s] = em.get(s, set()) | v
    fr = {}
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*TMHM_LEARNSET\((.*?)\),?\n(?=\s*\[|\s*\};|\n)",
                         read(os.path.join(frlg, "src/data/pokemon/tmhm_learnsets.h")), re.S):
        fr[m.group(1)] = {"MOVE_" + x for x in re.findall(r"TMHM\((?:TM|HM)\d\d_(\w+)\)", m.group(2))}
    for s, v in parse_tutor(read(os.path.join(frlg, "src/data/pokemon/tutor_learnsets.h"))).items():
        fr[s] = fr.get(s, set()) | v
    for s, mv in (("VENUSAUR", "MOVE_FRENZY_PLANT"), ("CHARIZARD", "MOVE_BLAST_BURN"),
                  ("BLASTOISE", "MOVE_HYDRO_CANNON")):
        fr.setdefault(s, set()).add(mv)
    by_norm = {norm(s): s for s in game.species}
    move_norm = {norm(m[5:]): m for m in game.moves}
    move_norm["PSYCHICM"] = "MOVE_PSYCHIC"
    cr, unknown = {}, set()
    for p in glob.glob(os.path.join(crystal, "data/pokemon/base_stats/*.asm")):
        s = by_norm.get(norm(os.path.basename(p)[:-4]))
        m = re.search(r"^\s*tmhm[ \t]+(.*)$", read(p), re.M)
        if not s:
            unknown.add(os.path.basename(p))
            continue
        names = [x.strip() for x in m.group(1).split(",")] if m else []
        cr[s] = set()
        for n in names:
            if n:
                if norm(n) in move_norm:
                    cr[s].add(move_norm[norm(n)])
                else:
                    unknown.add(n)
    if unknown:
        sys.exit("unknown Crystal names: %s" % sorted(unknown))
    return {"Crystal": cr, "FireRed/LeafGreen": fr, "Emerald": em}


def crystal_tms(crystal, game):
    """Crystal's TM01..TM50 as move constants."""
    move_norm = {norm(m[5:]): m for m in game.moves}
    move_norm["PSYCHICM"] = "MOVE_PSYCHIC"
    names = re.findall(r"^\s*add_tm\s+(\w+)", read(os.path.join(crystal, "constants/item_constants.asm")), re.M)
    return [move_norm[norm(n)] for n in names]


def lost_pairs(game, tables):
    lost = {}                       # move -> {species: [games]}
    for name, table in tables.items():
        for s, moves in table.items():
            if s not in game.species:
                continue
            for mv in moves:
                if mv not in game.has[s]:
                    lost.setdefault(mv, {}).setdefault(s, []).append(name)
    return lost


# ---------------------------------------------------------------- TM shops
def shop_lists(game):
    """{TM number: [map...]} for every pokemart list in the scripts."""
    ids = {m[5:]: i + 1 for i, m in enumerate(game.tm_moves) if m}
    out = {}
    paths = glob.glob(os.path.join(ROOT, "data/maps/*/scripts.inc")) + glob.glob(os.path.join(ROOT, "data/scripts/*.inc"))
    for p in paths:
        place = os.path.basename(os.path.dirname(p)) if p.endswith("scripts.inc") else os.path.basename(p)
        for body in re.findall(r"^\w+:+\n((?:[ \t]*(?:@.*)?\.?2byte ITEM_\w+.*\n|[ \t]*@.*\n)+)[ \t]*pokemartlistend",
                               read(p), re.M):
            for item in re.findall(r"\.2byte (ITEM_\w+)", body):
                m = re.match(r"ITEM_TM(?:(\d+)$|_(\w+))", item)
                if m:
                    out.setdefault(int(m.group(1)) if m.group(1) else ids[m.group(2)], []).append(place)
    return out


def tm_prices():
    ids = {}
    for item, body in re.findall(r"\[(ITEM_TM\w+)\]\s*=\s*\{(.*?)\n    \},", read("src/data/items.h"), re.S):
        ids[item] = int(re.search(r"\.price = (\d+)", body).group(1))
    return ids


def price_of(game, n, prices):
    return prices.get("ITEM_TM%02d" % n, prices.get("ITEM_TM_" + game.tm_moves[n - 1][5:]))


OTHER_TM_SOURCES = ("GameCorner", "PrizeRoom", "DepartmentStore_Roof")


def other_tm_sources(game):
    """Game Corner prizes and the Celadon roof's drink trades: not shops, listed for the table."""
    ids = {m[5:]: i + 1 for i, m in enumerate(game.tm_moves) if m}
    out = {}
    for p in glob.glob(os.path.join(ROOT, "data/maps/*/scripts.inc")):
        place = os.path.basename(os.path.dirname(p))
        if not any(k in place for k in OTHER_TM_SOURCES):
            continue
        for a, b in re.findall(r"(?:setvar \w+, |additem )ITEM_TM(?:(\d+)\b|_(\w+))", read(p)):
            out.setdefault(int(a) if a else ids[b], set()).add(place)
    return out


def check_shops(game, verbose=True):
    shops = shop_lists(game)
    bad = []
    for n in range(1, len(game.tm_moves) + 1):
        if not game.tm_moves[n - 1]:
            continue    # TM43 is HM12
        where = shops.get(n, [])
        if len(where) != 1:
            bad.append("TM%02d %s: %s" % (n, pretty(game.tm_moves[n - 1]), where or "no shop"))
    if verbose:
        print("\n".join(bad) if bad else "every one of %d TMs is in exactly one shop" % sum(1 for m in game.tm_moves if m))
    return not bad


# ---------------------------------------------------------------- self-check
def self_check(game, tables):
    checks = [
        ("354 moves", len(game.moves) == 354),
        ("386 species", len(game.species) == 386),
        ("FOCUS PUNCH is TM01", game.tm_number("MOVE_FOCUS_PUNCH") == 1),
        ("NIGHTMARE is TM57", game.tm_number("MOVE_NIGHTMARE") == 57),
        ("DIG is an HM, not a TM", "MOVE_DIG" in game.hm_moves and "MOVE_DIG" not in game.tm_moves),
        ("FRENZY PLANT is a three-lesson tutor", game.tutor_kind.get("MOVE_FRENZY_PLANT") == "limited"),
        ("SWORDS DANCE is repeatable at the Frontier", game.tutor_kind.get("MOVE_SWORDS_DANCE") == "repeatable"),
        ("ICE BEAM coin tutor is repeatable", game.tutor_kind.get("MOVE_ICE_BEAM") == "repeatable"),
        ("Dratini can have EXTREMESPEED", "MOVE_EXTREME_SPEED" in game.has["DRATINI"]),
        ("Dragonite keeps EXTREMESPEED", "MOVE_EXTREME_SPEED" in game.has["DRAGONITE"]),
        ("Bulbasaur breeds SKULL BASH", "MOVE_SKULL_BASH" in game.bred["BULBASAUR"]),
        ("Ditto learns only TRANSFORM", game.has["DITTO"] == {"MOVE_TRANSFORM"}),
        ("SPLASH has a source", bool(game.sources("MOVE_SPLASH"))),
        ("Crystal let Gengar learn NIGHTMARE", "MOVE_NIGHTMARE" in tables["Crystal"]["GENGAR"]),
        ("Gengar can learn it here", "MOVE_NIGHTMARE" in game.has["GENGAR"]),
        ("Emerald tutor table read", "MOVE_SWIFT" in tables["Emerald"]["PIKACHU"]),
        ("FireRed table read", "MOVE_CUT" in tables["FireRed/LeafGreen"]["BULBASAUR"]),
        ("Crystal has 50 TMs", len(crystal_tms(ARGS.crystal, game)) == 50),
    ]
    for name, ok in checks:
        print("%s %s" % ("ok  " if ok else "FAIL", name))
    print("%d of %d" % (sum(ok for _, ok in checks), len(checks)))
    return all(ok for _, ok in checks)


# ---------------------------------------------------------------- report
# One proposal per Crystal TM move that is not a TM here (Sasha decides).
PROPOSALS = {
    "MOVE_CURSE": ("new TM", "no TM or tutor in Gen 3 at all; many species could only get it from Crystal's TM"),
    "MOVE_ROLLOUT": ("leave", "the Mauville tutor teaches it three times"),
    "MOVE_ZAP_CANNON": ("new TM", "no TM or tutor in Gen 3"),
    "MOVE_PSYCH_UP": ("leave", "Frontier tutor repeats it"),
    "MOVE_SWEET_SCENT": ("new TM", "no TM or tutor in Gen 3, and it is useful in the field"),
    "MOVE_SNORE": ("leave", "Frontier tutor repeats it"),
    "MOVE_ENDURE": ("leave", "Frontier tutor repeats it"),
    "MOVE_SWAGGER": ("leave", "the Slateport tutor teaches it three times"),
    "MOVE_SLEEP_TALK": ("leave", "the Fortree tutor teaches it three times"),
    "MOVE_SWIFT": ("leave", "Frontier tutor repeats it"),
    "MOVE_DEFENSE_CURL": ("leave", "Frontier tutor repeats it"),
    "MOVE_DREAM_EATER": ("leave", "Frontier tutor repeats it"),
    "MOVE_DETECT": ("new TM", "no TM or tutor in Gen 3"),
    "MOVE_THUNDER_PUNCH": ("leave", "Frontier tutor repeats it"),
    "MOVE_ICE_PUNCH": ("leave", "Frontier tutor repeats it"),
    "MOVE_FIRE_PUNCH": ("leave", "Frontier tutor repeats it"),
}


def markdown(game, tables):
    names = lambda ms: ", ".join(pretty(m) for m in ms) or "none"
    lost = lost_pairs(game, tables)
    print("# Moves\n\nWritten by `python3 tools/ditto/check_moves.py --markdown`; re-run it rather than editing. "
          "Sources: level-up (also by a pre-evolution), TM, HM, tutor, egg move, gift or event Pokémon, Sketch. "
          "Gates are ignored and every species is taken as obtainable. A \"repeatable tutor\" at the Battle Frontier "
          "costs BP and opens late. Sasha decides everything proposed here; TM57 Nightmare and TM58-61 (Curse, Zap Cannon, Sweet Scent, Detect) are built.\n")
    none = [m for m in game.moves if not game.sources(m)]
    print("## Moves with no source\n")
    print("| Move | Sketch |\n|---|---|")
    for m in none:
        print("| %s | %s |" % (pretty(m), "a trainer or wild Pokémon uses it" if game.sketchable(m) else "no"))
    print("\nSTRUGGLE is meant to have none.")
    once = [m for m in game.moves if game.sources(m) == ["limited tutor (%s)" % ", ".join(sorted(set(game.tutor_places.get(m, []))))]]
    print("\n## Moves that only a three-lesson tutor gives\n\n%s\n" % names(once))
    onlyonce = [m for m in game.moves if game.tutor_kind.get(m) == "limited" and m not in game.tm_moves]
    print("## Moves whose tutor teaches only three times in all (other sources in brackets)\n")
    for m in onlyonce:
        other = [s.split(" (")[0] if not s.startswith("level") else s for s in game.sources(m) if "tutor" not in s]
        print("- %s (%s): %s" % (pretty(m), ", ".join(other) or "nothing else", ", ".join(sorted(set(game.tutor_places[m])))))
    print("\n## Crystal's TMs that are not TMs here\n")
    print("\"Cannot\" counts species that Crystal, FireRed, LeafGreen or Emerald could teach the move by TM or tutor "
          "and that cannot get it here by any route.\n")
    print("| Move | Ways to learn it today | Cannot | Proposal | Why |\n|---|---|---|---|---|")
    for m in crystal_tms(ARGS.crystal, game):
        if m in game.tm_moves or m in game.hm_moves:
            continue
        pick, why = PROPOSALS.get(m, ("leave", "no proposal"))
        print("| %s | %s | %d | %s | %s |" % (pretty(m), "; ".join(game.sources(m)) or "none", len(lost.get(m, {})), pick, why))
    print("\n## Every (Pokémon, move) pair lost\n")
    total = sum(len(v) for v in lost.values())
    print("%d pairs, %d moves. A pair is lost when an original allowed it by TM or tutor and this game has no route "
          "to it at all (a three-lesson tutor still counts as a route).\n" % (total, len(lost)))
    print("| Move | Species | Allowed by | Species list |\n|---|---|---|---|")
    for m in sorted(lost, key=lambda m: (-len(lost[m]), m)):
        sp = sorted(lost[m], key=game.species.get)
        games = sorted({g for v in lost[m].values() for g in v})
        print("| %s | %d | %s | %s |" % (pretty(m), len(sp), ", ".join(games), ", ".join(sp)))
    print("\n## TM shops\n\nEvery TM is sold in exactly one shop (checked by `--shops`). Prices are Emerald's item prices. "
          "Game Corner prizes, Celadon roof drink trades and one-time gifts are not shops.\n")
    shops, other, prices = shop_lists(game), other_tm_sources(game), tm_prices()
    print("| TM | Move | Price | Shop | Also a prize or trade at |\n|---|---|---|---|---|")
    for n, m in enumerate(game.tm_moves, 1):
        if not m:
            continue    # TM43 is HM12
        print("| %02d | %s | %d | %s | %s |" % (n, pretty(m), price_of(game, n, prices),
              ", ".join(shops.get(n, ["NONE"])), ", ".join(sorted(other.get(n, ())))))


def main():
    global ARGS
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--frlg", default=FRLG)
    ap.add_argument("--crystal", default=CRYSTAL)
    ap.add_argument("--self-check", action="store_true")
    ap.add_argument("--shops", action="store_true")
    ap.add_argument("--markdown", action="store_true")
    ap.add_argument("--move")
    ARGS = ap.parse_args()
    game = Game()
    if ARGS.shops:
        sys.exit(0 if check_shops(game) else 1)
    if ARGS.move:
        m = "MOVE_" + ARGS.move.upper().replace(" ", "_")
        print(m, game.sources(m), "sketchable" if game.sketchable(m) else "")
        return
    tables = original_tables(game, ARGS.frlg, ARGS.crystal)
    if ARGS.self_check:
        sys.exit(0 if self_check(game, tables) else 1)
    if ARGS.markdown:
        markdown(game, tables)
        return
    none = [m for m in game.moves if not game.sources(m)]
    lost = lost_pairs(game, tables)
    print("moves with no source:", len(none), ", ".join(pretty(m) for m in none))
    print("lost (species, move) pairs:", sum(len(v) for v in lost.values()), "in", len(lost), "moves")
    check_shops(game)


if __name__ == "__main__":
    main()
