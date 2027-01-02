#!/usr/bin/env python3
"""Import Crystal's trainers (ids, classes, pictures and parties) from a pret/pokecrystal checkout.
Placement on the maps is import_crystal_events.py's job; it looks trainers up in the generated
tools/ditto/crystal_trainer_map.py. Run this tool first.

Usage:
    python3 tools/ditto/import_crystal_trainers.py /path/to/pokecrystal [--summary]

--summary prints every generated party.

This is the Johto counterpart of import_frlg_trainers.py and shares its rules and code (species
data, the evolution rule, the move-legality check). Read that tool's docstring for the rules; what
differs is below.

Which trainers
--------------
Every Crystal trainer that a Johto map we imported uses: the `trainer` macro on a map (the 244
ordinary trainers), the scripted leaders (`loadtrainer`), the rival's first four fights, the Rocket
executives and Mt. Silver's Red, and the other scripted fights on our maps (Eusine, the Dojo's
Kiyo, the Sage Li, Officers Dirk and Keith, Jaime, the Rocket grunts of the radio tower and the
base). Crystal's rematch (phone) variants of an ordinary trainer, JOEY2..JOEY5 and the like, are
skipped: only the first of each is generated. The skipped ones are listed in the output.

Ids are TRAINER_JOHTO_<Crystal constant>, from TRAINERS_JOHTO_START (the end of the Sevii run in
constants/opponents_kanto.h) up, in Crystal's class order then Crystal's order within a class.
Beat flags come from the second trainer-flag range (TRAINER_FLAG()), so no save space is used.
TRAINERS_COUNT becomes the end of the Johto run.

Classes and pictures
--------------------
CLASS_MAP below gives every Crystal class an Emerald class (or a Kanto-ported one, or a new
TRAINER_CLASS_JOHTO_* where nothing is near enough: the new classes only add a name and a prize
money multiplier) and a picture. The leaders, SILVER, the Rocket executives, the Kimono Girls, sages,
mediums and EUSINE have Johto's own (make_johto_trainer_pics.py, run first); every other picture is a
stand-in, the nearest of Emerald's or FireRed's. The mapping is a table to edit, not a decision.
Encounter music: Crystal's per-class song, stored as the nearest Emerald encounter id
(ENCOUNTER_IDS) and turned back into Crystal's song for Johto trainer ids in
PlayTrainerEncounterMusic. The female bit comes from Crystal's class genders.

Parties
-------
* Species, party size, order and held items are Crystal's. Levels come from
  tools/ditto/johto_levels.py: a trainer's stage is the stage of the first map that uses it; each
  party's top level is scaled from the stage's span of Crystal top levels into the stage's trainer
  band (Kanto's rule), the others keep their distance below it (at most MAX_SPREAD). The stage's
  ace / trainer_max band is used for bosses (tools/ditto/johto_trainer_teams.py).
* Evolution: as Kanto's (import_frlg_trainers.py: level evolutions, stones from 36, trade 40,
  friendship 38; trade-with-item never fires). Every Johto level is above 50, so nothing is held
  back at a middle form.
* Moves: a Pokemon keeps Crystal's custom moves only if every one of them is a Gen 3 move its
  (evolved) species can learn there at its new level (level-up, TM/HM, tutor, egg, through its
  pre-evolutions). Then outgrown damaging level-up moves are swapped for the strongest move of the
  same type (Kanto's rule), and empty slots are filled with the level-up moves it would have by
  default. Otherwise the Pokemon takes its default level-up moves for its level (written out
  explicitly, which is what the engine would pick). Trainers with no custom moves anywhere use the
  engine's default moves.
* AI flags and bag items come from Crystal's class attributes (AI_MAP, ITEM_MAP); IVs from the
  class's DVs.

The leaders' and executives' teams are authored (`party` in johto_trainer_teams.py).

Single-species teams
--------------------
An ordinary trainer with two or more Pokemon that are all one species (after evolution) keeps the
first and last and has the others swapped (a team of two: the first). Excluded: gym maps (their
themes stay), TWINS, and Magikarp teams (the joke stays). Each swap, at its slot's level, is a
species from the wild tables (grass, water, fishing) of the trainer's map and the maps next to it
(warps and connections), evolved to fit the level, matching the class theme (CLASS_THEMES, BIRDS)
and not already on the team; if none fits, the search widens one map step at a time. Among those
(sorted by name) the pick is SHA-256("<Crystal constant>:<slot>"), so a re-run gives the same
result unless the wild tables or maps change; FIXED_SWAPS overrides it, and LEGACY_TEAMS
replaces a whole team first. A swapped Pokemon takes its default level-up moves;
level and held item stay.

Generated, owned by this tool (re-running rewrites them; a second run changes nothing):
  include/constants/opponents_johto.h, src/data/trainers_johto.h, src/data/trainer_parties_johto.h,
  tools/ditto/crystal_trainer_map.py, and the blocks marked ditto:import_crystal_trainers in
  include/constants/trainers.h, src/data/text/trainer_class_names.h and src/battle_main.c (money
  table). The includes in opponents.h, data.c and trainers.h are written once.
"""
import hashlib
import json
import re
import sys
from collections import Counter, OrderedDict, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import editor_overrides  # noqa: E402
import import_frlg_trainers as kt  # noqa: E402  (Dex, evolve, update_moves and the evolution rules)
import johto_levels  # noqa: E402
import johto_trainer_teams  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
TAG = "ditto:import_crystal_trainers"
MAX_ID = 864 + 1408     # MAX_TRAINERS_COUNT
MAX_SPREAD = kt.MAX_SPREAD
SKIP_IDS = kt.SKIP_IDS
MANIFEST = REPO / "tools/ditto/import_crystal.manifest.json"

# ------------------------------------------------------------------ tunable tables

# Species with several evolutions that Johto trainers use (the Kanto table covers the rest).
JOHTO_BRANCH_CHOICE = {"SPECIES_POLIWHIRL": "SPECIES_POLIWRATH", "SPECIES_SLOWPOKE": "SPECIES_SLOWBRO"}

