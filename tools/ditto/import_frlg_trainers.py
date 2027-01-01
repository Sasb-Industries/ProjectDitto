#!/usr/bin/env python3
"""Import FireRed's trainers (ids, classes, pictures and parties) from a pret/pokefirered
checkout. Placement on maps is not done here: a later tool places FireRed's object events
and looks trainers up in the generated tools/ditto/frlg_trainer_map.py.

Usage:
    python3 tools/ditto/import_frlg_trainers.py /path/to/pokefirered [--summary]
    python3 tools/ditto/import_frlg_trainers.py /path/to/pokefirered --legal SPECIES LEVEL

--summary prints every generated party. --legal lists the moves a species can legally
have at a level in Gen 3 (level-up, TM/HM, tutor, egg), for writing hand-made teams.

Which trainers
--------------
Every FireRed trainer that a Kanto mainland map or its scripts uses: map scripts, the shared
trainer scripts in data/scripts/*.inc (placed by the map whose object event runs them), the
Vs. Seeker rematch table (src/vs_seeker.c) and the Pokemon League's Elite Four and champion
(first and rematch variants). The Sevii Islands' trainers come after them in a second
contiguous run, so ids stay stable; their levels come from kanto_levels.py's Sevii stages. FireRed's unused
Ruby/Sapphire trainers are not imported.

Ids are TRAINER_KANTO_<FireRed name without TRAINER_>, from MAX_EMERALD_TRAINERS_COUNT
(864) up: mainland first, then Sevii, each in FireRed's id order, skipping 1022
(TRAINER_FRONTIER_BRAIN, which battle code checks for). Trainer flags for these
ids come from the second trainer-flag range (TRAINER_FLAG() in constants/flags.h), so no
save space is added. TRAINERS_COUNT becomes the end of the Sevii run; gTrainers is sized
by it, so an id past it fails to compile.

Classes and pictures
--------------------
A FireRed class with the same name as an Emerald class reuses Emerald's (CLASS_REUSE): same
name, same battle behaviour (LEADER gets gym music and the gym battle background,
ELITE_FOUR and CHAMPION theirs), Emerald's prize money. The others become
TRAINER_CLASS_KANTO_* with FireRed's name and FireRed's money multiplier. Every picture is
FireRed's own (graphics/trainers/front_pics/kanto_*.png with FireRed's palette written
into the PNG), as TRAINER_PIC_KANTO_*, so Kanto trainers look like FireRed's even where
Emerald has a same-named picture. Encounter music values are the same in both engines and
carry over unchanged. Battle music for the new classes is set in GetBattleBGM
(src/pokemon.c): TEAM ROCKET plays Emerald's Aqua/Magma theme, BOSS (Giovanni) the
Aqua/Magma leader theme, the rival classes the rival theme. Team Rocket is its own class, so
nothing that tests for Aqua or Magma classes (battle transitions, GetBattleBGM) fires for it.

Parties (rules decided by the project owner; tune them in the tables below)
-----------------------------------------------------------------------------
* Levels come from tools/ditto/kanto_levels.py. A trainer's stage is the stage of the map
  that uses it (STAGE_OVERRIDES for fights that belong elsewhere, like the rival's late
  Route 22 battle).
* Ordinary trainers keep FireRed's species and party size. Within a stage, each party's
  top level is scaled from the stage's FireRed span of top levels into the stage's trainer
  range (kanto_levels.scale_range), so relative strength is kept; the other Pokemon keep
  their offset below the top (at most MAX_SPREAD levels), so each party keeps its spread.
  Vs. Seeker rematch variants sit REMATCH_STEP levels per rematch above the base trainer.
* Evolution: a Pokemon evolves along its line while the new level reaches the evolution:
  EVO_LEVEL at its level, other methods at EVO_THRESHOLDS (stones 36, trade 40, friendship
  38); methods not listed never fire, and BRANCH_CHOICE picks one branch. In EARLY_STAGES
  only the stage's strongest trainers (top STRONG_FRACTION by FireRed level) may reach the
  last form of a three-form line; the rest stop at the middle form.
* Moves: parties without custom moves get the level-up moves of the new level (the engine
  does this). Custom moves are kept, except that a damaging level-up move the Pokemon has
  outgrown is replaced by its strongest level-up move of the same type at the new level
  (if stronger and not already known). TM moves are kept. Held items are FireRed's.
* Gym leaders, Giovanni, the Rocket admins, the rival, the Elite Four and the champion are
  hand-made in tools/ditto/kanto_trainer_teams.py (levels given relative to a stage's gym
  ace). This tool checks every hand-made move is legal for the species in Gen 3 and that
  each species could exist at its level.
* Double battles, AI flags, bag items, gender and encounter music carry over from FireRed.

Generated, owned by this tool (re-running rewrites them; a second run changes nothing):
  include/constants/opponents_kanto.h, src/data/trainers_kanto.h,
  src/data/trainer_parties_kanto.h, graphics/trainers/front_pics/kanto_*.png,
  tools/ditto/frlg_trainer_map.py, and the blocks marked ditto:import_frlg_trainers in
  include/constants/trainers.h, include/graphics.h, src/data/graphics/trainers.h,
  src/data/trainer_graphics/front_pic_tables.h, src/data/trainer_graphics/front_pic_anims.h,
  src/data/text/trainer_class_names.h and src/battle_main.c (money table).
"""
import json
import re
import sys
from collections import defaultdict
from pathlib import Path

from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parent))
import editor_overrides  # noqa: E402
import import_frlg  # noqa: E402
import kanto_levels  # noqa: E402
import kanto_trainer_teams  # noqa: E402
from trade_evolutions import LEVEL_SOURCES, evolution_level, may_evolve, original_method  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
TAG = "ditto:import_frlg_trainers"
FIRST_ID = 864          # MAX_EMERALD_TRAINERS_COUNT
MAX_ID = 864 + 1408     # MAX_TRAINERS_COUNT
# Ids that ordinary trainers must not use because engine code compares the opponent id
# with them outside the facilities they belong to: TRAINER_FRONTIER_BRAIN (constants/
# trainers.h) makes battle code draw the Frontier Brain's picture and class.
SKIP_IDS = {1022: "TRAINER_FRONTIER_BRAIN"}
JOHTO_RESERVE = 600     # ids that must stay free for Johto
MAX_SPECIES = 411

# ------------------------------------------------------------------ tunable rules

# FireRed trainer -> stage, for fights whose map's stage is not where they happen here.
STAGE_OVERRIDES = {
    # The late rival fight on Route 22 is FireRed's last one before Victory Road.
    "TRAINER_RIVAL_ROUTE22_LATE_SQUIRTLE": "return_road",
    "TRAINER_RIVAL_ROUTE22_LATE_BULBASAUR": "return_road",
    "TRAINER_RIVAL_ROUTE22_LATE_CHARMANDER": "return_road",
    # Mt. Ember's two Rockets are fought on CELIO's post-INDIGO errand, not on the first Sevii trip.
    "TRAINER_TEAM_ROCKET_GRUNT_43": "sevii_4567",
    "TRAINER_TEAM_ROCKET_GRUNT_44": "sevii_4567",
}

MAX_SPREAD = 5          # an ordinary party's lower Pokemon sit at most this far below its top
REMATCH_STEP = 3        # levels per Vs. Seeker rematch above the base trainer

# Evolution methods other than EVO_LEVEL, and the level from which trainers use them.
EVO_THRESHOLDS = {"EVO_ITEM": 36, "EVO_TRADE": 40, "EVO_FRIENDSHIP": 38}
# Species with several evolutions: the one trainers take (None: never evolves). Magikarp
# stays Magikarp, as in Kanto's wild tables: FireRed's all-Magikarp fishermen are a joke,
# not a wall of Gyarados.
BRANCH_CHOICE = {
    "SPECIES_MAGIKARP": None,
    "SPECIES_GLOOM": "SPECIES_VILEPLUME",
    "SPECIES_POLIWHIRL": "SPECIES_POLIWRATH",
    "SPECIES_SLOWPOKE": "SPECIES_SLOWBRO",
    "SPECIES_EEVEE": None,
    "SPECIES_TYROGUE": None,
    "SPECIES_WURMPLE": None,
    "SPECIES_NINCADA": "SPECIES_NINJASK",
}
EARLY_STAGES = {"arrival", "brock", "misty"}
STRONG_FRACTION = 0.25

# Same-named classes: FireRed class -> Emerald class.
CLASS_REUSE = {
    "YOUNGSTER": "YOUNGSTER", "BUG_CATCHER": "BUG_CATCHER", "LASS": "LASS", "SAILOR": "SAILOR",
    "CAMPER": "CAMPER", "PICNICKER": "PICNICKER", "POKEMANIAC": "POKEMANIAC", "HIKER": "HIKER",
    "FISHERMAN": "FISHERMAN", "SWIMMER_M": "SWIMMER_M", "SWIMMER_F": "SWIMMER_F",
    "BEAUTY": "BEAUTY", "PSYCHIC": "PSYCHIC", "BIRD_KEEPER": "BIRD_KEEPER",
    "BLACK_BELT": "BLACK_BELT", "LEADER": "LEADER", "COOLTRAINER": "COOLTRAINER",
    "ELITE_FOUR": "ELITE_FOUR", "GENTLEMAN": "GENTLEMAN", "CHAMPION": "CHAMPION",
    "TWINS": "TWINS", "YOUNG_COUPLE": "YOUNG_COUPLE", "SIS_AND_BRO": "SIS_AND_BRO",
    "TUBER": "TUBER_F", "PKMN_BREEDER": "PKMN_BREEDER", "PKMN_RANGER": "PKMN_RANGER",
    "AROMA_LADY": "AROMA_LADY", "RUIN_MANIAC": "RUIN_MANIAC", "LADY": "LADY",
}

# Name of Kanto's rival (FireRed lets the player choose; this game does not).
KANTO_RIVAL_NAME = "BLUE"
RIVAL_CLASSES = {"RIVAL_EARLY", "RIVAL_LATE"}
RIVAL_PICS = {"RIVAL_EARLY", "RIVAL_LATE", "CHAMPION_RIVAL"}


# ------------------------------------------------------------------ helpers

def die(msg):
    sys.exit("import_frlg_trainers: " + msg)


def camel(const):
    return "".join(w.capitalize() for w in const.lower().split("_"))


def block_text(tag, body, indent=""):
    return (f"{indent}// BEGIN {TAG}:{tag} (generated, do not edit by hand)\n"
            f"{body.rstrip()}\n{indent}// END {TAG}:{tag}\n")


def put_block(path, tag, body, anchor, indent=""):
    """Replace the marked block `tag` in path, or insert it before the first match of the
    regex `anchor` (searched after nothing; must be unique enough)."""
    text = path.read_text()
    block = block_text(tag, body, indent)
    pat = re.compile(r"[ \t]*// BEGIN " + re.escape(f"{TAG}:{tag}") + r" .*?// END "
                     + re.escape(f"{TAG}:{tag}") + r"\n", re.S)
    if pat.search(text):
        text = pat.sub(lambda _: block, text)
    else:
        m = anchor(text)
        if m is None:
            die(f"no place for block {tag} in {path}")
        text = text[:m] + block + text[m:]
    write_if_changed(path, text)


def before_array_end(name):
    """Anchor: the closing '};' of the array definition named `name`."""
    def f(text):
        i = text.find(name)
        if i < 0:
            return None
        j = text.find("\n};", i)
        return None if j < 0 else j + 1
    return f


def before_regex(rx):
    def f(text):
        m = re.search(rx, text, re.M)
        return m.start() if m else None
    return f


def write_if_changed(path, text, binary=False):
    path = Path(path)
    if path.exists() and (path.read_bytes() if binary else path.read_text()) == text:
        return False
    path.parent.mkdir(parents=True, exist_ok=True)
    if binary:
        path.write_bytes(text)
    else:
        path.write_text(text)
    return True


# ------------------------------------------------------------------ repo data