# Crystal class -> (our class, our picture, note). "new:NAME" makes TRAINER_CLASS_JOHTO_NAME with
# that display name (the number after it is its prize money multiplier, Crystal's base reward).
# Pictures that are not JOHTO_* are stand-ins (see the docstring).
L = "TRAINER_CLASS_"
P = "TRAINER_PIC_"
CLASS_MAP = {
    # the leaders and SILVER have their own (tools/ditto/make_johto_trainer_pics.py)
    "FALKNER": (L + "LEADER", P + "JOHTO_FALKNER"),
    "WHITNEY": (L + "LEADER", P + "JOHTO_WHITNEY"),
    "BUGSY": (L + "LEADER", P + "JOHTO_BUGSY"),
    "MORTY": (L + "LEADER", P + "JOHTO_MORTY"),
    "PRYCE": (L + "LEADER", P + "JOHTO_PRYCE"),
    "JASMINE": (L + "LEADER", P + "JOHTO_JASMINE"),
    "CHUCK": (L + "LEADER", P + "JOHTO_CHUCK"),
    "CLAIR": (L + "LEADER", P + "JOHTO_CLAIR"),
    "RIVAL1": (L + "RIVAL", P + "JOHTO_RIVAL1"),
    "RED": ("new:{PKMN} TRAINER:25", P + "RED"),
    "SCIENTIST": (L + "KANTO_SCIENTIST", P + "KANTO_SCIENTIST"),
    "YOUNGSTER": (L + "YOUNGSTER", P + "YOUNGSTER"),
    "SCHOOLBOY": (L + "SCHOOL_KID", P + "SCHOOL_KID_M"),
    "BIRD_KEEPER": (L + "BIRD_KEEPER", P + "BIRD_KEEPER"),
    "LASS": (L + "LASS", P + "LASS"),
    "COOLTRAINERM": (L + "COOLTRAINER", P + "COOLTRAINER_M"),
    "COOLTRAINERF": (L + "COOLTRAINER", P + "COOLTRAINER_F"),
    "BEAUTY": (L + "BEAUTY", P + "BEAUTY"),
    "POKEMANIAC": (L + "POKEMANIAC", P + "POKEMANIAC"),
    "GRUNTM": (L + "KANTO_TEAM_ROCKET", P + "KANTO_ROCKET_GRUNT_M"),
    "GRUNTF": (L + "KANTO_TEAM_ROCKET", P + "KANTO_ROCKET_GRUNT_F"),
    "GENTLEMAN": (L + "GENTLEMAN", P + "GENTLEMAN"),
    "SKIER": ("new:SKIER:18", P + "BATTLE_GIRL"),
    "TEACHER": ("new:TEACHER:18", P + "EXPERT_F"),
    "BUG_CATCHER": (L + "BUG_CATCHER", P + "BUG_CATCHER"),
    "FISHER": (L + "FISHERMAN", P + "FISHERMAN"),
    "SWIMMERM": (L + "SWIMMER_M", P + "SWIMMER_M"),
    "SWIMMERF": (L + "SWIMMER_F", P + "SWIMMER_F"),
    "SAILOR": (L + "SAILOR", P + "SAILOR"),
    "SUPER_NERD": (L + "KANTO_SUPER_NERD", P + "KANTO_SUPER_NERD"),
    "GUITARIST": (L + "GUITARIST", P + "GUITARIST"),
    "HIKER": (L + "HIKER", P + "HIKER"),
    "BIKER": (L + "KANTO_BIKER", P + "KANTO_BIKER"),
    "BURGLAR": (L + "KANTO_BURGLAR", P + "KANTO_BURGLAR"),
    "FIREBREATHER": (L + "KINDLER", P + "KINDLER"),
    "JUGGLER": (L + "KANTO_JUGGLER", P + "KANTO_JUGGLER"),
    "BLACKBELT_T": (L + "BLACK_BELT", P + "BLACK_BELT"),
    "EXECUTIVEM": ("new:EXECUTIVE:18", P + "JOHTO_EXECUTIVE_M"),
    "EXECUTIVEF": ("new:EXECUTIVE:18", P + "JOHTO_EXECUTIVE_F"),
    "PSYCHIC_T": (L + "PSYCHIC", P + "PSYCHIC_M"),
    "PICNICKER": (L + "PICNICKER", P + "PICNICKER"),
    "CAMPER": (L + "CAMPER", P + "CAMPER"),
    "SAGE": ("new:SAGE:8", P + "JOHTO_SAGE"),
    "MEDIUM": ("new:MEDIUM:10", P + "JOHTO_MEDIUM"),
    "BOARDER": ("new:BOARDER:18", P + "RUNNING_TRIATHLETE_M"),
    "POKEFANM": (L + "POKEFAN", P + "POKEFAN_M"),
    "POKEFANF": (L + "POKEFAN", P + "POKEFAN_F"),
    "KIMONO_GIRL": ("new:KIMONO GIRL:18", P + "JOHTO_KIMONO_GIRL"),
    "TWINS": (L + "TWINS", P + "TWINS"),
    "OFFICER": ("new:OFFICER:10", P + "COLLECTOR"),
    "MYSTICALMAN": ("new:MYSTICALMAN:25", P + "JOHTO_MYSTICALMAN"),
}

# Crystal's encounter song -> Emerald encounter-music id stored in the trainer (and back, in
# PlayTrainerEncounterMusic, for Johto ids).
ENCOUNTER_IDS = {
    "MUSIC_YOUNGSTER_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_MALE", 0),
    "MUSIC_BEAUTY_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_FEMALE", 1),
    "MUSIC_LASS_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_GIRL", 2),
    "MUSIC_POKEMANIAC_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_SUSPICIOUS", 3),
    "MUSIC_OFFICER_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_INTENSE", 4),
    "MUSIC_SAGE_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_COOL", 5),
    "MUSIC_ROCKET_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_AQUA", 6),
    "MUSIC_KIMONO_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_TWINS", 9),
    "MUSIC_MYSTICALMAN_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_ELITE_FOUR", 10),
    "MUSIC_HIKER_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_HIKER", 11),
    "MUSIC_RIVAL_ENCOUNTER": ("TRAINER_ENCOUNTER_MUSIC_INTERVIEWER", 12),
}
FEMALE_FIX = {"BUGSY": False}     # Crystal's genders table marks Bugsy female by mistake

# Crystal's class AI flags -> Emerald's.
AI_MAP = [("AI_BASIC", "AI_SCRIPT_CHECK_BAD_MOVE"),
          ("AI_AGGRESSIVE|AI_OFFENSIVE|AI_TYPES", "AI_SCRIPT_TRY_TO_FAINT"),
          ("AI_SMART|AI_SETUP|AI_OPPORTUNIST", "AI_SCRIPT_CHECK_VIABILITY")]
ITEM_MAP = {"HYPER_POTION": "ITEM_HYPER_POTION", "FULL_HEAL": "ITEM_FULL_HEAL", "MAX_POTION": "ITEM_MAX_POTION",
            "FULL_RESTORE": "ITEM_FULL_RESTORE", "DIRE_HIT": "ITEM_DIRE_HIT"}