class Dex:
    """This repo's species, moves, learnsets and evolutions."""

    def __init__(self):
        sp = {}
        for name, val in re.findall(r"^#define\s+(SPECIES_\w+)\s+(\d+)\s*$",
                                    (REPO / "include/constants/species.h").read_text(), re.M):
            if 1 <= int(val) <= MAX_SPECIES and not name.startswith("SPECIES_OLD_UNOWN"):
                sp[name] = int(val)
        self.species = sp
        self.items = set(re.findall(r"^\s*(?:#define\s+)?(ITEM_\w+)\b", (REPO / "include/constants/items.h").read_text(), re.M))
        self.moves = {}
        text = (REPO / "src/data/battle_moves.h").read_text()
        for m in re.finditer(r"\[(MOVE_\w+)\]\s*=\s*\{(.*?)\n    \}", text, re.S):
            power = int(re.search(r"\.power\s*=\s*(\d+)", m.group(2)).group(1))
            mtype = re.search(r"\.type\s*=\s*(TYPE_\w+)", m.group(2)).group(1)
            self.moves[m.group(1)] = (mtype, power)
        # level-up learnsets
        lu_text = (REPO / "src/data/pokemon/level_up_learnsets.h").read_text()
        sets = {}
        for m in re.finditer(r"static const u16 (s\w+LevelUpLearnset)\[\] = \{(.*?)\};", lu_text, re.S):
            sets[m.group(1)] = [(int(l), mv) for l, mv in re.findall(r"LEVEL_UP_MOVE\(\s*(\d+),\s*(MOVE_\w+)\)", m.group(2))]
        self.levelup = {}
        for s, ptr in re.findall(r"\[(SPECIES_\w+)\]\s*=\s*(s\w+LevelUpLearnset)",
                                 (REPO / "src/data/pokemon/level_up_learnset_pointers.h").read_text()):
            self.levelup[s] = sets.get(ptr, [])
        # TM/HM learnsets: .MOVE_NAME = TRUE
        self.tmhm = defaultdict(set)
        tm_text = (REPO / "src/data/pokemon/tmhm_learnsets.h").read_text()
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{\s*\.learnset\s*=\s*\{(.*?)\}\s*\}", tm_text, re.S):
            self.tmhm[m.group(1)] = {"MOVE_" + n for n in re.findall(r"\.(\w+)\s*=\s*TRUE", m.group(2))}
        self.tutor = defaultdict(set)
        tu_text = (REPO / "src/data/pokemon/tutor_learnsets.h").read_text()
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\((.*?)\),", tu_text, re.S):
            self.tutor[m.group(1)] = set(re.findall(r"TUTOR\((MOVE_\w+)\)", m.group(2)))
        self.egg = defaultdict(set)
        eg_text = (REPO / "src/data/pokemon/egg_moves.h").read_text()
        for m in re.finditer(r"egg_moves\((\w+),(.*?)\)", eg_text, re.S):
            self.egg["SPECIES_" + m.group(1)] = set(re.findall(r"MOVE_\w+", m.group(2)))
        # evolutions
        self.evos = defaultdict(list)   # species -> [(method, param, target)]
        self.prevo = {}
        ev_text = (REPO / "src/data/pokemon/evolution.h").read_text()
        parts = re.split(r"\[(SPECIES_\w+)\]\s*=", ev_text)
        for src, body in zip(parts[1::2], parts[2::2]):
            for kind, p, t in re.findall(r"\{(EVO_\w+),\s*(\w+),\s*(SPECIES_\w+)\}", body):
                kind, p = original_method(src, kind, p)  # Project Ditto
                self.evos[src].append((kind, p, t))
                self.prevo.setdefault(t, src)

    def evo_level(self, kind, param):
        """The level from which trainers use an evolution, or None."""
        if kind == "EVO_LEVEL" or kind == "EVO_LEVEL_NINJASK":
            return int(param)
        return EVO_THRESHOLDS.get(kind)

    def next_form(self, species, map_id=None):
        """(level from which trainers use it, evolved species) or None. Project Ditto's four
        level-evolving trade species (LEVEL_SOURCES) evolve at their real level, and only on
        a map where trade_evolutions.may_evolve() allows it (map_id None: never)."""
        evos = self.evos.get(species, [])
        if not evos:
            return None
        if species in BRANCH_CHOICE:
            want = BRANCH_CHOICE[species]
            if want is None:
                return None
            evos = [e for e in evos if e[2] == want]
        if species in LEVEL_SOURCES:
            if map_id is None or not may_evolve(species, map_id):
                return None
            return evolution_level(species), evos[0][2]
        usable = [(self.evo_level(k, p), t) for k, p, t in evos if self.evo_level(k, p) is not None]
        if not usable:
            return None
        return min(usable)

    def line_position(self, species):
        """(index of the species in its line, length of the line's longest chain)."""
        pos, s = 0, species
        while s in self.prevo:
            s = self.prevo[s]
            pos += 1
        length, s = 1, s
        while True:
            nxt = self.next_form(s) or ((0, self.evos[s][0][2]) if self.evos.get(s) else None)
            if not nxt:
                break
            s = nxt[1]
            length += 1
        return pos, length

    def min_level(self, species):
        """Lowest level this species can legally have (by plain level evolutions only)."""
        lvl, s = 1, species
        while s in self.prevo:
            p = self.prevo[s]
            for kind, param, t in self.evos[p]:
                if t == s and kind.startswith("EVO_LEVEL"):
                    lvl = max(lvl, int(param))
            s = p
        return lvl

    def levelup_at(self, species, level):
        return [mv for l, mv in self.levelup.get(species, []) if l <= level]

    def legal_moves(self, species, level):
        out = set()
        chain, s = [species], species
        while s in self.prevo:
            s = self.prevo[s]
            chain.append(s)
        for c in chain:
            out |= set(self.levelup_at(c, level))
            out |= self.tmhm.get(c, set())
            out |= self.tutor.get(c, set())
        out |= self.egg.get(chain[-1], set())
        return out


# ------------------------------------------------------------------ FireRed data

class FireRed:
    def __init__(self, root):
        self.root = Path(root)
        r = self.root
        self.ids = {n: int(v) for n, v in re.findall(r"#define (TRAINER_\w+)\s+(\d+)", (r / "include/constants/opponents.h").read_text())
                    if n not in ("TRAINERS_COUNT",)}
        self.trainers = {}
        text = (r / "src/data/trainers.h").read_text()
        for m in re.finditer(r"\[(TRAINER_\w+)\]\s*=\s*\{(.*?)\n    \},", text, re.S):
            b = m.group(2) + "\n"

            def g(k, b=b):
                mm = re.search(r"\." + k + r"\s*=\s*(.*?),\n", b)
                return mm.group(1).strip() if mm else None
            if g("party") is None:
                continue
            party = re.match(r"(\w+)\((sParty_\w+)\)", g("party"))
            self.trainers[m.group(1)] = dict(
                cls=g("trainerClass")[len("TRAINER_CLASS_"):], pic=g("trainerPic")[len("TRAINER_PIC_"):],
                name=re.match(r'_\("(.*)"\)', g("trainerName")).group(1), music=g("encounterMusic_gender"),
                items=re.findall(r"ITEM_\w+", g("items")), double=g("doubleBattle") == "TRUE",
                ai=g("aiFlags"), party_kind=party.group(1), party=party.group(2))
        self.parties = {}
        ptext = (r / "src/data/trainer_parties.h").read_text()
        for m in re.finditer(r"^static const struct (\w+) (sParty_\w+)\[\] = \{\n(.*?)\n\};", ptext, re.S | re.M):
            mons = []
            for mb in re.findall(r"\{\s*(\.iv.*?)\s*\}(?=,?\s*(?:\{|$))", m.group(3), re.S):
                mon = dict(iv=int(re.search(r"\.iv\s*=\s*(\d+)", mb).group(1)),
                           lvl=int(re.search(r"\.lvl\s*=\s*(\d+)", mb).group(1)),
                           species=re.search(r"\.species\s*=\s*(SPECIES_\w+)", mb).group(1))
                it = re.search(r"\.heldItem\s*=\s*(ITEM_\w+)", mb)
                mon["item"] = it.group(1) if it else None
                mv = re.search(r"\.moves\s*=\s*\{(.*?)\}", mb)
                mon["moves"] = re.findall(r"MOVE_\w+", mv.group(1)) if mv else None
                mons.append(mon)
            self.parties[m.group(2)] = mons
        # classes' names and money
        names = (r / "src/data/text/trainer_class_names.h").read_text()
        self.class_names = {c: n for c, n in re.findall(r"\[TRAINER_CLASS_(\w+)\]\s*=\s*_\(\"(.*?)\"\)", names)}
        bm = (r / "src/battle_main.c").read_text()
        money = re.search(r"gTrainerMoneyTable\[\] =\s*\{(.*?)\n\};", bm, re.S).group(1)
        self.money = {c: int(v) for c, v in re.findall(r"\{TRAINER_CLASS_(\w+),\s*(\d+)\}", money)}
        # pictures: symbol name, file names, coords
        gfx = (r / "src/data/graphics/trainers.h").read_text()
        self.pic_files = {}
        tab = (r / "src/data/trainer_graphics/front_pic_tables.h").read_text()
        sprites = re.findall(r"TRAINER_SPRITE\((\w+),\s*gTrainerFrontPic_(\w+),", tab)
        pals = dict(re.findall(r"TRAINER_PAL\((\w+),\s*gTrainerPalette_(\w+)\)", tab))
        coords = re.findall(r"\{\.size = (\d+), \.y_offset = (\d+)\}",
                            re.search(r"gTrainerFrontPicCoords\[\] =\s*\{(.*?)\n\};", tab, re.S).group(1))
        pic_ids = {n[len("TRAINER_PIC_"):]: int(v) for n, v in re.findall(r"#define (TRAINER_PIC_\w+)\s+(\d+)", (r / "include/constants/trainers.h").read_text())}
        for pic, sym in sprites:
            png = re.search(r"gTrainerFrontPic_" + sym + r"\[\] = INCBIN_U32\(\"(.*?)\.4bpp\.lz\"\)", gfx).group(1) + ".png"
            pal = re.search(r"gTrainerPalette_" + pals[pic] + r"\[\] = INCBIN_U32\(\"(.*?)\.gbapal\.lz\"\)", gfx).group(1) + ".pal"
            size, yoff = coords[pic_ids[pic]]
            self.pic_files[pic] = dict(png=png, pal=pal, size=int(size), y_offset=int(yoff))
        # where trainers appear
        self.map_dirs, self.map_ids, self.trainer_maps = self._trainer_maps()
        self.rematch_tier = self._vs_seeker()

    def _trainer_maps(self):
        r = self.root
        map_dirs = sorted(d.name for d in (r / "data/maps").iterdir() if d.is_dir())
        map_ids, script_maps = {}, defaultdict(set)
        for d in map_dirs:
            j = json.loads((r / "data/maps" / d / "map.json").read_text())
            map_ids[j["id"]] = d
            for key in ("object_events", "coord_events", "bg_events"):
                for o in j.get(key) or []:
                    if o.get("script"):
                        script_maps[o["script"]].add(d)
        refs = defaultdict(set)
        for d in map_dirs:
            p = r / "data/maps" / d / "scripts.inc"
            if p.exists():
                for t in re.findall(r"\b(TRAINER_\w+)", p.read_text()):
                    if t in self.trainers:
                        refs[t].add(d)
        for f in sorted((r / "data/scripts").glob("*.inc")):
            label = None
            for line in f.read_text().splitlines():
                m = re.match(r"^(\w+)::", line)
                if m:
                    label = m.group(1)
                    continue
                for t in re.findall(r"\b(TRAINER_\w+)", line):
                    if t in self.trainers and label:
                        maps = script_maps.get(label) or {label.split("_EventScript")[0]}
                        refs[t] |= {d for d in maps if d in map_dirs}
        self._vs_text = (r / "src/vs_seeker.c").read_text()
        for ents, mp in re.findall(r"\{\s*\{([^}]*)\}\s*,\s*MAP\((MAP_\w+)\)", self._vs_text):
            for t in re.findall(r"TRAINER_\w+", ents):
                refs[t].add(map_ids[mp])
        refs.pop("TRAINER_NONE", None)
        return map_dirs, map_ids, refs

    def _vs_seeker(self):
        tier = {}
        for ents, _ in re.findall(r"\{\s*\{([^}]*)\}\s*,\s*MAP\((MAP_\w+)\)", self._vs_text):
            items = [e.strip(" {}\n\t") for e in ents.split(",") if e.strip(" {}\n\t")]
            base = items[0]
            for i, t in enumerate(items[1:], 1):
                if t.startswith("TRAINER_") and t != base and t not in tier:
                    tier[t] = (base, i)
        return tier