OHKO_MOVES = {"MOVE_FISSURE", "MOVE_GUILLOTINE", "MOVE_HORN_DRILL", "MOVE_SHEER_COLD"}

# The single-species rule: what each class keeps (types after evolution; a class not listed takes
# anything), the birds of a Bird Keeper, what is never swapped in and the weakest base stat total.
CLASS_THEMES = {
    "SCIENTIST": ("ELECTRIC", "POISON", "STEEL", "PSYCHIC"), "SUPER_NERD": ("ELECTRIC", "POISON", "STEEL"),
    "GRUNTM": ("POISON", "DARK"), "GRUNTF": ("POISON", "DARK"),
    "FISHER": ("WATER",), "SWIMMERM": ("WATER",), "SWIMMERF": ("WATER",), "SAILOR": ("WATER", "FIGHTING"),
    "HIKER": ("ROCK", "GROUND", "FIGHTING"), "BLACKBELT_T": ("FIGHTING",), "PSYCHIC_T": ("PSYCHIC",),
    "SAGE": ("GRASS", "GHOST", "PSYCHIC"), "MEDIUM": ("GHOST", "PSYCHIC"), "BUG_CATCHER": ("BUG",),
    "POKEMANIAC": ("GROUND", "ROCK", "DRAGON", "WATER"), "FIREBREATHER": ("FIRE",),
    "JUGGLER": ("ELECTRIC", "PSYCHIC"), "BEAUTY": ("NORMAL", "GRASS", "WATER", "FAIRY"),
    "GENTLEMAN": ("NORMAL", "FIRE"), "OFFICER": ("NORMAL", "FIRE", "DARK", "FIGHTING"),
    "POKEFANM": ("NORMAL", "FAIRY", "ELECTRIC"), "POKEFANF": ("NORMAL", "FAIRY", "ELECTRIC"),
    "PICNICKER": ("NORMAL", "GRASS", "FIRE", "FAIRY"),
}
BIRDS = {"PIDGEY", "PIDGEOTTO", "PIDGEOT", "SPEAROW", "FEAROW", "FARFETCHD", "DODUO", "DODRIO", "HOOTHOOT",
         "NOCTOWL", "NATU", "XATU", "MURKROW", "SKARMORY", "TAILLOW", "SWELLOW", "WINGULL", "PELIPPER",
         "DELIBIRD", "SWABLU", "ALTARIA"}
NEVER_SWAP_IN = {"MAGIKARP", "UNOWN", "RAIKOU", "ENTEI", "SUICUNE", "LUGIA", "HO_OH", "CELEBI", "ARTICUNO",
                 "ZAPDOS", "MOLTRES", "MEWTWO", "MEW"}
MIN_SWAP_BST = 300
# Swaps fixed by hand, whatever the wild tables say: (Crystal constant, slot) -> species. Sasha kept
# these three Rocket teams when the wild tables would have given each a MUK (2026-12-23).
FIXED_SWAPS = {("GRUNTM_3", 0): "SPECIES_TENTACRUEL", ("GRUNTM_5", 1): "SPECIES_TENTACRUEL",
               ("GRUNTM_5", 2): "SPECIES_GENGAR", ("GRUNTM_5", 3): "SPECIES_VICTREEBEL",
               ("GRUNTF_3", 0): "SPECIES_TENTACRUEL"}

# Teams of one species varied by hand (Sasha, 2026-12-23), mostly with Crystal Legacy's Pokemon, evolved
# for our levels: Crystal constant -> species. The last has the team's top level, the others one less
# (never below the old team's lowest). These go before the rule above, gym maps and Magikarp included.
LEGACY_TEAMS = {
    "MITCH": "DITTO ELECTRODE",
    "ALAN1": "TANGELA ARCANINE",
    "CHAD1": "MR_MIME MAGNETON",
    "ROD": "XATU PIDGEOT",
    "JOSE1": "FEAROW PIDGEOT DODRIO FARFETCHD",
    "BRIDGET": "AIPOM TOGETIC WIGGLYTUFF",
    "CONNIE1": "RAPIDASH VICTREEBEL AZUMARILL",
    "PAUL": "KINGDRA DRAGONAIR DRAGONITE",
    "CODY": "SEADRA GOLDUCK DRAGONITE",
    "MIKE": "GYARADOS VAPOREON DRAGONITE",
    "BRIAN": "SCIZOR SNEASEL URSARING SANDSLASH",
    "ALLEN": "ELECTABUZZ CHARIZARD",
    "DARIN": "DRAGONAIR GYARADOS DRAGONITE",
    "FRAN": "SEADRA GYARADOS DRAGONITE",
    "LOLA": "MANTINE LANTURN DRAGONITE",
    "BETH1": "AMPHAROS MILTANK LANTURN GENGAR RAPIDASH",
    "VICTORIA": "FURRET URSARING FURRET",
    "SAMANTHA": "CLEFABLE PERSIAN",
    "LARRY": "PUPITAR SLOWBRO",
    "BEN": "BLASTOISE SLOWBRO",
    "BRENT1": "VENUSAUR LICKITUNG",
    "RON": "CHARIZARD NIDOKING",
    "ZACH": "TYRANITAR HERACROSS RHYDON",
    "SHIRLEY": "CLEFABLE WIGGLYTUFF",
    "JOSH": "YANMA PARASECT",
    "ARNIE1": "YANMA VENOMOTH",
    "JUSTIN": "MAGIKARP MAGIKARP MAGIKARP TENTACRUEL",
    "RAYMOND": "MAGIKARP MAGIKARP MAGIKARP VAPOREON",
    "MATHEW": "QWILFISH KINGLER",
    "ELAINE": "LANTURN STARMIE",
    "DENISE": "LAPRAS DEWGONG",
    "HARRY": "POLIWRATH QUAGSIRE",
    "TIFFANY1": "WIGGLYTUFF CLEFABLE",
    "TODD1": "AZUMARILL GOLDUCK",
    "TED": "URSARING NIDOKING PRIMEAPE",
    "JEFFREY": "MISDREAVUS GENGAR",
    "PING": "GENGAR MISDREAVUS GENGAR MISDREAVUS GENGAR",
    "MARTHA": "GENGAR HOUNDOOM GENGAR",
    "RONALD": "DEWGONG DELIBIRD DEWGONG",
    "BRAD": "SNEASEL PILOSWINE",
    "DOUGLAS": "CLOYSTER DEWGONG CLOYSTER",
    "DEREK1": "RAPIDASH RAICHU",
    "JAIME": "UMBREON PERSIAN",
}