# ------------------------------------------------------------------ stages

def our_map(name, ours):
    if name in ours:
        return name
    if "Kanto_" + name in ours:
        return "Kanto_" + name
    return None


def stage_levels(stage):
    return kanto_levels.STAGES[stage]


# ------------------------------------------------------------------ party building

def evolve(dex, species, level, cap_middle, map_id):
    s = species
    while True:
        nxt = dex.next_form(s, map_id)
        if not nxt or nxt[0] > level:
            return s
        if cap_middle:
            pos, length = dex.line_position(nxt[1])
            if length >= 3 and pos >= length - 1:
                return s
        s = nxt[1]


def update_moves(dex, old_species, old_level, species, level, moves, avoid=()):
    """Replace outgrown damaging level-up moves (see the module docstring)."""
    out = list(moves)
    old_lu = {mv for c in _chain(dex, old_species) for mv in dex.levelup_at(c, old_level)}
    new_lu = dex.levelup_at(species, level)
    for i, mv in enumerate(out):
        if mv == "MOVE_NONE" or mv not in old_lu or mv not in dex.moves:
            continue
        mtype, power = dex.moves[mv]
        if power == 0:
            continue
        if mv == "MOVE_FUTURE_SIGHT":
            power = 80     # ranked as before the Legacy buff, so a delayed hit is still outgrown
        best = None
        for cand in new_lu:
            ct, cp = dex.moves[cand]
            # Future Sight's 120 power lands two turns late: never a straight upgrade
            if cand == "MOVE_FUTURE_SIGHT" or cand in avoid:
                continue
            if ct == mtype and cp > power and cand not in out and (best is None or cp > dex.moves[best][1]):
                best = cand
        if best:
            out[i] = best
    return out


def _chain(dex, s):
    out = [s]
    while s in dex.prevo:
        s = dex.prevo[s]
        out.append(s)
    return out


def build(frlg):
    fr = FireRed(frlg)
    dex = Dex()
    ours = set(json.loads((REPO / "tools/ditto/import_frlg.manifest.json").read_text())["maps"])
    chosen, fr_maps, map_name, _ = import_frlg.choose_maps(frlg)
    sevii_ours = {map_name[i] for i, m in fr_maps.items() if m["name"] in import_frlg.sevii_names(chosen)}
    hand = kanto_trainer_teams.TEAMS

    # ---- which trainers, which map, which stage
    mainland, sevii = [], []
    info = {}
    for t in sorted(fr.trainer_maps, key=lambda t: fr.ids[t]):
        maps = sorted(fr.trainer_maps[t])
        ourmaps = [our_map(m, ours) for m in maps if our_map(m, ours)]
        if ourmaps and ourmaps[0] not in sevii_ours:
            stage = STAGE_OVERRIDES.get(t) or kanto_levels.stage_of(ourmaps[0])
            mainland.append(t)
            info[t] = dict(map=ourmaps[0], fr_map=maps[0], stage=stage, region="kanto")
        else:
            stages = {kanto_levels.stage_of(m) for m in ourmaps}
            if len(stages) != 1 or any(m not in sevii_ours for m in ourmaps):
                die(f"{t}: cannot place {maps}")
            sevii.append(t)
            info[t] = dict(map=None, evo_map=ourmaps[0], fr_map=maps[0], stage=STAGE_OVERRIDES.get(t) or stages.pop(), region="sevii")
    order = mainland + sevii
    if FIRST_ID + len(order) + len(SKIP_IDS) > MAX_ID - JOHTO_RESERVE:
        die(f"{len(order)} trainers leave fewer than {JOHTO_RESERVE} ids for Johto")
    ourid = {t: "TRAINER_KANTO_" + t[len("TRAINER_"):] for t in order}
    for t in hand:
        if t not in ourid:
            die(f"hand-made team for {t}, which is not imported")

    # ---- classes and pictures
    classes, pics = {}, {}
    for t in order:
        c, p = fr.trainers[t]["cls"], fr.trainers[t]["pic"]
        classes.setdefault(c, "TRAINER_CLASS_" + CLASS_REUSE[c] if c in CLASS_REUSE else "TRAINER_CLASS_KANTO_" + c)
        pics.setdefault(p, "TRAINER_PIC_KANTO_" + p)

    # ---- ordinary trainers' level scaling
    def top(t):
        return max(m["lvl"] for m in fr.parties[fr.trainers[t]["party"]])

    ordinary = [t for t in order if t not in hand and t not in fr.rematch_tier]
    span = defaultdict(list)
    for t in ordinary:
        if t not in STAGE_OVERRIDES:    # a fight moved in from another stage must not stretch this one's span
            span[info[t]["stage"]].append(top(t))
    strong_cut = {}
    for st, tops in span.items():
        tops = sorted(tops)
        strong_cut[st] = tops[min(len(tops) - 1, int(len(tops) * (1 - STRONG_FRACTION)))]

    def new_top(t):
        st = info[t]["stage"]
        lo, hi = stage_levels(st)[1]
        a, _ = kanto_levels.scale_range(top(t), top(t), min(span[st]), max(span[st]), lo, hi)
        return max(lo, min(hi, a))

    parties = {}
    for t in order:
        tr = fr.trainers[t]
        st = info[t]["stage"]
        if t in hand:
            parties[t] = hand_party(dex, t, hand[t], st)
            continue
        fr_party = fr.parties[tr["party"]]
        fr_top = max(m["lvl"] for m in fr_party)
        if t in fr.rematch_tier:
            base, tier = fr.rematch_tier[t]
            if base in hand:
                base_top = max(m["lvl"] for m in parties.get(base) or hand_party(dex, base, hand[base], info[base]["stage"])["mons"])
            else:
                base_top = new_top(base)
            target = base_top + REMATCH_STEP * tier
            strong = True
        else:
            target = new_top(t)
            strong = top(t) >= strong_cut[st]
        lo = stage_levels(st)[1][0]
        cap = st in EARLY_STAGES and not strong
        mons = []
        for m in fr_party:
            lvl = max(min(lo, target) - MAX_SPREAD, target - min(MAX_SPREAD, fr_top - m["lvl"]))
            lvl = max(1, min(100, lvl))
            sp = evolve(dex, m["species"], lvl, cap, info[t]["map"] or info[t]["evo_map"])
            mon = dict(iv=m["iv"], lvl=lvl, species=sp, item=m["item"])
            if m["moves"] is not None:
                mon["moves"] = [UNLEARNABLE.get((sp, mv), mv)
                                for mv in update_moves(dex, m["species"], m["lvl"], sp, lvl, m["moves"])]
            mons.append(mon)
        parties[t] = dict(mons=mons, kind=tr["party_kind"], ai=tr["ai"], items=tr["items"])
    if HAND_ERRORS:
        die("hand-made teams (tools/ditto/kanto_trainer_teams.py):\n  " + "\n  ".join(sorted(set(HAND_ERRORS))))
    for t, p in parties.items():
        for m in p["mons"]:
            if m["species"] not in dex.species:
                die(f"{t}: {m['species']} is not a Gen 1-3 species here")
            for mv in m.get("moves") or []:
                if mv != "MOVE_NONE" and mv not in dex.moves:
                    die(f"{t}: unknown move {mv}")
            if m["item"] and m["item"] not in dex.items:
                die(f"{t}: unknown item {m['item']}")
    return fr, dex, order, mainland, sevii, info, ourid, classes, pics, parties


HAND_ERRORS = []
# Moves FireRed's own teams have from FireRed's learnsets that the species cannot learn here
# (check_trainer_moves.py lists them).
UNLEARNABLE = {
    ("SPECIES_NIDOQUEEN", "MOVE_SUPERPOWER"): "MOVE_EARTHQUAKE",
    ("SPECIES_NIDOKING", "MOVE_MEGAHORN"): "MOVE_EARTHQUAKE",
    ("SPECIES_ONIX", "MOVE_DRAGON_BREATH"): "MOVE_IRON_TAIL",
}
# Moves hand-made teams may not use even if the data allows them: Rock Climb is HM10 here
# but a Gen 4 move.
DISALLOWED_MOVES = {"MOVE_ROCK_CLIMB"}


def hand_party(dex, t, team, stage):
    """A hand-made team (tools/ditto/kanto_trainer_teams.py), checked for legality.
    Problems are collected in HAND_ERRORS and reported together."""
    def err(msg):
        HAND_ERRORS.append(f"{t}: {msg}")

    kind, st = team.get("base", ("ace", stage))
    lv = stage_levels(st)
    ref = {"ace": lv[2], "trainer_max": lv[1][1], "trainer_min": lv[1][0]}[kind]
    if ref is None:
        die(f"{t}: stage {st} has no {kind} level")
    ref += team.get("shift", 0)
    mons = []
    for entry in team["party"]:
        species, off, item, moves = entry[:4]
        sp = "SPECIES_" + species
        lvl = ref + off
        if sp not in dex.species:
            err(f"{sp} is not a Gen 1-3 species")
            continue
        if lvl < dex.min_level(sp):
            err(f"{sp} cannot be level {lvl} (evolves at {dex.min_level(sp)})")
        if moves == "auto":
            bands = [m for l, m in kanto_trainer_teams.MOVESETS.get(species, []) if l <= lvl]
            if not bands:
                err(f"no MOVESETS entry for {species} at {lvl}")
                bands = [[]]
            moves = bands[-1]
        mvs = ["MOVE_" + m for m in moves] + ["MOVE_NONE"] * (4 - len(moves))
        legal = dex.legal_moves(sp, lvl)
        for mv in mvs:
            if mv == "MOVE_NONE":
                continue
            if mv not in dex.moves:
                err(f"unknown move {mv}")
            elif mv not in legal or mv in DISALLOWED_MOVES:
                err(f"{sp} cannot have {mv} at level {lvl} in Gen 3")
        if len(set(mvs) - {"MOVE_NONE"}) != len([m for m in mvs if m != "MOVE_NONE"]):
            err(f"{sp} has a move twice")
        it = "ITEM_" + item if item else None
        if it and it not in dex.items:
            err(f"unknown item {it}")
        mons.append(dict(iv=team.get("iv", 200), lvl=lvl, species=sp, item=it, moves=mvs))
    return dict(mons=mons, kind="ITEM_CUSTOM_MOVES", ai=team["ai"], items=["ITEM_" + i for i in team.get("bag", [])],
                draft=team.get("draft", False))


# ------------------------------------------------------------------ writing

STRUCT = {"NO_ITEM_DEFAULT_MOVES": "TrainerMonNoItemDefaultMoves", "NO_ITEM_CUSTOM_MOVES": "TrainerMonNoItemCustomMoves",
          "ITEM_DEFAULT_MOVES": "TrainerMonItemDefaultMoves", "ITEM_CUSTOM_MOVES": "TrainerMonItemCustomMoves"}

HEADER = "// Generated by tools/ditto/import_frlg_trainers.py from pret/pokefirered. Do not edit by hand;\n" \
         "// change the importer, tools/ditto/kanto_trainer_teams.py or tools/ditto/kanto_levels.py and re-run.\n"


def party_symbol(fr, t):
    return "sParty_Kanto" + fr.trainers[t]["party"][len("sParty_"):]