# Crystal move and item names that normalising (dropping punctuation) does not resolve.
MOVE_ALIASES = {"PSYCHIC_M": "MOVE_PSYCHIC", "SMOKESCREEN": "MOVE_SMOKESCREEN", "DOUBLESLAP": "MOVE_DOUBLE_SLAP",
                "SONICBOOM": "MOVE_SONIC_BOOM", "VICEGRIP": "MOVE_VICE_GRIP", "SOLARBEAM": "MOVE_SOLAR_BEAM",
                "SELFDESTRUCT": "MOVE_SELF_DESTRUCT", "DYNAMICPUNCH": "MOVE_DYNAMIC_PUNCH",
                "THUNDERPUNCH": "MOVE_THUNDER_PUNCH", "ANCIENTPOWER": "MOVE_ANCIENT_POWER",
                "EXTREMESPEED": "MOVE_EXTREME_SPEED", "FAINT_ATTACK": "MOVE_FAINT_ATTACK",
                "BEAT_UP": "MOVE_BEAT_UP", "DRAGONBREATH": "MOVE_DRAGON_BREATH", "POISON_GAS": "MOVE_POISON_GAS",
                "SWEET_SCENT": "MOVE_SWEET_SCENT", "SUBMISSION": "MOVE_SUBMISSION"}
ITEM_ALIASES = {"BLACKGLASSES": "ITEM_BLACK_GLASSES", "BLACKBELT_I": "ITEM_BLACK_BELT", "TWISTEDSPOON": "ITEM_TWISTED_SPOON",
                "SILVERPOWDER": "ITEM_SILVER_POWDER", "NEVERMELTICE": "ITEM_NEVER_MELT_ICE", "KINGS_ROCK": "ITEM_KINGS_ROCK",
                "PINK_BOW": "ITEM_PINK_BOW", "POLKADOT_BOW": "ITEM_POLKADOT_BOW", "DEEPSEATOOTH": "ITEM_DEEP_SEA_TOOTH",
                "DEEPSEASCALE": "ITEM_DEEP_SEA_SCALE", "METAL_POWDER": "ITEM_METAL_POWDER", "TINYMUSHROOM": "ITEM_TINY_MUSHROOM",
                "PARLYZ_HEAL": "ITEM_PARALYZE_HEAL", "ELIXER": "ITEM_ELIXIR", "MAX_ELIXER": "ITEM_MAX_ELIXIR"}


# ------------------------------------------------------------------ helpers

def die(msg):
    sys.exit("import_crystal_trainers: " + msg)


def norm(name):
    return re.sub(r"[^A-Z0-9]", "", name.upper())


def camel(const):
    return "".join(w.capitalize() for w in const.lower().split("_"))


def block_text(tag, body, indent=""):
    return (f"{indent}// BEGIN {TAG}:{tag} (generated, do not edit by hand)\n"
            f"{body.rstrip()}\n{indent}// END {TAG}:{tag}\n")


def put_block(path, tag, body, anchor, indent=""):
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
    kt.write_if_changed(path, text)


def strip_comment(line):
    q = False
    for i, ch in enumerate(line):
        if ch == '"':
            q = not q
        elif ch == ";" and not q:
            return line[:i]
    return line


# ------------------------------------------------------------------ Crystal data

class Crystal:
    """Crystal's trainer classes, trainers (by class and constant) and the maps that use them."""

    def __init__(self, root):
        self.root = Path(root)
        r = self.root
        # classes and trainer constants
        self.classes, self.consts = [], {}
        cur = None
        for line in (r / "constants/trainer_constants.asm").read_text().splitlines():
            line = strip_comment(line)
            m = re.match(r"^\s+trainerclass (\w+)", line)
            if m:
                cur = m.group(1)
                if cur != "TRAINER_NONE":
                    self.classes.append(cur)
                    self.consts[cur] = []
                else:
                    cur = None
                continue
            m = re.match(r"^\s+const (\w+)", line)
            if m and cur:
                self.consts[cur].append(m.group(1))
        # class tables
        names = re.findall(r'^\s+li "(.*?)"', (r / "data/trainers/class_names.asm").read_text(), re.M)
        self.class_name = dict(zip(self.classes, names))
        groups = re.findall(r"^\s+dw (\w+Group)\s*$", (r / "data/trainers/party_pointers.asm").read_text(), re.M)
        if len(groups) != len(self.classes):
            die(f"{len(groups)} party groups for {len(self.classes)} trainer classes")
        self.group_of = dict(zip(self.classes, groups))
        attrs = re.findall(r"^\tdb (.*?) ; items\n\tdb (\d+) ; base reward\n\tdw (.*?)\n",
                           (r / "data/trainers/attributes.asm").read_text(), re.M)
        self.attrs = {c: dict(items=[i.strip() for i in a[0].split(",") if i.strip() != "NO_ITEM"], reward=int(a[1]),
                              ai=a[2]) for c, a in zip(self.classes, attrs)}
        dvs = re.findall(r"^\tdn\s+(\d+),\s*(\d+),\s*(\d+),\s*(\d+)", (r / "data/trainers/dvs.asm").read_text(), re.M)
        self.dvs = {c: [int(x) for x in d] for c, d in zip(self.classes, dvs)}
        music = re.findall(r"^\tdb (MUSIC_\w+)", (r / "data/trainers/encounter_music.asm").read_text(), re.M)
        self.music = dict(zip(["TRAINER_NONE"] + self.classes, music))
        text = (r / "data/trainers/genders.asm").read_text()
        genders = re.findall(r"^\tdb (MALE|FEMALE)\s*;\s*(\w+)", text, re.M)
        self.female = {c: g == "FEMALE" for g, c in genders}
        # parties
        self.trainers = OrderedDict()      # (class, const) -> dict(name, kind, mons)
        ptext = (r / "data/trainers/parties.asm").read_text()
        parts = re.split(r"^(\w+Group):\n", ptext, flags=re.M)
        groups_text = dict(zip(parts[1::2], parts[2::2]))
        for cls in self.classes:
            entries = self.parse_group(groups_text.get(self.group_of[cls], ""))
            consts = self.consts[cls]
            if len(entries) != len(consts):
                die(f"{cls}: {len(consts)} constants but {len(entries)} parties in {self.group_of[cls]}")
            for const, e in zip(consts, entries):
                self.trainers[(cls, const)] = e

    @staticmethod
    def parse_group(text):
        out, cur = [], None
        for raw in text.splitlines():
            line = strip_comment(raw).strip()
            if not line.startswith("db "):
                continue
            args = [a.strip() for a in line[3:].split(",")]
            if args[0].startswith('"'):
                cur = dict(name=args[0].strip('"').rstrip("@"), kind=args[1], mons=[])
                out.append(cur)
            elif args[0] == "-1":
                cur = None
            elif cur is not None:
                lvl, sp = int(args[0]), args[1]
                rest = args[2:]
                item, moves = None, None
                if cur["kind"] in ("TRAINERTYPE_ITEM", "TRAINERTYPE_ITEM_MOVES"):
                    item, rest = rest[0], rest[1:]
                if cur["kind"] in ("TRAINERTYPE_MOVES", "TRAINERTYPE_ITEM_MOVES"):
                    moves = [m for m in rest[:4]]
                cur["mons"].append(dict(lvl=lvl, species=sp, item=None if item in (None, "NO_ITEM") else item, moves=moves))
        return out

    def uses(self, map_names):
        """(class, const) -> [(map, how)] over the maps, how being "trainer" or "loadtrainer"."""
        found = defaultdict(list)
        for name in map_names:
            p = self.root / "maps" / f"{name}.asm"
            if not p.exists():
                p = self.root / "maps" / f"{name.split('_', 1)[-1]}.asm"
            if not p.exists():
                continue
            text = p.read_text()
            for how, g, i in re.findall(r"^\s*(trainer|loadtrainer) (\w+), (\w+)", text, re.M):
                found[(g, i)].append((name, how))
        return found