def write_all(frlg, fr, dex, order, mainland, sevii, info, ourid, classes, pics, parties):
    em_trainers_h = (REPO / "include/constants/trainers.h").read_text()
    # the Johto tool's block comes after Kanto's: its ids must not move ours
    em_trainers_h = re.sub(r"// BEGIN ditto:import_crystal_trainers:.*?// END ditto:import_crystal_trainers:\w+\n", "", em_trainers_h, flags=re.S)
    pic_base = max(int(v) for v in re.findall(r"#define TRAINER_PIC_(?!KANTO_|JOHTO_)\w+\s+(\d+)", em_trainers_h)) + 1
    class_base = max(int(v, 0) for v in re.findall(r"#define TRAINER_CLASS_(?!KANTO_|JOHTO_)\w+\s+(0x[0-9a-fA-F]+|\d+)", em_trainers_h)) + 1
    new_classes = [c for c in classes if classes[c].startswith("TRAINER_CLASS_KANTO_")]
    pic_list = list(pics)
    if pic_base + len(pic_list) > 255 or class_base + len(new_classes) > 255:
        die("trainerPic / trainerClass are u8: too many")

    # constants/trainers.h: pictures and classes
    body = "// FireRed's trainer pictures and classes, for Kanto and the Sevii Islands.\n"
    for i, p in enumerate(pic_list):
        body += f"#define {pics[p]:<40} {pic_base + i}\n"
    body += "\n"
    for i, c in enumerate(new_classes):
        body += f"#define {classes[c]:<40} 0x{class_base + i:x}\n"
    put_block(REPO / "include/constants/trainers.h", "constants", body, before_regex(r"^#endif\s*//\s*GUARD_TRAINERS_H"))

    # opponents_kanto.h: ids
    lines = [HEADER, "#ifndef GUARD_CONSTANTS_OPPONENTS_KANTO_H", "#define GUARD_CONSTANTS_OPPONENTS_KANTO_H", "",
             "// FireRed's trainers. Kanto mainland (including the Elite Four, the champion and",
             "// Vs. Seeker rematch variants), then the Sevii Islands. FireRed's TRAINER_X is",
             "// TRAINER_KANTO_X here; tools/ditto/frlg_trainer_map.py maps one to the other.", ""]
    n = FIRST_ID
    lines.append(f"#define TRAINERS_KANTO_START {n}")
    def assign(t):
        nonlocal n
        while n in SKIP_IDS:
            lines.append(f"// {n} is skipped: it is {SKIP_IDS[n]}")
            n += 1
        lines.append(f"#define {ourid[t]:<48} {n}")
        n += 1

    for t in mainland:
        assign(t)
    lines.append(f"#define TRAINERS_KANTO_END {n}")
    lines += ["", f"#define TRAINERS_SEVII_START {n}"]
    for t in sevii:
        assign(t)
    lines += [f"#define TRAINERS_SEVII_END {n}", "", "#endif // GUARD_CONSTANTS_OPPONENTS_KANTO_H", ""]
    write_if_changed(REPO / "include/constants/opponents_kanto.h", "\n".join(lines))
    last_id = n

    # pictures: PNG with FireRed's palette, INCGFX lines, tables
    gfx_lines, coords, sprites, pals, anims = [], [], [], [], []
    for p in pic_list:
        f = fr.pic_files[p]
        stem = "kanto_" + p.lower()
        dst = REPO / "graphics/trainers/front_pics" / f"{stem}.png"
        write_if_changed(dst, port_png(frlg / f["png"], frlg / f["pal"]), binary=True)
        sym = "Kanto" + camel(p)
        gfx_lines.append(f'const u32 gTrainerFrontPic_{sym}[] = INCGFX_U32("graphics/trainers/front_pics/{stem}.png", ".4bpp.lz");')
        gfx_lines.append(f'const u32 gTrainerPalette_{sym}[] = INCGFX_U32("graphics/trainers/front_pics/{stem}.png", ".gbapal.lz");')
        name = pics[p][len("TRAINER_PIC_"):]
        coords.append(f"    [{pics[p]}] = {{.size = {f['size']}, .y_offset = {f['y_offset']}}},")
        sprites.append(f"    TRAINER_SPRITE({name}, gTrainerFrontPic_{sym}, TRAINER_PIC_SIZE),")
        pals.append(f"    TRAINER_PAL({name}, gTrainerPalette_{sym}),")
        anims.append(f"    [{pics[p]}] = sAnims_Kanto,")
    put_block(REPO / "src/data/graphics/trainers.h", "pics", "\n".join(gfx_lines), lambda text: len(text))
    externs = [re.sub(r"^const (u32 \w+\[\]).*", r"extern const \1;", l) for l in gfx_lines]
    put_block(REPO / "include/graphics.h", "pics", "\n".join(externs), before_regex(r"^extern const u8 gTrainerBackPic_Brendan\[\];"))
    tab = REPO / "src/data/trainer_graphics/front_pic_tables.h"
    put_block(tab, "coords", "\n".join(coords), before_array_end("gTrainerFrontPicCoords[]"), "    ")
    put_block(tab, "sprites", "\n".join(sprites), before_array_end("gTrainerFrontPicTable[]"), "    ")
    put_block(tab, "palettes", "\n".join(pals), before_array_end("gTrainerFrontPicPaletteTable[]"), "    ")
    an = REPO / "src/data/trainer_graphics/front_pic_anims.h"
    put_block(an, "anim", "static const union AnimCmd *const sAnims_Kanto[] ={\n    sAnim_GeneralFrame0,\n};\n",
              before_regex(r"^const union AnimCmd \*const \*const gTrainerFrontAnimsPtrTable"))
    put_block(an, "anims", "\n".join(anims), before_array_end("gTrainerFrontAnimsPtrTable[]"), "    ")

    # class names and money
    names = [f'    [{classes[c]}] = _("{fr.class_names[c]}"),' for c in new_classes]
    put_block(REPO / "src/data/text/trainer_class_names.h", "names", "\n".join(names), before_array_end("gTrainerClassNames"), "    ")
    money = [f"    {{{classes[c]}, {fr.money[c]}}}," for c in new_classes if c in fr.money]
    put_block(REPO / "src/battle_main.c", "money", "\n".join(money), before_regex(r"^\s*\{0xFF, 5\}"), "    ")

    # parties
    out = [HEADER, "// FireRed's trainer parties, re-levelled for Project Ditto. Hand-made teams come from",
           "// tools/ditto/kanto_trainer_teams.py; the rules for the others are in the importer.", ""]
    for t in order:
        p = parties[t]
        if p.get("draft"):
            out.append("// First draft (later leg): tune before Indigo / Viridian Gym content lands.")
        out.append(f"static const struct {STRUCT[p['kind']]} {party_symbol(fr, t)}[] = {{")
        for m in p["mons"]:
            out.append("    {")
            out.append(f"    .iv = {m['iv']},")
            out.append(f"    .lvl = {m['lvl']},")
            out.append(f"    .species = {m['species']},")
            if "ITEM" in p["kind"] and not p["kind"].startswith("NO_ITEM"):
                out.append(f"    .heldItem = {m['item'] or 'ITEM_NONE'},")
            if "CUSTOM" in p["kind"]:
                out.append(f"    .moves = {{{', '.join(m['moves'])}}},")
            out.append("    },")
        out.append("};\n")
    write_if_changed(REPO / "src/data/trainer_parties_kanto.h", "\n".join(out))

    # trainers
    out = [HEADER, "// Included inside gTrainers[] in src/data/trainers.h.", ""]
    for t in order:
        tr, p = fr.trainers[t], parties[t]
        name = KANTO_RIVAL_NAME if tr["cls"] in RIVAL_CLASSES or tr["pic"] in RIVAL_PICS else tr["name"]
        items = ", ".join(p["items"])
        out += [f"    [{ourid[t]}] =", "    {",
                f"        .trainerClass = {classes[tr['cls']]},",
                f"        .encounterMusic_gender = {tr['music']},",
                f"        .trainerPic = {pics[tr['pic']]},",
                f'        .trainerName = _("{name}"),',
                f"        .items = {{{items}}},",
                f"        .doubleBattle = {'TRUE' if tr['double'] else 'FALSE'},",
                f"        .aiFlags = {p['ai']},",
                f"        .party = {p['kind']}({party_symbol(fr, t)}),",
                "    },", ""]
    write_if_changed(REPO / "src/data/trainers_kanto.h", "\n".join(out))

    # map for the placement tool
    out = ['"""FireRed trainer constant -> Project Ditto trainer constant. Generated by',
           'tools/ditto/import_frlg_trainers.py; do not edit by hand."""', "",
           "FRLG_TRAINERS = {"]
    for t in order:
        out.append(f'    "{t}": "{ourid[t]}",')
    out += ["}", "",
            "# Where each trainer was found in FireRed (map folder name), for reference.",
            "FRLG_TRAINER_MAPS = {"]
    for t in order:
        out.append(f'    "{t}": "{info[t]["fr_map"]}",')
    out += ["}", ""]
    write_if_changed(REPO / "tools/ditto/frlg_trainer_map.py", "\n".join(out))
    return last_id, new_classes, pic_list, pic_base, class_base