def our_const(cls, const):
    base = const if const.startswith(cls) or const.startswith("RIVAL1_") else f"{cls}_{const}"
    return "TRAINER_JOHTO_" + base


# ------------------------------------------------------------------ building

class Dex2(kt.Dex):
    pass


def resolve_move(dex, name):
    if name == "NO_MOVE":
        return "MOVE_NONE"
    if name in MOVE_ALIASES:
        return MOVE_ALIASES[name]
    hits = [m for m in dex.moves if norm(m[5:]) == norm(name)]
    return hits[0] if hits else None


def resolve_item(dex, name):
    if name is None:
        return None
    if name in ITEM_ALIASES:
        return ITEM_ALIASES[name] if ITEM_ALIASES[name] in dex.items else None
    hits = [i for i in dex.items if norm(i[5:]) == norm(name)]
    return hits[0] if hits else None


def default_moves(dex, species, level):
    """What the engine gives a Pokemon with no custom moves: the last four distinct moves learned."""
    known = []
    for lv, mv in dex.levelup.get(species, []):
        if lv > level or mv in known:
            continue
        known.append(mv)
        if len(known) > 4:
            known.pop(0)
    return known


def build(crystal_root):
    cr = Crystal(crystal_root)
    dex = Dex2()
    kt.BRANCH_CHOICE.update(JOHTO_BRANCH_CHOICE)
    maps = json.loads(MANIFEST.read_text())["maps"]
    uses = cr.uses(maps)
    species_by = {norm(s[8:]): s for s in dex.species}

    # ---- which trainers
    macro = {k for k, v in uses.items() if any(h == "trainer" for _, h in v)}
    scripted = {k for k, v in uses.items() if all(h == "loadtrainer" for _, h in v)}
    skipped = []
    keep = set(macro)
    for g, i in scripted:
        m = re.match(r"^([A-Z]+?)(\d+)$", i)
        if m and m.group(2) != "1" and (g, m.group(1) + "1") in macro:
            skipped.append(i)
            continue
        keep.add((g, i))
    order = [k for k in cr.trainers if k in keep]
    missing = keep - set(order)
    if missing:
        die(f"used on maps but not in Crystal's party tables: {sorted(missing)}")
    for b in johto_trainer_teams.BOSSES:
        if not any(c == b for _, c in order):
            die(f"johto_trainer_teams.py: {b} is not a Johto trainer that a map uses")

    info = {}
    for key in order:
        g, c = key
        maps_used = sorted({m for m, _ in uses[key]})
        boss = johto_trainer_teams.BOSSES.get(c)
        stage = (boss or {}).get("stage") or johto_levels.stage_of(maps_used[0])
        info[key] = dict(map=maps_used[0], stage=stage, boss=boss)

    # ---- class and picture checks
    consts_text = (REPO / "include/constants/trainers.h").read_text()
    classes_have = set(re.findall(r"#define (TRAINER_CLASS_\w+)", consts_text))
    pics_have = set(re.findall(r"#define (TRAINER_PIC_\w+)", consts_text))
    used_classes = OrderedDict()
    for g, c in order:
        used_classes.setdefault(g, None)
    for g in used_classes:
        if g not in CLASS_MAP:
            die(f"no CLASS_MAP entry for Crystal class {g}")
        cls, pic = CLASS_MAP[g]
        if not cls.startswith("new:") and cls not in classes_have:
            die(f"{g}: class {cls} does not exist")
        if pic not in pics_have:
            die(f"{g}: picture {pic} does not exist")

    # ---- level scaling for ordinary trainers
    def top(key):
        return max(m["lvl"] for m in cr.trainers[key]["mons"])

    ordinary = [k for k in order if not info[k]["boss"]]
    span = defaultdict(list)
    for k in ordinary:
        span[info[k]["stage"]].append(top(k))

    takeover = johto_levels.TAKEOVER_GRUNTS
    takeover_tops = [top(k) for k in ordinary if k[1] in takeover]

    def new_top(key):
        if key[1] in takeover:
            lo, hi = johto_levels.TAKEOVER_GRUNT_RANGE
            return johto_levels.scale_range(top(key), top(key), min(takeover_tops), max(takeover_tops), lo, hi)[0]
        st = info[key]["stage"]
        lo, hi = johto_levels.trainer_range(st)
        a, _ = johto_levels.scale_range(top(key), top(key), min(span[st]), max(span[st]), lo, hi)
        return a

    stats = Counter()
    swaps = Swaps(dex)
    problems = []
    parties = OrderedDict()
    for key in order:
        g, c = key
        tr = cr.trainers[key]
        st = info[key]["stage"]
        boss = info[key]["boss"]
        lo, hi = johto_levels.trainer_range(st)
        if boss:
            base = boss["base"]
            if isinstance(base, tuple):
                ref = base[1]
            else:
                ace = johto_levels.gym_ace(st)
                ref = ace if (base == "ace" and ace is not None) else hi
            target = ref + boss.get("shift", 0)
            floor_lo = target
        else:
            target = new_top(key)
            floor_lo = lo
        least = 1
        if c in takeover:
            floor_lo = least = johto_levels.TAKEOVER_GRUNT_RANGE[0]
        fr_top = top(key)
        authored = boss and "party" in boss
        mons = authored_party(dex, species_by, c, boss["party"], target) if authored else []
        for m in ([] if authored else tr["mons"]):
            lvl = target - (fr_top - m["lvl"]) if boss else max(min(floor_lo, target) - MAX_SPREAD,
                                                              target - min(MAX_SPREAD, fr_top - m["lvl"]))
            lvl = max(least, min(100, lvl))
            sp0 = species_by.get(norm(m["species"]))
            if sp0 is None:
                die(f"{c}: species {m['species']} is not a Gen 1-3 species here")
            verbatim = bool(boss and boss.get("verbatim"))  # Crystal's species and moves as they are
            sp = sp0 if verbatim else kt.evolve(dex, sp0, lvl, False, info[key]["map"])
            if lvl < dex.min_level(sp):
                problems.append(f"{c}: {sp} cannot be level {lvl}")
            item = resolve_item(dex, m["item"])
            if m["item"] and item is None:
                stats["held items dropped (not in this game)"] += 1
            mon = dict(lvl=lvl, species=sp, item=item, moves=None, src=sp0, src_lvl=m["lvl"])
            if m["moves"] is not None:
                want = [resolve_move(dex, mv) for mv in m["moves"]]
                legal = dex.legal_moves(sp, lvl)
                real = [w for w in want if w and w != "MOVE_NONE"]
                if None in want or not real or any(w not in legal or w in kt.DISALLOWED_MOVES for w in real):
                    stats["Pokemon on default moves (a Crystal move is not legal in Gen 3)"] += 1
                else:
                    mv = [w for w in want] if verbatim else kt.update_moves(dex, sp0, m["lvl"], sp, lvl, [w for w in want])
                    # fill empty slots with the default level-up moves not already known
                    fill = [x for x in reversed(default_moves(dex, sp, lvl)) if x not in mv]
                    mv = [x if x != "MOVE_NONE" else (fill.pop(0) if fill else "MOVE_NONE") for x in mv]
                    mon["moves"] = mv + ["MOVE_NONE"] * (4 - len(mv))
                    stats["Pokemon keeping Crystal's custom moves"] += 1
            else:
                stats["Pokemon on default moves (Crystal had none)"] += 1
            if boss and boss.get("all_level"):
                mon["lvl"] = lvl = target
            if boss and sp in boss.get("swap", {}) and mon["moves"]:
                for old, new in boss["swap"][sp].items():
                    old, new = "MOVE_" + old, "MOVE_" + new
                    if old not in mon["moves"]:
                        continue
                    if new not in dex.legal_moves(sp, lvl) or new in mon["moves"]:
                        die(f"{c}: {sp} cannot swap {old} for {new}")
                    mon["moves"] = [new if mv == old else mv for mv in mon["moves"]]
            if boss and "sets" in boss:
                item, moves = boss["sets"][sp]
                moves = ["MOVE_" + mv for mv in moves]
                # VOLT TACKLE comes from breeding with a LIGHT BALL (src/daycare.c), not from a learnset.
                bad = [mv for mv in moves if mv not in dex.legal_moves(sp, lvl)
                       and (sp, mv) != ("SPECIES_PIKACHU", "MOVE_VOLT_TACKLE")]
                if bad or item not in dex.items:
                    die(f"{c}: {sp} cannot have {bad or item} in Gen 3")
                mon["item"], mon["moves"] = item, moves
            mons.append(mon)
        if not boss:
            stats["Pokemon swapped out of single-species teams"] += swaps.swap(key, info[key]["map"], mons)
        custom = any(m["moves"] for m in mons)
        has_item = any(m["item"] for m in mons)
        if custom:
            for m in mons:
                if m["moves"] is None:
                    d = default_moves(dex, m["species"], m["lvl"])
                    m["moves"] = (d + ["MOVE_NONE"] * 4)[:4]
        kind = ("ITEM_" if has_item else "NO_ITEM_") + ("CUSTOM_MOVES" if custom else "DEFAULT_MOVES")
        attrs = cr.attrs[g]
        ai = [e for pats, e in AI_MAP if any(p in attrs["ai"] for p in pats.split("|"))]
        dv = cr.dvs[g]
        iv = round(sum(dv) / 4 / 15 * 255)
        bag = [ITEM_MAP[i] for i in attrs["items"] if i in ITEM_MAP]
        if boss:
            ai = [boss["ai"]]
            bag = ["ITEM_" + i for i in boss["bag"]]
            iv = boss.get("iv", max(iv, 200))
        parties[key] = dict(mons=mons, kind=kind, ai=" | ".join(ai) if ai else "0", items=bag, iv=iv,
                            draft=bool(boss))
        stats["trainers"] += 1
    if problems:
        die("\n  ".join(sorted(set(problems))))
    return cr, dex, order, info, parties, used_classes, skipped, stats


def authored_party(dex, species_by, c, party, target):
    """A boss's hand-made team (the `party` entries of johto_trainer_teams.py), checked."""
    mons = []
    for name, off, item, moves in party:
        sp, lvl = species_by.get(norm(name)), target + off
        if sp is None:
            die(f"{c}: {name} is not a Gen 1-3 species here")
        if not 1 <= lvl <= 100 or lvl < dex.min_level(sp):
            die(f"{c}: {sp} cannot be level {lvl}")
        mv = ["MOVE_" + m for m in moves]
        legal = dex.legal_moves(sp, lvl)
        bad = [m for m in mv if m not in legal or m in kt.DISALLOWED_MOVES or m in OHKO_MOVES]
        if bad or len(mv) != 4 or len(set(mv)) != 4:
            die(f"{c}: {sp} level {lvl} cannot have {bad or mv}")
        it = "ITEM_" + item if item else None
        if it and it not in dex.items:
            die(f"{c}: no item {it}")
        mons.append(dict(lvl=lvl, species=sp, item=it, moves=mv, src=sp, src_lvl=lvl))
    if party[-1][1] != 0 or max(p[1] for p in party) != 0:
        die(f"{c}: the ace comes last, at offset 0")
    return mons


class Swaps:
    """The single-species rule (see the docstring)."""

    def __init__(self, dex):
        self.dex = dex
        self.ids, self.links = {}, defaultdict(set)
        for p in sorted((REPO / "data/maps").glob("*/map.json")):
            j = json.loads(p.read_text())
            name = p.parent.name
            self.ids[name] = j["id"]
            for c in (j.get("connections") or []):
                self.links[j["id"]].add(c["map"])
                self.links[c["map"]].add(j["id"])
            for w in j.get("warp_events") or []:
                self.links[j["id"]].add(w["dest_map"])
                self.links[w["dest_map"]].add(j["id"])
        self.wild = defaultdict(set)
        data = json.loads((REPO / "src/data/wild_encounters.json").read_text())
        for enc in data["wild_encounter_groups"][0]["encounters"]:
            if enc["base_label"].startswith("gJohto_"):
                for k, v in enc.items():
                    if isinstance(v, dict) and "mons" in v and not k.startswith("rock_smash"):
                        self.wild[enc["map"]].update(m["species"] for m in v["mons"])
        info = (REPO / "src/data/pokemon/species_info.h").read_text()
        self.types, self.bst = {}, {}
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\n    \}", info, re.S):
            self.types[m.group(1)] = set(re.findall(r"TYPE_\w+", (re.search(r"\.types\s*=\s*\{(.*?)\}", m.group(2))
                                                              or re.match("()", "")).group(1)))
            self.bst[m.group(1)] = sum(int(x) for x in re.findall(r"\.base(?!FriendShip)(?:HP|Attack|Defense|Speed|SpAttack|SpDefense)\s*=\s*(\d+)", m.group(2)))

    def fits(self, cls, species):
        if cls == "BIRD_KEEPER":
            return species[8:] in BIRDS
        want = CLASS_THEMES.get(cls)
        return want is None or bool(self.types.get(species, set()) & {"TYPE_" + t for t in want})

    def rings(self, map_id):
        """The maps at distance 0-1, then 2, 3... from map_id."""
        seen, ring = {map_id}, {map_id}
        ring |= self.links[map_id]
        while ring:
            seen |= ring
            yield sorted(ring)
            ring = {n for m in ring for n in self.links[m]} - seen

    def swap(self, key, map_name, mons):
        cls, const = key
        if const in LEGACY_TEAMS:
            top, low = max(m["lvl"] for m in mons), min(m["lvl"] for m in mons)
            names = LEGACY_TEAMS[const].split()
            ace = max(mons, key=lambda m: m["lvl"])
            old = {m["species"] for m in mons}
            mons[:] = [dict(ace, species="SPECIES_" + n, lvl=top if i == len(names) - 1 else max(low, top - 1) if len(names) <= len(mons) else top - 1,
                            moves=None, item=ace["item"] if i == len(names) - 1 else None) for i, n in enumerate(names)]
            for m in mons:
                if m["lvl"] < self.dex.min_level(m["species"]):
                    die(f"{const}: {m['species']} cannot be level {m['lvl']}")
            return sum(m["species"] not in old for m in mons)
        if (len(mons) < 2 or len({m["species"] for m in mons}) != 1 or "Gym" in map_name
                or cls == "TWINS" or mons[0]["species"] == "SPECIES_MAGIKARP"):
            return 0
        slots = range(1, len(mons) - 1) if len(mons) > 2 else [0]
        used = {mons[0]["species"]}
        for i in slots:
            lvl = mons[i]["lvl"]
            for ring in self.rings(self.ids[map_name]):
                found = set()
                for sp in sorted(set().union(*(self.wild.get(m, set()) for m in ring))):
                    if sp[8:] in NEVER_SWAP_IN:
                        continue
                    new = kt.evolve(self.dex, sp, lvl, False, map_name)
                    if (new not in used and lvl >= self.dex.min_level(new) and self.bst.get(new, 0) >= MIN_SWAP_BST
                            and self.fits(cls, new)):
                        found.add(new)
                if found:
                    break
            else:
                die(f"{const}: nothing near {map_name} fits {cls}; widen CLASS_THEMES")
            found = sorted(found)
            seed = int(hashlib.sha256(f"{const}:{i}".encode()).hexdigest(), 16)
            new = FIXED_SWAPS.get((const, i)) or found[seed % len(found)]
            used.add(new)
            mons[i].update(species=new, moves=None)
        return len(slots)