def block_free(text):
    return re.sub(r"// BEGIN " + re.escape(TAG) + r".*?// END " + re.escape(TAG) + r":\w+\n", "", text, flags=re.S)


def port_png(png, pal):
    """FireRed's front picture as a 64x64 4bpp PNG carrying FireRed's palette file."""
    im = Image.open(png)
    if im.size != (64, 64) or im.mode != "P":
        die(f"{png}: expected a 64x64 indexed PNG, got {im.size} {im.mode}")
    colors = [tuple(int(x) for x in l.split()) for l in pal.read_text().splitlines()[3:19]]
    if len(colors) != 16:
        die(f"{pal}: expected 16 colours")
    if max(im.tobytes()) > 15:
        die(f"{png}: uses more than 16 colours")
    im = im.copy()
    im.putpalette([c for rgb in colors for c in rgb])
    import io
    buf = io.BytesIO()
    im.save(buf, format="PNG", bits=4, optimize=False)
    return buf.getvalue()


def ensure_hooks(last_id):
    """One-time wiring: include lines and sizes in hand-maintained files (idempotent)."""
    opp = REPO / "include/constants/opponents.h"
    put_block(opp, "include", '#include "constants/opponents_kanto.h"\n'
              "#if TRAINERS_SEVII_END > MAX_TRAINERS_COUNT\n#error \"Kanto trainer ids pass MAX_TRAINERS_COUNT\"\n#endif",
              before_regex(r"^#endif\s*//\s*GUARD_CONSTANTS_OPPONENTS_H"))
    data_c = REPO / "src/data.c"
    put_block(data_c, "parties", '#include "data/trainer_parties_kanto.h"', before_regex(r'^#include "data/trainers.h"'))
    tr = REPO / "src/data/trainers.h"
    put_block(tr, "trainers", '#include "trainers_kanto.h"', lambda text: text.rstrip().rfind("};"))


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    frlg = Path(args[0])
    if "--legal" in args:
        i = args.index("--legal")
        dex = Dex()
        sp, lvl = "SPECIES_" + args[i + 1].upper(), int(args[i + 2])
        legal = sorted(dex.legal_moves(sp, lvl), key=lambda m: (dex.moves[m][0], -dex.moves[m][1]))
        print(f"{sp} at {lvl} (min level {dex.min_level(sp)}):")
        for m in legal:
            print(f"  {m[5:]:<18} {dex.moves[m][0][5:]:<9} {dex.moves[m][1]}")
        return
    fr, dex, order, mainland, sevii, info, ourid, classes, pics, parties = build(frlg)
    last_id, new_classes, pic_list, pic_base, class_base = write_all(frlg, fr, dex, order, mainland, sevii, info, ourid, classes, pics, parties)
    ensure_hooks(last_id)
    editor_overrides.apply_trainers("kanto")
    kanto_end = FIRST_ID + len(mainland)
    kanto_end += sum(1 for i in SKIP_IDS if i < kanto_end)
    print(f"trainers: {len(mainland)} Kanto ({FIRST_ID}-{kanto_end - 1}), "
          f"{len(sevii)} Sevii ({kanto_end}-{last_id - 1}); {MAX_ID - last_id} ids left"
          + "".join(f"; {i} skipped ({n})" for i, n in SKIP_IDS.items() if i < last_id))
    reused = sorted(c for c in classes if c not in new_classes)
    print(f"classes: {len(new_classes)} new ({', '.join(new_classes)}), {len(reused)} reused from Emerald")
    print(f"pictures: {len(pic_list)} ported from FireRed (TRAINER_PIC_KANTO_*, {pic_base}-{pic_base + len(pic_list) - 1})")
    if "--summary" in args:
        for t in order:
            p = parties[t]
            mons = ", ".join(f"{m['species'][8:].title()} {m['lvl']}" for m in p["mons"])
            print(f"  {ourid[t]:<52} {info[t]['stage']:<12} {mons}")


if __name__ == "__main__":
    main()