# ------------------------------------------------------------------ writing

STRUCT = kt.STRUCT
HEADER = ("// Generated by tools/ditto/import_crystal_trainers.py from pret/pokecrystal. Do not edit by hand;\n"
          "// change the importer, tools/ditto/johto_trainer_teams.py or tools/ditto/johto_levels.py and re-run.\n")


def class_info(cr, g):
    cls, pic = CLASS_MAP[g]
    if cls.startswith("new:"):
        _, name, money = cls.split(":")
        sym = "TRAINER_CLASS_JOHTO_" + (g if g not in ("EXECUTIVEM", "EXECUTIVEF") else "EXECUTIVE")
        return sym, pic, name, int(money)
    return cls, pic, None, None


def write_all(cr, dex, order, info, parties, used_classes):
    kanto = (REPO / "include/constants/opponents_kanto.h").read_text()
    first = int(re.search(r"#define TRAINERS_SEVII_END (\d+)", kanto).group(1))

    # classes (new ones only)
    consts_text = (REPO / "include/constants/trainers.h").read_text()
    outside = re.sub(r"// BEGIN " + re.escape(TAG) + r".*?// END " + re.escape(TAG) + r":\w+\n", "", consts_text, flags=re.S)
    class_base = max(int(v, 0) for v in re.findall(r"#define TRAINER_CLASS_\w+\s+(0x[0-9a-fA-F]+|\d+)", outside)) + 1
    new_classes = OrderedDict()
    for g in used_classes:
        sym, pic, name, money = class_info(cr, g)
        if name and sym not in new_classes:
            new_classes[sym] = (name, money)
    if class_base + len(new_classes) > 255:
        die("trainerClass is u8: too many classes")
    body = "// Johto trainer classes with no Emerald or Kanto equivalent (names and prize money only; the\n"
    body += "// pictures: see tools/ditto/import_crystal_trainers.py).\n"
    for i, sym in enumerate(new_classes):
        body += f"#define {sym:<40} 0x{class_base + i:x}\n"
    put_block(REPO / "include/constants/trainers.h", "constants", body, kt.before_regex(r"^#endif\s*//\s*GUARD_TRAINERS_H"))
    names = [f'    [{sym}] = _("{n}"),' for sym, (n, _) in new_classes.items()]
    put_block(REPO / "src/data/text/trainer_class_names.h", "names", "\n".join(names), kt.before_array_end("gTrainerClassNames"), "    ")
    money = [f"    {{{sym}, {m}}}," for sym, (_, m) in new_classes.items()]
    put_block(REPO / "src/battle_main.c", "money", "\n".join(money), kt.before_regex(r"^\s*\{0xFF, 5\}"), "    ")

    # ids
    lines = [HEADER, "#ifndef GUARD_CONSTANTS_OPPONENTS_JOHTO_H", "#define GUARD_CONSTANTS_OPPONENTS_JOHTO_H", "",
             "// Crystal's trainers that Johto's maps use. TRAINER_JOHTO_<Crystal constant>;",
             "// tools/ditto/crystal_trainer_map.py maps Crystal's (class, constant) to these.", "",
             f"#define TRAINERS_JOHTO_START {first}"]
    ids, n = OrderedDict(), first
    for key in order:
        while n in SKIP_IDS:
            lines.append(f"// {n} is skipped: it is {SKIP_IDS[n]}")
            n += 1
        ids[key] = n
        lines.append(f"#define {our_const(*key):<56} {n}")
        n += 1
    lines += [f"#define TRAINERS_JOHTO_END {n}", "", "#endif // GUARD_CONSTANTS_OPPONENTS_JOHTO_H", ""]
    kt.write_if_changed(REPO / "include/constants/opponents_johto.h", "\n".join(lines))
    last = n
    if last > MAX_ID:
        die(f"{last} passes MAX_TRAINERS_COUNT {MAX_ID}")

    # parties
    out = [HEADER, "// Crystal's trainer parties, re-levelled for Project Ditto. Boss teams come from",
           "// tools/ditto/johto_trainer_teams.py (FIRST DRAFTS); the rules for the others are in the importer.", ""]
    for key in order:
        p = parties[key]
        if p["draft"]:
            out.append("// First draft: a boss team (tools/ditto/johto_trainer_teams.py), for Sasha to tune.")
        out.append(f"static const struct {STRUCT[p['kind']]} {party_symbol(key)}[] = {{")
        for m in p["mons"]:
            out.append("    {")
            out.append(f"    .iv = {p['iv']},")
            out.append(f"    .lvl = {m['lvl']},")
            out.append(f"    .species = {m['species']},")
            if "ITEM" in p["kind"] and not p["kind"].startswith("NO_ITEM"):
                out.append(f"    .heldItem = {m['item'] or 'ITEM_NONE'},")
            if "CUSTOM" in p["kind"]:
                out.append(f"    .moves = {{{', '.join(m['moves'])}}},")
            out.append("    },")
        out.append("};\n")
    kt.write_if_changed(REPO / "src/data/trainer_parties_johto.h", "\n".join(out))

    # trainers
    out = [HEADER, "// Included inside gTrainers[] in src/data/trainers.h.", ""]
    for key in order:
        g, c = key
        tr, p = cr.trainers[key], parties[key]
        cls, pic, _, _ = class_info(cr, g)
        music = ENCOUNTER_IDS[cr.music[g]][0]
        female = FEMALE_FIX.get(g, cr.female.get(g, False))
        if female:
            music += " | F_TRAINER_FEMALE"
        # SILVER gives his name after the first battle (Cherrygrove), so only that one shows "???"
        name = tr["name"] if g != "RIVAL1" else "???" if "RIVAL1_1_" in our_const(*key) else "SILVER"
        out += [f"    [{our_const(*key)}] =", "    {",
                f"        .trainerClass = {cls},",
                f"        .encounterMusic_gender = {music},",
                f"        .trainerPic = {pic},",
                f'        .trainerName = _("{name}"),',
                f"        .items = {{{', '.join(p['items'])}}},",
                "        .doubleBattle = FALSE,",
                f"        .aiFlags = {p['ai']},",
                f"        .party = {p['kind']}({party_symbol(key)}),",
                "    },", ""]
    kt.write_if_changed(REPO / "src/data/trainers_johto.h", "\n".join(out))

    # map for the events tool
    out = ['"""Crystal trainer (class, constant) -> Project Ditto trainer constant. Generated by',
           'tools/ditto/import_crystal_trainers.py; do not edit by hand."""', "", "CRYSTAL_TRAINERS = {"]
    for key in order:
        out.append(f'    ("{key[0]}", "{key[1]}"): "{our_const(*key)}",')
    out += ["}", ""]
    kt.write_if_changed(REPO / "tools/ditto/crystal_trainer_map.py", "\n".join(out))
    return ids, last, new_classes


def party_symbol(key):
    return "sParty_Johto" + camel(key[1])


def ensure_hooks():
    """One-time wiring in hand-maintained files (idempotent)."""
    opp = REPO / "include/constants/opponents.h"
    put_block(opp, "include", '#include "constants/opponents_johto.h"\n'
              "#if TRAINERS_JOHTO_END > MAX_TRAINERS_COUNT\n#error \"Johto trainer ids pass MAX_TRAINERS_COUNT\"\n#endif",
              kt.before_regex(r"^#endif\s*//\s*GUARD_CONSTANTS_OPPONENTS_H"))
    text = opp.read_text()
    if "#define TRAINERS_COUNT                      TRAINERS_SEVII_END" in text:
        opp.write_text(text.replace("#define TRAINERS_COUNT                      TRAINERS_SEVII_END",
                                    "#define TRAINERS_COUNT                      TRAINERS_JOHTO_END"))
    put_block(REPO / "src/data.c", "parties", '#include "data/trainer_parties_johto.h"', kt.before_regex(r'^#include "data/trainers.h"'))
    put_block(REPO / "src/data/trainers.h", "trainers", '#include "trainers_johto.h"', lambda text: text.rstrip().rfind("};"))


def main():
    args = sys.argv[1:]
    if not args:
        sys.exit(__doc__)
    cr, dex, order, info, parties, used_classes, skipped, stats = build(args[0])
    ids, last, new_classes = write_all(cr, dex, order, info, parties, used_classes)
    ensure_hooks()
    editor_overrides.apply_trainers("johto")
    first = next(iter(ids.values()))
    print(f"trainers: {len(order)} Johto ({first}-{last - 1}); {MAX_ID - last} ids left")
    mapped = {class_info(cr, g)[0] for g in used_classes}
    print(f"classes: {len(used_classes)} Crystal classes -> {len(mapped)} of ours ({len(new_classes)} new: "
          f"{', '.join(new_classes)})")
    pics = sorted({CLASS_MAP[g][1] for g in used_classes})
    print(f"pictures: {len(pics)} distinct")
    for k, v in sorted(stats.items()):
        print(f"  {k}: {v}")
    print(f"rematch variants skipped ({len(skipped)}): {', '.join(sorted(skipped))}")
    bosses = [k for k in order if info[k]["boss"]]
    print(f"boss drafts ({len(bosses)}): {', '.join(k[1] for k in bosses)}")
    if "--summary" in args:
        for key in order:
            p = parties[key]
            mons = ", ".join(f"{m['species'][8:].title()} {m['lvl']}" for m in p["mons"])
            print(f"  {our_const(*key):<52} {info[key]['stage']:<10} {mons}")


if __name__ == "__main__":
    main()
