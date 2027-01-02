#!/usr/bin/env python3
"""Put Crystal's people, signs and items onto the Johto maps.

Usage:
    python3 tools/ditto/import_crystal_events.py <pokecrystal checkout>           # import
    python3 tools/ditto/import_crystal_events.py <pokecrystal checkout> --check   # import, then check
    python3 tools/ditto/import_crystal_events.py <pokecrystal checkout> --stats   # import, list every stub

import_crystal.py brought Johto's layouts, warps and connections. This brings, for each of
its 230 maps, Crystal's object events (people, item balls, rocks, boulders, trainers) and bg
events (signs, hidden items), and translates Crystal's scripts by pattern:

  item balls          finditem, with a saved flag (FLAG_JOHTO_ITEM_*)
  hidden items        bg hidden items, with a saved flag (FLAG_JOHTO_HIDDEN_ITEM_*)
  signs and talkers   jumptext, jumptextfaceplayer, opentext/writetext/waitbutton/closetext,
                      cries, and Crystal's standard scripts that only show text (bookshelves,
                      Pokemon Center and Mart signs, windows, trash cans...)
  nurses, marts       this engine's nurse script and pokemart with Crystal's stock
  rocks, boulders     this engine's Rock Smash and Strength scripts (cut trees are tiles,
                      made by import_crystal.py)
  fruit trees         `fruittree` objects: the tree's item (Crystal's data/items/fruit_trees.asm,
                      Gen 2 berries mapped to Gen 3 by effect, see FRUIT_ITEMS) and a daily flag
                      (FLAG_DAILY_JOHTO_FRUIT_*, include/constants/ditto_johto_fruit_trees.h,
                      generated); the shared script is data/scripts/ditto_johto_fruit_trees.inc.
                      The flags are Emerald daily flags, which the clock clears at midnight, so the
                      trees bear again every day and cost no save space.
  trainers            `trainer` objects become real trainers (PHASE 2): trainerbattle_single with
                      the TRAINER_JOHTO_* that import_crystal_trainers.py generated (looked up in
                      tools/ditto/crystal_trainer_map.py, so run that tool first), Crystal's
                      "seen" text before the fight, its "beaten" text after, then the first text
                      Crystal's after-battle script writes. The object keeps Crystal's sight range.
                      Time-of-day limits are ignored (a night trainer stands there all day).

Every other script (cutscenes, story-state talkers, gifts, trades, tutors, phone calls, time
or day-of-week events, Kurt, the Radio Tower...) becomes a stub that says the
first paragraph of its Crystal text, marked
"@ Project Ditto placeholder: needs hand script (<reason>; Crystal <label>)". grep for that
marker to find what still needs hand scripting. A trainer whose script is not the plain `trainer`
macro (a scripted fight, a rival, an executive) is a stub too and loses its trainer type, so it
never spots the player. Crystal's coord events,
scene scripts and map callbacks all depend on story state this game lacks; they are not
placed, but each map's block lists them as comments for whoever scripts that map.

Text: Crystal's text macros become Emerald strings, re-flowed to the field message box
(TEXT_WIDTH pixels, the same check the Kanto importer uses). "#" is "POKe", <PLAYER> and
<PLAY_G> are {PLAYER}. <RIVAL> is written as "SILVER" (the Johto rival's name is fixed; there is no
naming screen and no saved name). Text with Crystal's buffered strings is only shown by stubs.

Generated and hand-made content (same rules as the Kanto importer)
-------------------------------------------------------------------
Each map's scripts.inc gets one generated block between "@ BEGIN ditto:import_crystal_events"
and "@ END ditto:import_crystal_events". Re-running replaces the block and the generated
events in map.json, and keeps everything else:

  * One rule hand-scripts an object or sign: define its script label in the map's scripts.inc
    OUTSIDE the block. The label is Crystal's own, with the map's name in front replaced by
    "<Map>_" (Crystal's NewBarkTownRivalScript is NewBarkTown_RivalScript; a label that does
    not start with the map's name gets "<Map>_" in front). The object or sign then keeps
    Crystal's place, sprite, movement and hide flag and runs your script; the importer no
    longer generates it. An object or sign that Crystal has no counterpart for is hand-made:
    its label is defined outside the block and it is kept as it is.
  * HAND_OVERRIDES lists exceptions, by Crystal's script label: "label" is the hand script's
    name when it differs, and "keep" means Crystal's object is not placed at all: the
    hand-made one stays exactly as it is (the skeleton's gym leaders, some of whom stand
    where Crystal's would be unreachable).
  * DROP_OBJECTS lists Crystal objects not placed because the hand-made design replaces them
    (the League gate's officer and black belts).
  * Generated objects come first, in Crystal's order; hand-made ones follow, then the cut
    trees import_crystal.py made. Rocks and boulders take the temporary flags after the trees.

Other generated files:
  include/constants/ditto_johto_flags.h        FLAG_JOHTO_* names (included from flags.h)
  tools/ditto/import_crystal_events.flags.json the flag allocation; only ever appended to
  data/scripts/ditto_johto_events.inc          EventScript_DittoJohtoResetMapFlags (called at
                                               new game: Crystal's initially hidden objects)
                                               and the text-only standard scripts

Johto owns the 1024 flags of the DITTO_FLAGS_START block that follow Kanto's 1024.
"""
import argparse
import json
import re
import struct
import sys
from collections import Counter, OrderedDict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import crystal_gfx_map as cgm  # noqa: E402
import editor_overrides  # noqa: E402
import johto_items  # noqa: E402
try:
    from crystal_trainer_map import CRYSTAL_TRAINERS  # noqa: E402  (generated by import_crystal_trainers.py)
except ImportError:
    sys.exit("import_crystal_events: tools/ditto/crystal_trainer_map.py is missing; run "
             "import_crystal_trainers.py first")

REPO = Path(__file__).resolve().parents[2]
# Scripts defined once for many maps (data/scripts/): objects that run them are hand-made and kept.
SHARED_HAND_LABELS = {"DittoLink_EventScript_JohtoCounter", "DittoIncubator_EventScript"}

BEGIN = "@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)"
END = "@ END ditto:import_crystal_events"
PLACEHOLDER = "@ Project Ditto placeholder:"
FLAG_MANIFEST = REPO / "tools/ditto/import_crystal_events.flags.json"
FLAG_HEADER = REPO / "include/constants/ditto_johto_flags.h"
COMMON_INC = REPO / "data/scripts/ditto_johto_events.inc"
CRYSTAL_MANIFEST = REPO / "tools/ditto/import_crystal.manifest.json"
KANTO_FLAG_BUDGET = 1024
JOHTO_FLAG_BUDGET = 1024
TEXT_WIDTH = 208          # pixels of text on one line of the field message box
RIVAL_NAME = "SILVER"     # Crystal's <RIVAL>: the Johto rival's name is fixed (design.md, 2026-12-20)

# Crystal script label -> {"label": our hand-written label} for hand-made objects that stand in
# for a Crystal one (the object keeps Crystal's place, sprite and movement). Per map.
# Compounds that keep their hyphen when Crystal breaks a line after it (the other line-end hyphens
# are only Crystal's word splitting).
# A page that ends in one of these has not ended its sentence.
ABBREVIATIONS = {"MT.", "PROF.", "DEPT.", "CAPT.", "MR.", "MRS."}

HAND_OVERRIDES = {
    "AzaleaGym": {"AzaleaGymBugsyScript": {"label": "AzaleaGym_EventScript_Bugsy", "keep": True}},
    "VioletGym": {"VioletGymFalknerScript": {"label": "VioletGym_EventScript_Falkner", "keep": True}},
    "GoldenrodGym": {"GoldenrodGymWhitneyScript": {"label": "GoldenrodGym_EventScript_Whitney", "keep": True}},
    "EcruteakGym": {"EcruteakGymMortyScript": {"label": "EcruteakGym_EventScript_Morty", "keep": True}},
    "CianwoodGym": {"CianwoodGymChuckScript": {"label": "CianwoodGym_EventScript_Chuck", "keep": True}},
    "OlivineGym": {"OlivineGymJasmineScript": {"label": "OlivineGym_EventScript_Jasmine", "keep": True}},
    "MahoganyGym": {"MahoganyGymPryceScript": {"label": "MahoganyGym_EventScript_Pryce", "keep": True}},
    "GoldenrodMagnetTrainStation": {"GoldenrodMagnetTrainStationOfficerScript": {
        "label": "DittoRailway_EventScript_GoldenrodAttendant", "keep": True}},
    "DragonShrine": {"DragonShrineElder1Script": {"label": "DragonShrine_EventScript_Elder", "keep": True}},
    "BlackthornGym1F": {"BlackthornGymClairScript": {"label": "BlackthornGym1F_EventScript_Clair", "keep": True}},
    # The first-step fisher stands by Tohjo Falls' west door, where a player from Kanto comes out.
    "Route27": {"Route27FisherScript": {"label": "Route27_FisherScript", "keep": True}},
}

# Crystal script label -> graphics id, per map, where Crystal draws one object with a sprite that
# its script swaps at run time (variablesprite): the object keeps Crystal's place and gets the
# sprite it will show. AzaleaTown's "ObjectEvent" is the rival, drawn as a Rocket until the Well is cleared.
GFX_OVERRIDES = {
    "AzaleaTown": {"ObjectEvent": "OBJ_EVENT_GFX_JOHTO_SILVER"},
    # the rival again: Crystal only makes this sprite a swimmer once he has gone
    "OlivineCity": {"ObjectEvent": "OBJ_EVENT_GFX_JOHTO_SILVER"},
    "Route37": {"TrainerTwinsAnnandanne1": "OBJ_EVENT_GFX_TWIN", "TrainerTwinsAnnandanne2": "OBJ_EVENT_GFX_TWIN"},
    # MILTANK and AMPHY in their own party pictures (tools/ditto/make_johto_pokemon_objects.py)
    "Route39": {"Route39Miltank": "OBJ_EVENT_GFX_JOHTO_MILTANK"},
    "Route39Barn": {"MoomooScript": "OBJ_EVENT_GFX_JOHTO_MILTANK"},
    "OlivineLighthouse6F": {"OlivineLighthouseAmphy": "OBJ_EVENT_GFX_JOHTO_AMPHAROS"},
    "TeamRocketBaseB3F": {"RocketBaseMurkrow": "OBJ_EVENT_GFX_JOHTO_MURKROW"},
    "IlexForest": {"IlexForestFarfetchdScript": "OBJ_EVENT_GFX_JOHTO_FARFETCHD"},
    "CharcoalKiln": {"CharcoalKilnFarfetchd": "OBJ_EVENT_GFX_JOHTO_FARFETCHD"},
    "Route30": {"ObjectEvent": "OBJ_EVENT_GFX_JOHTO_RATTATA"},
    "BlackthornDragonSpeechHouse": {"BlackthornDragonSpeechHouseDratiniScript": "OBJ_EVENT_GFX_JOHTO_DRATINI"},
    "NationalPark": {"NationalParkPersian": "OBJ_EVENT_GFX_JOHTO_PERSIAN"},
    "RadioTower4F": {"RadioTowerMeowth": "OBJ_EVENT_GFX_KANTO_MEOWTH"},
    "Route28SteelWingHouse": {"CelebritysFearow": "OBJ_EVENT_GFX_KANTO_FEAROW"},
    # Crystal's Mom is the player's grandmother here (Sasha, 2026-12-21).
    "PlayersHouse1F": {"MomScript": "OBJ_EVENT_GFX_OLD_WOMAN"},
}

# Crystal objects that are not placed because the hand-made design replaces them (by Crystal
# script label, per map). Crystal's League gate has an officer and two black belts that guard
# the Kanto side; here the gate has our own guards (map_overrides.py), and the black belt at
# (12, 5) would wall off the only way from Route 22's door to the rest of the gate.
DROP_OBJECTS = {
    "VictoryRoadGate": {"VictoryRoadGateOfficerScript", "VictoryRoadGateLeftBlackBeltScript",
                        "VictoryRoadGateRightBlackBeltScript"},
}

# Pokemon Center 1F -> Crystal's spawn point (blackout and "last heal" location) for its town.
PC_SPAWN = {
    "AzaleaPokecenter1F": "AZALEA_TOWN", "BlackthornPokecenter1F": "BLACKTHORN_CITY",
    "CherrygrovePokecenter1F": "CHERRYGROVE_CITY", "CianwoodPokecenter1F": "CIANWOOD_CITY",
    "EcruteakPokecenter1F": "ECRUTEAK_CITY", "GoldenrodPokecenter1F": "GOLDENROD_CITY",
    "MahoganyPokecenter1F": "MAHOGANY_TOWN", "OlivinePokecenter1F": "OLIVINE_CITY",
    "Route32Pokecenter1F": "ROUTE_32", "SilverCavePokecenter1F": "SILVER_CAVE_OUTSIDE",
    "VioletPokecenter1F": "VIOLET_CITY",
}
HEAL_JSON = REPO / "src/data/heal_locations.json"

SIGHTLESS_TYPES = {"OBJECTTYPE_SCRIPT", "OBJECTTYPE_ITEMBALL", "OBJECTTYPE_TRAINER"}
BG_FACING = {"READ": "ANY", "UP": "NORTH", "DOWN": "SOUTH", "LEFT": "WEST", "RIGHT": "EAST",
             "IFSET": "ANY", "IFNOTSET": "ANY"}

# Crystal item names that differ from Emerald's (everything else is ITEM_<same name, no punctuation>).
ITEM_ALIASES = {
    "PARLYZ_HEAL": "ITEM_PARALYZE_HEAL", "ELIXER": "ITEM_ELIXIR", "MAX_ELIXER": "ITEM_MAX_ELIXIR",
    "BRICK_PIECE": "ITEM_NONE", "LEFTOVERS": "ITEM_LEFTOVERS", "TINYMUSHROOM": "ITEM_TINY_MUSHROOM",
    "BIG_MUSHROOM": "ITEM_BIG_MUSHROOM", "SILVERPOWDER": "ITEM_SILVER_POWDER", "MYSTIC_WATER": "ITEM_MYSTIC_WATER",
    "TWISTEDSPOON": "ITEM_TWISTED_SPOON", "NEVERMELTICE": "ITEM_NEVER_MELT_ICE", "SPELL_TAG": "ITEM_SPELL_TAG",
    "BLACKBELT_I": "ITEM_BLACK_BELT", "BLACKGLASSES": "ITEM_BLACK_GLASSES", "POISON_BARB": "ITEM_POISON_BARB",
    "KINGS_ROCK": "ITEM_KINGS_ROCK", "THICK_CLUB": "ITEM_THICK_CLUB", "LUCKY_PUNCH": "ITEM_LUCKY_PUNCH",
    "METAL_POWDER": "ITEM_METAL_POWDER", "DRAGON_SCALE": "ITEM_DRAGON_SCALE", "UP_GRADE": "ITEM_UP_GRADE",
    "DRAGON_FANG": "ITEM_DRAGON_FANG", "SCOPE_LENS": "ITEM_SCOPE_LENS", "DEEPSEATOOTH": "ITEM_DEEP_SEA_TOOTH",
    "DEEPSEASCALE": "ITEM_DEEP_SEA_SCALE", "SOFT_SAND": "ITEM_SOFT_SAND", "SHARP_BEAK": "ITEM_SHARP_BEAK",
    "MIRACLE_SEED": "ITEM_MIRACLE_SEED", "MAGNET": "ITEM_MAGNET", "NUGGET": "ITEM_NUGGET",
    "AMULET_COIN": "ITEM_AMULET_COIN", "HARD_STONE": "ITEM_HARD_STONE", "PINK_BOW": "ITEM_PINK_BOW",
    "POLKADOT_BOW": "ITEM_POLKADOT_BOW", "MYSTERYBERRY": "ITEM_NONE", "BERRY": "ITEM_NONE",
    "PSNCUREBERRY": "ITEM_NONE", "PRZCUREBERRY": "ITEM_NONE", "BURNT_BERRY": "ITEM_NONE",
    "ICE_BERRY": "ITEM_NONE", "BITTER_BERRY": "ITEM_NONE", "MINT_BERRY": "ITEM_NONE",
    "MIRACLEBERRY": "ITEM_NONE", "GOLD_BERRY": "ITEM_NONE",
    "TM_DETECT": "ITEM_TM61",  # Lake of Rage's ball
}
# Crystal move names that differ from Emerald's, for TM and HM items (everything else matches
# once punctuation is dropped).
MOVE_ALIASES = {"DYNAMICPUNCH": "DYNAMIC_PUNCH", "SELFDESTRUCT": "SELF_DESTRUCT", "THUNDERPUNCH": "THUNDER_PUNCH",
                "ICE_BEAM": "ICE_BEAM", "SOLARBEAM": "SOLAR_BEAM", "PSYCH_UP": "PSYCH_UP", "ROLLOUT": "ROLLOUT"}

# Crystal's fruit trees (data/items/fruit_trees.asm) give a Gen 2 berry or an Apricorn. Gen 2 berries
# become the Gen 3 berry with the same effect: BERRY (10 HP) Oran, PSNCUREBERRY (poison) Pecha,
# PRZCUREBERRY (paralysis) Cheri, MINT_BERRY (sleep) Chesto, BURNT_BERRY (freeze) Aspear,
# ICE_BERRY (burn) Rawst, BITTER_BERRY (confusion) Persim, MYSTERYBERRY (5 PP) Leppa,
# MIRACLEBERRY (all status) Lum, GOLD_BERRY (30 HP) Sitrus. Kept apart from ITEM_ALIASES so item
# balls and shops are unchanged.
FRUIT_ITEMS = {
    "BERRY": "ITEM_ORAN_BERRY", "GOLD_BERRY": "ITEM_SITRUS_BERRY", "PSNCUREBERRY": "ITEM_PECHA_BERRY",
    "PRZCUREBERRY": "ITEM_CHERI_BERRY", "MINT_BERRY": "ITEM_CHESTO_BERRY", "BURNT_BERRY": "ITEM_ASPEAR_BERRY",
    "ICE_BERRY": "ITEM_RAWST_BERRY", "BITTER_BERRY": "ITEM_PERSIM_BERRY", "MIRACLEBERRY": "ITEM_LUM_BERRY",
    "MYSTERYBERRY": "ITEM_LEPPA_BERRY",
    "RED_APRICORN": "ITEM_RED_APRICORN", "BLU_APRICORN": "ITEM_BLUE_APRICORN", "YLW_APRICORN": "ITEM_YELLOW_APRICORN",
    "GRN_APRICORN": "ITEM_GREEN_APRICORN", "WHT_APRICORN": "ITEM_WHITE_APRICORN", "BLK_APRICORN": "ITEM_BLACK_APRICORN",
    "PNK_APRICORN": "ITEM_PINK_APRICORN",
}
# Item balls with a berry (the Ruins of Alph item rooms) give the same Gen 3 berry as the trees do, not nothing.
ITEM_ALIASES.update({k: v for k, v in FRUIT_ITEMS.items() if "BERRY" in k})

# Fruit tree flags: the 23 Johto trees (Crystal's FRUITTREE ids 1-23, the rest are Kanto's) take Emerald's
# daily flags DAILY_FLAGS_START + 0x15 ... 0x2B (formerly unused), in Crystal's order. Never move them.
FRUIT_DAILY_FIRST = 0x15
FRUIT_HEADER = REPO / "include/constants/ditto_johto_fruit_trees.h"

# Standard scripts that only show a text (Crystal engine/events/std_scripts.asm).
STD_TEXT_SCRIPTS = {
    "DifficultBookshelfScript": "DifficultBookshelfText", "PictureBookshelfScript": "PictureBookshelfText",
    "MagazineBookshelfScript": "MagazineBookshelfText", "TeamRocketOathScript": "TeamRocketOathText",
    "IncenseBurnerScript": "IncenseBurnerText", "MerchandiseShelfScript": "MerchandiseShelfText",
    "WindowScript": "WindowText", "TVScript": "TVText", "TrashCanScript": "TrashCanText",
    "PokecenterSignScript": "PokecenterSignText", "MartSignScript": "MartSignText",
    "TownMapScript": "LookTownMapText",
}

# Why a script is a stub: the first command found (in this order) names the reason.
STUB_REASONS = [
    ("trade", "in-game trade"),
    ("givepoke|giveegg|givepokemail", "gift Pokemon"),
    ("loadwildmon|startbattle|reloadmapafterbattle", "static encounter"),
    ("loadtrainer|winlosstext", "trainer battle with a scripted outcome"),
    ("pokemart", "shop"), ("special", "Crystal special"),
    ("phonecall|checkphonecall|specialphonecall|addcellnum|checkcellnum|delcellnum", "phone"),
    ("checktime|checkday|readvar", "time, day or game state"),
    ("giveitem|verbosegiveitem|takeitem|checkitem|checkmoney|takemoney|givemoney|givecoins|takecoins|checkcoins|"
     "giveitemmsg", "gives or checks items"),
    ("applymovement|follow|stopfollow|disappear|appear|moveobject|turnobject|warpfacing|warp|warpcheck|"
     "playmusic|playsound|pause|showemote|earthquake|reanchormap|special|opentext_movement", "cutscene"),
    ("setevent|clearevent|setflag|clearflag|setscene|setmapscene|setval|addval|writevar", "sets story state"),
    ("checkevent|checkflag|iftrue|iffalse|ifequal|ifnotequal|ifgreater|ifless", "depends on story state"),
    ("yesorno|loadmenu|verticalmenu|getmonname|getitemname|name", "asks a question"),
    ("random", "random lines"),
]
TERMINATORS = {"end", "sjump", "jump", "jumptext", "jumptextfaceplayer", "jumpstd", "endcallback", "farsjump",
               "endtext", "farjumptext", "endifjustbattled"}


# ----------------------------------------------------------------- helpers

def replace_block(text, body):
    block = f"{BEGIN}\n{body.rstrip()}\n{END}\n"
    if BEGIN in text:
        return re.sub(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n?", lambda _: block, text, flags=re.S)
    return text.rstrip("\n") + "\n\n" + block


def strip_block(text):
    return re.sub(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n?", "", text, flags=re.S)


def defined_labels(text):
    return set(re.findall(r"^([A-Za-z_]\w*)::?", text, re.M))


def c_names(path):
    """Every #define name and enum entry in a header."""
    text = (REPO / path).read_text()
    names = set(re.findall(r"^\s*#define\s+([A-Z_][A-Z0-9_]*)", text, re.M))
    for body in re.findall(r"enum\s*\w*\s*\{(.*?)\}", text, re.S):
        names |= set(re.findall(r"^\s*([A-Z_][A-Z0-9_]*)\s*(?:=[^,]*)?,?", body, re.M))
    return names


def norm(name):
    return re.sub(r"[^A-Z0-9]", "", name.upper())


def split_args(s):
    out, cur, q = [], "", False
    for ch in s:
        if ch == '"':
            q = not q
        if ch == "," and not q:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


# ------------------------------------------------------------- Crystal asm

class Label:
    def __init__(self, name):
        self.name = name
        self.cmds = []      # (cmd, [args])
        self.next = None    # the label that follows (fallthrough)


class CrystalFile:
    """The labels of one Crystal .asm file (scripts and texts) and its map events."""

    TEXT_CMDS = {"text", "line", "cont", "para", "next", "page"}

    def __init__(self, path):
        self.path = path
        self.labels = OrderedDict()
        self.objects, self.bgs, self.coords, self.scenes, self.callbacks = [], [], [], [], []
        self.warps = []
        parent, prev = None, None
        for raw in path.read_text(encoding="utf-8").splitlines():
            line = self.strip_comment(raw)
            if not line.strip():
                continue
            m = re.match(r"^(\.?\w+):{1,2}\s*$|^(\.\w+)\s*$", line)   # a local label may lack its colon
            if m:
                name = m.group(1) or m.group(2)
                if name.startswith("."):
                    name = (parent or "") + name
                else:
                    parent = name
                lab = Label(name)
                self.labels[name] = lab
                if prev is not None:
                    prev.next = name
                prev = lab
                continue
            s = line.strip()
            if prev is None:
                continue
            parts = s.split(None, 1)
            cmd = parts[0]
            rest = parts[1] if len(parts) > 1 else ""
            if cmd in self.TEXT_CMDS:
                prev.cmds.append((cmd, [rest.strip()[1:-1] if rest.strip().startswith('"') else rest.strip()]))
                continue
            args = [(parent + a if a.startswith(".") else a) if a.startswith(".") and parent else a
                    for a in split_args(rest)]
            prev.cmds.append((cmd, args))
            if cmd == "object_event":
                self.objects.append(args)
            elif cmd == "bg_event":
                self.bgs.append(args)
            elif cmd == "coord_event":
                self.coords.append(args)
            elif cmd == "scene_script":
                self.scenes.append(args)
            elif cmd == "callback":
                self.callbacks.append(args)
            elif cmd == "warp_event":
                self.warps.append(args)

    @staticmethod
    def strip_comment(line):
        q = False
        for i, ch in enumerate(line):
            if ch == '"':
                q = not q
            elif ch == ";" and not q:
                return line[:i]
        return line

    def is_text(self, name):
        lab = self.labels.get(name)
        return bool(lab and lab.cmds and lab.cmds[0][0] in ("text", "text_start", "text_ram"))


class Charmap:
    def __init__(self):
        self.chars, self.names = set(), set()
        codes = {}
        for line in (REPO / "charmap.txt").read_text(encoding="utf-8").splitlines():
            line = line.split("@")[0]
            m = re.match(r"\s*'((?:[^'\\]|\\.)+)'\s*=\s*([0-9A-F ]+)", line)
            if m:
                key = m.group(1)
                key = key[1:] if key.startswith("\\") and len(key) == 2 else key
                self.chars.add(key)
                if re.fullmatch(r"[0-9A-F]{2}", m.group(2).strip()):
                    codes.setdefault(key, int(m.group(2).strip(), 16))
                continue
            m = re.match(r"\s*([A-Z_][A-Z0-9_]*)\s*=", line)
            if m:
                self.names.add(m.group(1))
        fonts = (REPO / "src/fonts.c").read_text()
        table = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{(.*?)\}", fonts, re.S).group(1)
        widths = [int(v) for v in re.findall(r"\d+", table)]
        self.widths = {ch: widths[c] for ch, c in codes.items() if c < len(widths)}

    def width(self, line):
        line = line.replace("{PLAYER}", "WWWWWWW")
        line = re.sub(r"\{STR_VAR_\d\}", "WWWWWWWWWW", line)
        line = re.sub(r"\{[^}]*\}", "", line)
        return sum(self.widths.get(ch, 6) for ch in line)


# Crystal breaks a long word over two lines with a hyphen ("be-" "lieve", "#-" "MON", "SLOWPOKE-" "TAIL").
# The two halves are joined without it, except for these words, whose hyphen is part of them.
KEEP_HYPHEN = {
    "grass-type", "fire-type", "ghost-type", "normal-type", "rock-type", "dark-type", "dragon-type", "pitch-black",
    "rainbow-colored", "silver-colored", "serious-looking", "mean-looking", "well-trained", "scary-strong",
    "six-pack", "nine-tier", "straight-arm", "far-off", "post-evolution", "first-rate", "higher-level", "hot-shot",
    "great-great", "DAY-CARE",
}


def join_split(head, tail):
    """The word Crystal split into `head`- and `tail`, or None if the two stay as they are."""
    if head.endswith("POKé"):
        return head + tail
    a = re.search(r"[A-Za-zé]*$", head)[0]
    b = re.match(r"[A-Za-zé]*", tail)[0]
    if (head[-1:].islower() and tail[:1].islower()) or (head[-1:].isupper() and tail[:1].isupper() and len(b) > 1):
        return f"{head}-{tail}" if f"{a}-{b}" in KEEP_HYPHEN else head + tail
    if not tail[:1].islower():
        return f"{head}-{tail}"
    return None


class Text:
    """A Crystal text label converted to paragraphs of plain words."""

    def __init__(self, lab, charmap, problems):
        self.buffered = False
        self.paragraphs = []   # each: list of source lines
        cur = []
        for cmd, args in lab.cmds:
            if cmd in ("text", "line", "cont", "next", "page"):
                if re.search(r"\{[a-z]:", args[0]):
                    self.buffered = True      # a number buffer such as {d:NUM_TMS}: Emerald has no such string
                cur.append(args[0])
            elif cmd == "para":
                if cur:
                    self.paragraphs.append(cur)
                cur = [args[0]]
                if re.search(r"\{[a-z]:", args[0]):
                    self.buffered = True
            elif cmd in ("text_ram", "text_decimal", "text_bcd", "text_asm", "text_far", "text_move", "text_box"):
                self.buffered = True
                cur.append("…")
            elif cmd == "done":
                break                 # what follows in the label is unused text (std_text's TrashCanText)
            elif cmd in ("if", "else", "endc", "prompt", "text_end", "text_start", "text_promptbutton", "text_waitbutton",
                         "sound_item", "sound_fanfare", "text_dots", "text_pause", "text_low", "text_scroll",
                         "sound_caught_mon", "text_buffer"):
                continue
            else:
                problems[f"text command {cmd}"] += 1
        if cur:
            self.paragraphs.append(cur)
        self.charmap, self.problems = charmap, problems

    def convert(self, s):
        s = s.replace("<……>", "……").replace("<PLAYER>", "{PLAYER}").replace("<PLAY_G>", "{PLAYER}")
        split = s.replace("@", "").endswith("#-")      # "#-" "MON": keep the hyphen for join_split
        s = s.replace("<RIVAL>", RIVAL_NAME).replace("#-", "#").replace("#", "POKé")
        s = s.replace("‥", "..").replace("@", "") + ("-" if split else "")
        left = re.findall(r"<[^>]*>", s)
        for t in left:
            self.problems[f"text code {t} (stripped)"] += 1
            s = s.replace(t, "")
        plain = re.sub(r"\{[^}]*\}", "", s)
        for ch in plain:
            if ch not in self.charmap.chars:
                self.problems[f"character {ch!r}"] += 1
        return s

    def merged(self):
        """Paragraphs as lists of converted words. Crystal's \"para\" is a page break of its two-line
        box, often in mid-sentence; a break after a line that does not end a sentence is joined. A
        page in capitals only is a sign's heading and keeps its page."""
        paras = []
        for lines in self.paragraphs:
            words = []
            for i, ln in enumerate(lines):
                ws = self.convert(ln).split()
                if words and words[-1].endswith("-") and ws and len(words[-1]) > 1:
                    joined = join_split(words[-1][:-1], ws[0])     # a word hyphenated at the line end
                    if joined:
                        words[-1] = joined
                        ws = ws[1:]
                words += ws
            if not words:
                continue
            if paras and (paras[-1][-1] in ABBREVIATIONS or not re.search(r"[.!?…:)\"'\u201d]$", paras[-1][-1])
                    and not paras[-1][-1].endswith("$")
                    and not (self.is_title(paras[-1]) and not words[0][:1].islower())):
                joined = None
                if paras[-1][-1].endswith("-") and len(paras[-1][-1]) > 1:
                    joined = join_split(paras[-1][-1][:-1], words[0])      # split over a page break
                if joined:
                    paras[-1][-1] = joined
                    words = words[1:]
                paras[-1] += words
            else:
                paras.append(words)
        return paras

    @staticmethod
    def is_title(words):
        """A sign's or notice's heading ("ROUTE 32"): capitals only, not a sentence running over the page."""
        text = " ".join(words)
        return len(text) <= 30 and bool(re.search(r"[A-Z]", text)) and not re.search(r"[a-z,{]", text.replace("é", ""))

    def flowed(self, first_only=False):
        """The .string lines: paragraphs re-flowed to TEXT_WIDTH, \\n \\l between lines, \\p between paragraphs."""
        out = []
        paras = self.merged()
        if first_only:
            paras = paras[:1]
        for pi, words in enumerate(paras):
            rows, cur = [], ""
            for w in words:
                trial = (cur + " " + w) if cur else w
                if cur and self.charmap.width(trial) > TEXT_WIDTH:
                    rows.append(cur)
                    cur = w
                else:
                    cur = trial
            if cur:
                rows.append(cur)
            for ri, row in enumerate(rows):
                last_row = ri == len(rows) - 1
                last_para = pi == len(paras) - 1
                # a one-line heading shares its box with a one-line second paragraph
                heading = pi == 0 and len(paras) > 1 and len(rows) == 1 and self.is_title(words) \
                    and self.charmap.width(" ".join(paras[1])) <= TEXT_WIDTH
                if last_row and last_para:
                    sep = "$"
                elif last_row and heading:
                    sep = "\\n"
                elif last_row:
                    sep = "\\p"
                else:
                    sep = "\\n" if ri == 0 else "\\l"
                out.append(f'\t.string "{row}{sep}"')
        return out or ['\t.string "$"']


# ------------------------------------------------------------------- flags

class FlagAllocator:
    def __init__(self):
        self.order = json.loads(FLAG_MANIFEST.read_text())["flags"] if FLAG_MANIFEST.exists() else []
        self.used = set()

    def get(self, name):
        if name not in self.order:
            self.order.append(name)
        self.used.add(name)
        return name

    def write(self):
        FLAG_MANIFEST.write_text(json.dumps({
            "comment": "Johto flag allocation (import_crystal_events.py). Append only: a flag's number is "
                       "DITTO_FLAGS_START + 1024 + its index, and must never move.",
            "flags": self.order}, indent=1) + "\n")
        lines = [
            "#ifndef GUARD_CONSTANTS_DITTO_JOHTO_FLAGS_H",
            "#define GUARD_CONSTANTS_DITTO_JOHTO_FLAGS_H",
            "",
            "// Generated by tools/ditto/import_crystal_events.py from its allocation file",
            "// tools/ditto/import_crystal_events.flags.json; do not edit by hand.",
            "// Saved flags for Johto's item balls, hidden items and hidden NPCs.",
            f"// Johto owns the {JOHTO_FLAG_BUDGET} flags from DITTO_FLAGS_START + {KANTO_FLAG_BUDGET} (after Kanto's).",
            "",
            f"#define DITTO_JOHTO_FLAGS_START (DITTO_FLAGS_START + {KANTO_FLAG_BUDGET})",
            f"#define DITTO_JOHTO_FLAGS_BUDGET {JOHTO_FLAG_BUDGET}",
            f"#define DITTO_JOHTO_FLAGS_USED {len(self.order)}",
            "",
        ]
        width = max([len(n) for n in self.order] + [10])
        for i, name in enumerate(self.order):
            lines.append(f"#define {name:<{width}} (DITTO_JOHTO_FLAGS_START + {i})")
        lines += ["", "#if DITTO_JOHTO_FLAGS_USED > DITTO_JOHTO_FLAGS_BUDGET",
                  '#error "Johto uses more flags than it has room for"', "#endif", "",
                  "#endif // GUARD_CONSTANTS_DITTO_JOHTO_FLAGS_H", ""]
        FLAG_HEADER.write_text("\n".join(lines))


# ----------------------------------------------------------------- importer

class Importer:
    def __init__(self, crystal):
        self.root = crystal
        self.charmap = Charmap()
        self.flags = FlagAllocator()
        self.problems = Counter()
        self.stats = Counter()
        self.stubs = []          # (map, label, reason, crystal label, preview)
        self.notes = []
        self.dropped_items = Counter()
        self.swapped = set()
        self.dropped_marts = Counter()
        self.skipped_sprites = Counter()
        self.sprites_used = Counter()
        self.items = c_names("include/constants/items.h")
        self.species = c_names("include/constants/species.h")
        self.flag_names = c_names("include/constants/flags.h")
        self.item_by_norm = {norm(n[len("ITEM_"):]): n for n in self.items if n.startswith("ITEM_")}
        self.species_by_norm = {norm(n[len("SPECIES_"):]): n for n in self.species if n.startswith("SPECIES_")}
        self.tm_by_move = {}
        self.fruit_used = {}
        self.load_fruit_trees()
        for n in self.items:
            m = re.match(r"ITEM_(TM|HM)(\d+)_(\w+)$", n)
            if m:
                self.tm_by_move[(m.group(1), norm(m.group(3)))] = n
        self.manifest = json.loads(CRYSTAL_MANIFEST.read_text())
        self.maps = self.manifest["maps"]
        self.charmap_problems = Counter()
        # labels defined anywhere outside our blocks: generated labels must not clash
        self.hand_labels = set()
        for path in list((REPO / "data").rglob("*.inc")) + list((REPO / "data").rglob("*.s")):
            if path == COMMON_INC:
                continue
            self.hand_labels |= defined_labels(strip_block(path.read_text(encoding="utf-8")))
        self.map_const = {}
        self.sizes = {}
        for n in self.maps:
            mj = json.loads((REPO / "data/maps" / n / "map.json").read_text())
            self.map_const[n] = mj["id"]
        self.crystal_name = self.crystal_map_names()
        self.emitted = OrderedDict()   # our label -> (owner map, kind, lines)
        self.std = CrystalFile(self.root / "engine/events/std_scripts.asm")
        self.std_text = CrystalFile(self.root / "data/text/std_text.asm")
        self.marts = self.read_marts()
        self.initial_events = self.read_initial_events()
        self.std_used = OrderedDict()
        self.forced_hidden = set()
        self.trainers_used = set()
        self.heal = self.heal_locations()
        self.layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}

    # -------------------------------------------------------------- crystal data

    def crystal_map_names(self):
        """Our map name -> Crystal's .asm file name (they differ only when import_crystal.py renamed one)."""
        out = {}
        for n in self.maps:
            if (self.root / "maps" / f"{n}.asm").exists():
                out[n] = n
            else:
                bare = n.split("_", 1)[1] if "_" in n else n
                out[n] = bare if (self.root / "maps" / f"{bare}.asm").exists() else None
        return out

    def read_marts(self):
        text = (self.root / "data/items/marts.asm").read_text()
        consts = re.findall(r"const (MART_\w+)", (self.root / "constants/mart_constants.asm").read_text())
        table = re.findall(r"^\s*dw (\w+)\s*$", text.split("assert_table_length")[0], re.M)
        out = {}
        for const, label in zip(consts, table):
            m = re.search(rf"^{label}:\n(.*?)(?=^\w+:|\Z)", text, re.M | re.S)
            items = [i for i in re.findall(r"^\s*db (\w+)\s*(?:;.*)?$", m.group(1), re.M) if i != "-1"]
            out[const] = items[1:] if items and items[0].isdigit() else items
        return out

    def read_initial_events(self):
        text = self.std.labels["InitializeEventsScript"]
        out, lab = [], self.std.labels["InitializeEventsScript"]
        while lab:
            out += [a[0] for c, a in lab.cmds if c == "setevent"]
            nxt = self.std.labels.get(lab.next) if lab.next else None
            if lab.cmds and lab.cmds[-1][0] in TERMINATORS:
                break
            lab = nxt
        return set(out)

    # -------------------------------------------------------------- names

    def our(self, mapname, label):
        base = label.replace(".", "_")
        if base.startswith(mapname) and (len(base) == len(mapname) or not base[len(mapname)].islower()
                                         and not base[len(mapname)].isdigit()):
            base = base[len(mapname):].lstrip("_")
        return f"{mapname}_{base}" if base else mapname

    def swap(self, map_name, kind, crystal_item, item, qty):
        """What lies there in this game (johto_items.SWAPS), else the item as Crystal has it."""
        if (map_name, kind, crystal_item) not in johto_items.SWAPS:
            return item, qty
        self.swapped.add((map_name, kind, crystal_item))
        item, qty = johto_items.SWAPS[map_name, kind, crystal_item]
        if item not in self.items:
            sys.exit(f"johto_items.py: {item} is not an item")
        return item, str(qty)

    def item(self, crystal_item):
        """Emerald item constant for a Crystal item, or None (and counted as dropped)."""
        if crystal_item in ITEM_ALIASES:
            alias = ITEM_ALIASES[crystal_item]
            if alias in self.items:
                return alias
            self.dropped_items[crystal_item] += 1
            return None
        m = re.match(r"(TM|HM)_(\w+)$", crystal_item)
        if m:
            move = MOVE_ALIASES.get(m.group(2), m.group(2))
            hit = self.tm_by_move.get((m.group(1), norm(move)))
            if hit:
                return hit
            self.dropped_items[crystal_item] += 1
            return None
        hit = self.item_by_norm.get(norm(crystal_item))
        if hit:
            return hit
        self.dropped_items[crystal_item] += 1
        return None

    def species_const(self, name):
        return self.species_by_norm.get(norm(name))

    def event_flag(self, event, kind):
        """The FLAG_JOHTO_* for a Crystal EVENT_* (kind: ITEM, HIDE or HIDDEN_ITEM)."""
        base = event[len("EVENT_"):] if event.startswith("EVENT_") else event
        if kind == "HIDDEN_ITEM":
            base = re.sub(r"_HIDDEN(?=_|$)", "", base, count=1) if "_HIDDEN_" in base else base
        if kind == "HIDE" and f"FLAG_JOHTO_ITEM_{base}" in self.flags.order:
            kind = "ITEM"  # an item ball scripted by hand later keeps its flag
        return self.flags.get(f"FLAG_JOHTO_{kind}_{base}")

    # -------------------------------------------------------------- emission

    def emit(self, label, owner, kind, lines):
        # a text defined by hand outside the blocks replaces Crystal's words under the same name
        if kind == "text" and label in self.hand_labels:
            return
        if label not in self.emitted:
            self.emitted[label] = (owner, kind, lines)

    def text_label(self, cf, mapname, crystal_label, first_only=False):
        """Emit a Crystal text as a string label; returns its label, or None if it is not translatable."""
        lab = cf.labels.get(crystal_label)
        if lab is None or not cf.is_text(crystal_label):
            return None
        t = Text(lab, self.charmap, self.problems)
        if t.buffered and not first_only:
            return None
        ours = self.our(mapname, crystal_label)
        if first_only:
            ours += "_Placeholder"
        if ours not in self.emitted:
            self.emit(ours, mapname, "text", t.flowed(first_only))
        return ours

    # -------------------------------------------------------------- script analysis

    def closure(self, cf, root):
        """Every (cmd, args) reachable from a label through jumps, in discovery order."""
        seen, queue, out = set(), [root], []
        while queue:
            name = queue.pop(0)
            if name in seen or name not in cf.labels:
                continue
            seen.add(name)
            lab = cf.labels[name]
            if cf.is_text(name):
                continue
            out += lab.cmds
            for cmd, args in lab.cmds:
                for a in args:
                    if a in cf.labels and a not in seen and not cf.is_text(a):
                        queue.append(a)
            if lab.cmds and lab.cmds[-1][0] not in TERMINATORS and lab.next:
                queue.append(lab.next)
        return out

    def stub_reason(self, cmds):
        names = [c for c, _ in cmds]
        for pattern, reason in STUB_REASONS:
            for alt in pattern.split("|"):
                if alt in names:
                    what = ""
                    if alt in ("special", "trade", "pokemart", "fruittree"):
                        args = next(a for c, a in cmds if c == alt)
                        what = f" {args[0]}" if args else ""
                    return f"{reason}: {alt}{what}"
        return "unported commands: " + ", ".join(sorted(set(names) - {"end", "opentext", "closetext", "waitbutton",
                                                                      "faceplayer", "writetext"}))[:60]

    def first_text(self, cf, cmds):
        for cmd, args in cmds:
            if cmd in ("writetext", "jumptext", "jumptextfaceplayer") and args and cf.is_text(args[0]):
                return args[0]
            if cmd == "trainer" and len(args) > 3 and cf.is_text(args[3]):
                return args[3]
        return None

    def stub(self, cf, mapname, crystal_label, kind, reason, own_cmds=None):
        ours = self.our(mapname, crystal_label)
        if ours in self.emitted:
            return ours
        cmds = self.closure(cf, crystal_label)
        if reason is None:
            reason = self.stub_reason(cmds)
        text = self.first_text(cf, cmds)
        lines = [f"{PLACEHOLDER} needs hand script ({reason}; Crystal {crystal_label})"]
        preview = ""
        if text:
            t = self.text_label(cf, mapname, text, first_only=True)
            lines.append(f"\tmsgbox {t}, {'MSGBOX_SIGN' if kind == 'bg' else 'MSGBOX_NPC'}")
            preview = " ".join(" ".join(x) for x in Text(cf.labels[text], self.charmap, Counter()).paragraphs[:1])[:70]
        lines.append("\tend")
        self.emit(ours, mapname, "stub", lines)
        self.stubs.append((mapname, ours, reason, crystal_label, preview))
        return ours

    def std_script(self, name):
        """Our label for a text-only Crystal standard script, emitting it once; None if it is not one."""
        text = STD_TEXT_SCRIPTS.get(name)
        if text is None or text not in self.std_text.labels:
            return None
        if name not in self.std_used:
            ours = f"DittoJohto_EventScript_{name[:-len('Script')]}"
            t = Text(self.std_text.labels[text], self.charmap, self.problems)
            tl = f"DittoJohto_Text_{text}"
            self.std_used[name] = (ours, tl, t.flowed())
        return self.std_used[name][0]

    PLAIN = re.compile(r"^(faceplayer )?opentext (writetext (cry )?(waitbutton|promptbutton) )+closetext( end)?$")

    def translate(self, cf, mapname, crystal_label, kind, sprite=None):
        """Translate a Crystal script to our label, or return (None, reason or None)."""
        lab = cf.labels.get(crystal_label)
        if crystal_label == "ObjectEvent":
            return None, "script assigned at run time (Crystal's ObjectEvent)"
        if lab is None or not lab.cmds:
            return None, f"missing script {crystal_label}"
        cmds = [(c, a) for c, a in lab.cmds]
        names = " ".join(c for c, _ in cmds)
        ours = self.our(mapname, crystal_label)
        # text only
        if cmds[0][0] in ("jumptextfaceplayer", "jumptext") and len(cmds) == 1:
            t = self.text_label(cf, mapname, cmds[0][1][0])
            if t is None:
                return None, "text with buffered strings"
            if kind == "bg":
                self.emit(ours, mapname, "script", [f"\tmsgbox {t}, MSGBOX_SIGN", "\tend"])
            elif cmds[0][0] == "jumptextfaceplayer":
                self.emit(ours, mapname, "script", [f"\tmsgbox {t}, MSGBOX_NPC", "\tend"])
            else:
                self.emit(ours, mapname, "script", ["\tlock", f"\tmsgbox {t}, MSGBOX_DEFAULT", "\trelease", "\tend"])
            return ours, None
        if cmds[0][0] == "jumpstd" and len(cmds) == 1:
            std = self.std_script(cmds[0][1][0])
            if std is None:
                return None, f"standard script {cmds[0][1][0]}"
            self.emit(ours, mapname, "script", [f"\tgoto {std}"])
            return ours, None
        if self.PLAIN.match(names):
            body, face = [], cmds[0][0] == "faceplayer"
            i = 0
            while i < len(cmds):
                c, a = cmds[i]
                if c == "writetext":
                    t = self.text_label(cf, mapname, a[0])
                    if t is None:
                        return None, "text with buffered strings"
                    cry = None
                    if i + 1 < len(cmds) and cmds[i + 1][0] == "cry":
                        cry = self.species_const(cmds[i + 1][1][0])
                        if cry is None:
                            return None, f"species {cmds[i + 1][1][0]}"
                        i += 1
                    if cry:
                        body.append(f"\tplaymoncry {cry}, CRY_MODE_NORMAL")
                    body.append(f"\tmsgbox {t}, MSGBOX_DEFAULT")
                    if cry:
                        body.append("\twaitmoncry")
                i += 1
            if kind == "bg":
                lines = ["\tlockall"] + body + ["\treleaseall", "\tend"]
            else:
                lines = ["\tlock"] + (["\tfaceplayer"] if face else []) + body + ["\trelease", "\tend"]
            self.emit(ours, mapname, "script", lines)
            return ours, None
        if re.match(r"^(faceplayer )?opentext pokemart closetext( end)?$", names):
            args = next(a for c, a in cmds if c == "pokemart")
            return self.mart(cf, mapname, ours, args)
        return None, None

    def trainer_text(self, cf, mapname, label):
        """A trainer's text label; a text with buffered strings falls back to its first paragraph."""
        t = self.text_label(cf, mapname, label)
        if t is None and cf.is_text(label):
            t = self.text_label(cf, mapname, label, first_only=True)
            self.stats["trainer texts shortened (buffered strings)"] += 1
        return t

    def trainer(self, cf, mapname, label, cmds):
        """Translate a Crystal `trainer` object script to a real trainer: (our label, None) or (None, reason)."""
        if not cmds or cmds[0][0] != "trainer" or len(cmds[0][1]) < 7:
            return None, "trainer battle with a scripted outcome"
        group, tid, _flag, seen, win, _loss, after = cmds[0][1][:7]
        ours_id = CRYSTAL_TRAINERS.get((group, tid))
        if ours_id is None:
            return None, f"trainer {group} {tid} has no data (run import_crystal_trainers.py)"
        seen_l = self.trainer_text(cf, mapname, seen)
        win_l = self.trainer_text(cf, mapname, win)
        if seen_l is None or win_l is None:
            return None, f"trainer text {seen if seen_l is None else win} not found"
        after_l = None
        # The script's own lines only: its branches are the phone's rematches and gifts.
        for cmd, args in (cf.labels[after].cmds if after in cf.labels else []):
            if cmd == "writetext" and args and cf.is_text(args[0]):
                after_l = self.trainer_text(cf, mapname, args[0])
                break
        ours = self.our(mapname, label)
        lines = [f"\ttrainerbattle_single {ours_id}, {seen_l}, {win_l}"]
        if after_l:
            lines.append(f"\tmsgbox {after_l}, MSGBOX_AUTOCLOSE")
        else:
            self.stats["trainers with no after-battle text"] += 1
            # the engine locked before jumping back here, so a beaten trainer must still release
            lines.append("\trelease")
        lines.append("\tend")
        self.emit(ours, mapname, "script", lines)
        self.trainers_used.add(ours_id)
        return ours, None

    def mart(self, cf, mapname, ours, args):
        if args[0] != "MARTTYPE_STANDARD" or args[1] not in self.marts:
            return None, f"shop: {args[0]} {args[1]}"
        stock = args[1]
        items, dropped = [], []
        for crystal_item in self.marts[stock]:
            e = self.item(crystal_item)
            if e is not None:
                items.append(e)
            else:
                dropped.append(crystal_item)
        for d in dropped:
            self.dropped_marts[d] += 1
        items_label = f"{mapname}_Items_{stock[len('MART_'):].title().replace('_', '')}"
        lines = ["\tlock", "\tfaceplayer", "\tmessage gText_HowMayIServeYou", "\twaitmessage",
                 f"\tpokemart {items_label}", "\tmsgbox gText_PleaseComeAgain, MSGBOX_DEFAULT", "\trelease", "\tend"]
        if dropped:
            lines.insert(0, f"@ Crystal's stock also had {', '.join(dropped)}, which this game does not have.")
        self.emit(ours, mapname, "script", lines)
        self.emit(items_label, mapname, "data", ["\t.align 2"] + [f"\t.2byte {i}" for i in items] + ["\tpokemartlistend"])
        return ours, None

    def load_fruit_trees(self):
        """{FRUITTREE_NAME: (id starting at 1, Crystal item)} from Crystal's constants and item table."""
        consts = re.findall(r"^\s*const (FRUITTREE_\w+)", (self.root / "constants/script_constants.asm").read_text(), re.M)
        table = (self.root / "data/items/fruit_trees.asm").read_text()
        items = re.findall(r"^\s*db (\w+)\s*(?:;|$)", table.split("FruitTreeItems:")[1], re.M)
        self.fruit_trees = {c: (i + 1, items[i]) for i, c in enumerate(consts)}

    def fruit_flag_name(self, tree):
        return "FLAG_DAILY_JOHTO_FRUIT_" + tree[len("FRUITTREE_"):]

    def fruit_tree(self, mapname, ours, tree):
        """The script of a fruit tree: its item and flag, then the shared body. (our label, None) or (None, reason)."""
        info = self.fruit_trees.get(tree)
        if info is None:
            return None, f"unknown fruit tree {tree}"
        tid, crystal_item = info
        if tid > 23:
            return None, f"{tree} is a Kanto tree"
        item = FRUIT_ITEMS.get(crystal_item)
        if item is None or item not in self.items:
            return None, f"fruit {crystal_item} has no item in this game"
        flag = self.fruit_flag_name(tree)
        self.fruit_used[tree] = (tid, item, crystal_item)
        self.emit(ours, mapname, "script", [
            f"\tsetvar VAR_0x8008, {item}", "\tsetvar VAR_0x8009, FALSE",
            f"\tcall_if_set {flag}, {ours}_PickedToday", f"\tgoto {ours}_Bears",
        ])
        self.emit(ours + "_Bears", mapname, "script", [
            "\tcall DittoJohto_EventScript_FruitTree",
            f"\tgoto_if_eq VAR_RESULT, TRUE, {ours}_Picked", "\tend"])
        self.emit(ours + "_Picked", mapname, "script", [f"\tsetflag {flag}", "\tend"])
        self.emit(ours + "_PickedToday", mapname, "script", ["\tsetvar VAR_0x8009, TRUE", "\treturn"])
        self.stats["objects: fruit tree"] += 1
        return ours, None

    def write_fruit_header(self):
        lines = [
            "#ifndef GUARD_CONSTANTS_DITTO_JOHTO_FRUIT_TREES_H", "#define GUARD_CONSTANTS_DITTO_JOHTO_FRUIT_TREES_H", "",
            "// Generated by tools/ditto/import_crystal_events.py; do not edit by hand.",
            "// One picked-today flag per Johto fruit tree (Crystal's FRUITTREE ids 1-23). They are Emerald daily",
            "// flags (DAILY_FLAGS_START + 0x15 ... 0x2B), cleared by ClearDailyFlags when the in-game day changes,",
            "// so every tree bears again each day and nothing extra is saved. Included from flags.h.", ""]
        names = sorted(((i, c) for c, (i, _) in self.fruit_trees.items() if i <= 23))
        w = max(len(self.fruit_flag_name(c)) for _, c in names)
        for i, c in names:
            lines.append(f"#define {self.fruit_flag_name(c):<{w}} (DAILY_FLAGS_START + {FRUIT_DAILY_FIRST + i - 1:#x})")
        lines += ["", "#endif // GUARD_CONSTANTS_DITTO_JOHTO_FRUIT_TREES_H", ""]
        FRUIT_HEADER.write_text("\n".join(lines))

    def nurse(self, mapname, ours, local_id):
        self.emit(ours, mapname, "script", [
            f"\tsetvar VAR_0x800B, {local_id}", "\tcall Common_EventScript_PkmnCenterNurse",
            "\twaitmessage", "\twaitbuttonpress", "\trelease", "\tend"])
        return ours

    def heal_locations(self):
        """HEAL_LOCATION_JOHTO_* from Crystal's spawn points: {Pokemon Center map: {id, map, x, y}}."""
        spawns = {}
        for m in re.finditer(r"^\s*spawn (\w+),\s*(-?\d+),\s*(-?\d+)", (self.root / "data/maps/spawn_points.asm").read_text(), re.M):
            spawns[m.group(1)] = (int(m.group(2)), int(m.group(3)))
        by_id = {v: k for k, v in self.map_const.items()}
        out = {}
        for pc, const in PC_SPAWN.items():
            town = by_id.get("MAP_" + const)
            if town is None or const not in spawns:
                self.problems[f"{pc}: no spawn point for {const}"] += 1
                continue
            x, y = spawns[const]
            out[pc] = {"id": "HEAL_LOCATION_JOHTO_" + const, "map": "MAP_" + const, "x": x, "y": y}
        return out

    def write_heal_locations(self):
        data = json.loads(HEAL_JSON.read_text())
        # replace this region's entries where they already are, so the order does not depend
        # on which importer ran last (the other one's entries stay where they are)
        cur = data["heal_locations"]
        mine = lambda h: h["id"].startswith("HEAL_LOCATION_JOHTO_")
        at = next((i for i, h in enumerate(cur) if mine(h)), len(cur))
        before = [h for h in cur[:at] if not mine(h)]
        after = [h for h in cur[at:] if not mine(h)]
        mine_new = list(self.heal.values())
        # the player's house in New Bark is the respawn point before any Johto Pokemon Center
        # (area 1; PlayersHouse1F's script calls setrespawn on arrival): hand-made, kept here
        mine_new.append({"id": "HEAL_LOCATION_JOHTO_PLAYERS_HOUSE", "map": "MAP_PLAYERS_HOUSE_1F", "x": 7, "y": 5})
        data["heal_locations"] = before + mine_new + after
        HEAL_JSON.write_text(json.dumps(data, indent=2) + "\n")

    def layout_size(self, mj):
        lay = self.layouts[mj["layout"]]
        return lay["width"], lay["height"]

    # -------------------------------------------------------------- one map

    def do_map(self, name):
        cname = self.crystal_name[name]
        d = REPO / "data/maps" / name
        mj = json.loads((d / "map.json").read_text())
        scripts_path = d / "scripts.inc"
        scripts_text = scripts_path.read_text()
        outside = strip_block(scripts_text)
        hand = defined_labels(outside) | SHARED_HAND_LABELS
        # hand scripts that open with a trainerbattle: the engine reads a trainer object's script as one when it
        # spots the player, so only these may keep Crystal's sight
        battlers = set(re.findall(r"^(\w+)::?[ \t]*\n(?:[ \t]*(?:@[^\n]*)?\n)*[ \t]+trainerbattle", outside, re.M))
        overrides = HAND_OVERRIDES.get(name, {})
        override_labels = {v["label"] for v in overrides.values() if not v.get("keep")}
        hand = hand | {v["label"] for v in overrides.values() if v.get("keep")}
        header = [f"@ Crystal's events for {cname}, translated by tools/ditto/import_crystal_events.py."]
        if cname is None:
            self.problems[f"{name}: no Crystal map file"] += 1
            return name, header, [], outside, scripts_path
        cf = CrystalFile(self.root / "maps" / f"{cname}.asm")
        mapid = self.map_const[name][len("MAP_"):]
        existing_trees = [o for o in (mj.get("object_events") or []) if o.get("script") == "EventScript_CutTree"]
        # an object keeps the local_id its map.json entry was given by hand (scripts name it), when the
        # regenerated object has the same script label, tile and hide flag (two objects can share a script
        # and a tile: Burned Tower B1F's dormant and awake beasts differ only by their flag)
        old_local_ids = {(o["script"], o["x"], o["y"], o.get("flag", "0")): o["local_id"]
                         for o in (mj.get("object_events") or []) if o.get("local_id")}
        next_temp = 0x11 + len(existing_trees)

        objects, auto_merged = [], set()
        for args in cf.objects:
            x, y, sprite, move, rx, ry, h1, h2, pal, otype, sight, script, evflag = args[:13]
            x, y = int(x), int(y)
            if script in DROP_OBJECTS.get(name, ()):
                self.stats["objects dropped (replaced by hand design)"] += 1
                continue
            spr = sprite[len("SPRITE_"):]
            try:
                g = cgm.gfx(sprite)
                mt = cgm.movement(move)
            except KeyError as e:
                self.problems[f"{name}: {e} not in crystal_gfx_map"] += 1
                continue
            self.sprites_used[spr] += 1
            g = GFX_OVERRIDES.get(name, {}).get(script, g)
            if spr == "SUPER_NERD" and "EUSINE" in evflag:
                g = "OBJ_EVENT_GFX_JOHTO_EUSINE"   # his flag tells him from the other super nerds
            obj = OrderedDict([
                ("graphics_id", g), ("x", x), ("y", y), ("elevation", 3), ("movement_type", mt),
                ("movement_range_x", int(rx)), ("movement_range_y", int(ry)),
                ("trainer_type", "TRAINER_TYPE_NONE"), ("trainer_sight_or_berry_tree_id", "0"),
                ("script", "0x0"), ("flag", "0")])
            time_limited = not ((h1 == "-1" and h2 == "-1") or h1 == h2) and not (h1 == "-1" and h2 == "-1")
            hours = h2 if h1 == "-1" else f"{h1}-{h2}"
            if h1 == "-1" and h2 != "-1":
                time_limited = True
            if script.endswith("_MapEvents"):
                script = "ObjectEvent"      # Crystal points one object at its own event table by mistake
            spec = overrides.get(script, {})
            if spec.get("keep"):
                # the hand-made object stands in for Crystal's, at its own place and sprite
                # (the placeholder gym leaders: some are not where Crystal puts them)
                self.stats["objects: hand-made kept in place of Crystal's"] += 1
                continue
            our_label = spec.get("label") or self.our(name, script)
            flag_const = evflag if evflag != "-1" else None
            item_ball = otype == "OBJECTTYPE_ITEMBALL"
            if our_label in hand:
                obj["script"] = our_label
                obj["flag"] = self.event_flag(flag_const, "HIDE") if flag_const else "0"
                if otype == "OBJECTTYPE_TRAINER" and our_label in battlers:
                    # a hand-scripted trainer (scripted outcome) keeps Crystal's sight, as Kanto's does
                    obj["trainer_type"] = "TRAINER_TYPE_NORMAL"
                    obj["trainer_sight_or_berry_tree_id"] = str(int(sight))
                auto_merged.add(our_label)
                self.stats["objects: hand-scripted in place"] += 1
                objects.append(obj)
                continue
            lab = cf.labels.get(script)
            cmds = lab.cmds if lab else []
            first = cmds[0][0] if cmds else ""
            if spr == "ROCK" and move.endswith("SMASHABLE_ROCK"):
                obj["script"], obj["graphics_id"] = "EventScript_RockSmash", "OBJ_EVENT_GFX_BREAKABLE_ROCK"
                if next_temp > 0x1F:
                    self.problems[f"{name}: more rocks and trees than temporary flags"] += 1
                else:
                    obj["flag"] = f"FLAG_TEMP_{next_temp:X}"
                    next_temp += 1
                self.stats["objects: rock"] += 1
                objects.append(obj)
                continue
            if spr == "BOULDER" and move.endswith("STRENGTH_BOULDER"):
                obj["script"], obj["graphics_id"] = "EventScript_StrengthBoulder", "OBJ_EVENT_GFX_PUSHABLE_BOULDER"
                self.stats["objects: boulder"] += 1
                objects.append(obj)
                continue
            if first == "fruittree" and len(cmds) == 1 and not time_limited:
                result, reason = self.fruit_tree(name, our_label, cmds[0][1][0])
                if result:
                    obj["script"] = result
                    if flag_const:
                        obj["flag"] = self.event_flag(flag_const, "HIDE")
                    objects.append(obj)
                    continue
                self.problems[f"{name}: {reason}"] += 1
            if item_ball:
                item = cmds[0][1][0] if first == "itemball" else None
                qty = cmds[0][1][1] if first == "itemball" and len(cmds[0][1]) > 1 else "1"
                e = self.item(item) if item else None
                e, qty = self.swap(name, "ball", item, e, qty)
                if e is None:
                    self.stats["item balls dropped (item not in this game)"] += 1
                    continue
                ours = self.our(name, script)
                self.emit(ours, name, "script", [f"\tfinditem {e}" + (f", {qty}" if qty != "1" else ""), "\tend"])
                obj["script"] = ours
                obj["flag"] = self.event_flag(flag_const, "ITEM") if flag_const else "0"
                self.stats["objects: item ball"] += 1
                objects.append(obj)
                continue
            reason = None
            result = None
            if otype == "OBJECTTYPE_TRAINER":
                result, reason = self.trainer(cf, name, script, cmds)
                if result:
                    obj["trainer_type"] = "TRAINER_TYPE_NORMAL"
                    obj["trainer_sight_or_berry_tree_id"] = str(int(sight))
                    self.stats["objects: trainer (real battle)"] += 1
                    if time_limited:
                        self.stats["trainers with a time-of-day limit (shown all day)"] += 1
            elif time_limited:
                reason = f"time of day ({hours})"
            elif first == "jumpstd" and cmds[0][1][0] == "PokecenterNurseScript":
                obj["local_id"] = f"LOCALID_{mapid}_NURSE"
                result = self.nurse(name, our_label, obj["local_id"])
                self.stats["objects: nurse"] += 1
            if result is None and reason is None:
                result, reason = self.translate(cf, name, script, "object", sprite)
                if result:
                    self.stats["objects: " + ("mart clerk" if "pokemart" in " ".join(c for c, _ in cmds) else "talker")] += 1
            if result is None:
                result = self.stub(cf, name, script, "object", reason)
                self.stats["objects: stub (needs hand script)"] += 1
                if otype == "OBJECTTYPE_TRAINER":
                    self.stats["objects: trainer left as a stub (scripted outcome)"] += 1
            obj["script"] = result
            if flag_const:
                obj["flag"] = self.event_flag(flag_const, "HIDE")
            objects.append(obj)

        bgs = []
        for args in cf.bgs:
            x, y, btype, script = int(args[0]), int(args[1]), args[2][len("BGEVENT_"):], args[3]
            lab = cf.labels.get(script)
            cmds = lab.cmds if lab else []
            if btype == "ITEM":
                if not cmds or cmds[0][0] != "hiddenitem":
                    self.problems[f"{name}: hidden item script {script} not simple"] += 1
                    continue
                e, _ = self.swap(name, "hidden", cmds[0][1][0], self.item(cmds[0][1][0]), "1")
                if e is None:
                    self.stats["hidden items dropped (item not in this game)"] += 1
                    continue
                flag = self.event_flag(cmds[0][1][1], "HIDDEN_ITEM")
                bgs.append(OrderedDict(type="hidden_item", x=x, y=y, elevation=0, item=e, flag=flag))
                self.stats["bg: hidden item"] += 1
                continue
            our_label = self.our(name, script)
            facing = f"BG_EVENT_PLAYER_FACING_{BG_FACING[btype]}"
            if our_label in hand:
                auto_merged.add(our_label)
                self.stats["bg: sign hand-scripted in place"] += 1
                bgs.append(OrderedDict(type="sign", x=x, y=y, elevation=0, player_facing_dir=facing, script=our_label))
                continue
            result, reason = (None, "conditional sign (BGEVENT_" + btype + ")") if btype in ("IFSET", "IFNOTSET") \
                else self.translate(cf, name, script, "bg")
            if result:
                self.stats["bg: sign"] += 1
            else:
                result = self.stub(cf, name, script, "bg", reason)
                self.stats["bg: stub (needs hand script)"] += 1
            bgs.append(OrderedDict(type="sign", x=x, y=y, elevation=0, player_facing_dir=facing, script=result))

        # Crystal parks objects at (0, 0) or off the map, and stacks time-of-day variants on one tile.
        w, h = self.layout_size(mj)
        kept_tiles = {(o["x"], o["y"]) for o in (mj.get("object_events") or [])
                      if o.get("script") in hand and o.get("script") not in override_labels | auto_merged}
        seen, final = {}, []
        for o in objects:
            tile = (o["x"], o["y"])
            if not (0 <= o["x"] < w and 0 <= o["y"] < h):
                self.stats["objects dropped (off the map)"] += 1
                continue
            if tile in kept_tiles and o["script"] not in auto_merged:
                self.stats["objects dropped (a hand-made object stands on the tile)"] += 1
                continue
            if tile in seen:
                if o["flag"] == "0":
                    self.stats["objects dropped (stacked on another with no hide flag)"] += 1
                    continue
                self.forced_hidden.add(o["flag"])
                self.stats["stacked objects hidden at new game"] += 1
            else:
                seen[tile] = o
            final.append(o)
        objects = final
        for o in objects:
            lid = old_local_ids.get((o["script"], o["x"], o["y"], o.get("flag", "0")))
            if lid and "local_id" not in o:
                o["local_id"] = lid

        for a in cf.scenes:
            header.append(f"@ Crystal scene script not ported (story state): {', '.join(a)}")
        for a in cf.callbacks:
            header.append(f"@ Crystal map callback not ported: {', '.join(a)}")
        for a in cf.coords:
            header.append(f"@ Crystal trigger not placed: ({a[0]}, {a[1]}) {a[2]} -> {a[3]}")
            self.stats["coord triggers not placed"] += 1

        # merge with hand-made events
        kept_objs = [o for o in mj.get("object_events") or []
                     if o.get("script") in hand and o.get("script") not in override_labels | auto_merged]
        trees = [o for o in mj.get("object_events") or [] if o.get("script") == "EventScript_CutTree"]
        kept_bgs = [b for b in mj.get("bg_events") or []
                    if (b.get("type") != "hidden_item" and b.get("script") in hand and b.get("script") not in auto_merged)
                    or (b.get("type") == "hidden_item" and not str(b.get("flag", "")).startswith("FLAG_JOHTO_"))]
        kept_coords = [c for c in mj.get("coord_events") or [] if c.get("script") in hand]
        missing = override_labels - {o["script"] for o in objects}
        if missing:
            self.problems[f"{name}: merge target never placed {sorted(missing)}"] += 1
        self.stats["hand-made objects kept"] += len(kept_objs)
        mj["object_events"] = objects + kept_objs + trees
        mj["bg_events"] = bgs + kept_bgs
        mj["coord_events"] = kept_coords
        (d / "map.json").write_text(json.dumps(mj, indent=2, ensure_ascii=False) + "\n")

        map_scripts = []
        trivial = f"{name}_MapScripts::\n\t.byte 0\n"
        if trivial in outside:
            outside = outside.replace(trivial, "", 1)
            hand.discard(f"{name}_MapScripts")
        if f"{name}_MapScripts" not in hand:
            if name in self.heal:
                map_scripts = [f"{name}_MapScripts::", f"\tmap_script MAP_SCRIPT_ON_TRANSITION, {name}_OnTransition_Respawn",
                               "\t.byte 0", "", f"{name}_OnTransition_Respawn:", f"\tsetrespawn {self.heal[name]['id']}", "\tend"]
            else:
                map_scripts = [f"{name}_MapScripts::", "\t.byte 0"]
        elif name in self.heal:
            self.notes.append(f"{name}: has hand-written map scripts; add setrespawn {self.heal[name]['id']} by hand")
        return name, header, map_scripts, outside, scripts_path

    # -------------------------------------------------------------------- run

    def run(self):
        per_map = [self.do_map(n) for n in sorted(self.maps)]
        by_owner = {}
        for label, (owner, kind, lines) in self.emitted.items():
            by_owner.setdefault(owner, []).append((label, kind, lines))
        for name, header, map_scripts, outside, path in per_map:
            parts = ["\n".join(header)]
            if map_scripts:
                parts.append("\n".join(map_scripts))
            entries = by_owner.pop(name, [])
            order = {"script": 0, "stub": 0, "data": 1, "text": 2}
            for label, kind, lines in sorted(entries, key=lambda e: order[e[1]]):
                if kind == "stub":
                    parts.append("\n".join([lines[0], f"{label}::"] + lines[1:]))
                elif kind == "data":
                    parts.append("\n".join([f"{label}:"] + lines))
                elif kind == "text":
                    parts.append("\n".join([f"{label}:"] + lines))
                else:
                    head = [l for l in lines if l.startswith("@")]
                    body = [l for l in lines if not l.startswith("@")]
                    parts.append("\n".join(head + [f"{label}::"] + body))
            text = outside.rstrip("\n")
            text = (text + "\n\n" if text else "") + f"{BEGIN}\n" + "\n\n".join(parts) + f"\n{END}\n"
            path.write_text(editor_overrides.apply_texts(text))
        if by_owner:
            raise SystemExit(f"labels with no map to hold them: {sorted(by_owner)[:5]}")
        self.flags.write()
        self.write_fruit_header()
        self.write_common()
        self.write_heal_locations()

    def write_common(self):
        lines = ["@ Generated by tools/ditto/import_crystal_events.py; do not edit by hand.", "",
                 "@ Crystal's new-game events (InitializeEventsScript), for the Johto objects they hide.",
                 "@ Called from the new game script.",
                 "EventScript_DittoJohtoResetMapFlags::"]
        n = 0
        for flag in self.flags.order:
            if not flag.startswith("FLAG_JOHTO_HIDE_") or flag not in self.flags.used:
                continue
            if "EVENT_" + flag[len("FLAG_JOHTO_HIDE_"):] in self.initial_events or flag in self.forced_hidden:
                lines.append(f"\tsetflag {flag}")
                n += 1
        lines.append("\treturn")
        self.stats["flags set at new game"] = n
        lines += ["", "@ Crystal's standard scripts that only show a text."]
        for name, (ours, tl, text) in self.std_used.items():
            lines += ["", f"{ours}::", f"\tmsgbox {tl}, MSGBOX_SIGN", "\tend", "", f"{tl}:"] + text
        COMMON_INC.write_text("\n".join(lines) + "\n")

    def report(self, verbose):
        print("Johto events imported:")
        for k, v in sorted(self.stats.items()):
            print(f"  {k}: {v}")
        print(f"flags: {len(self.flags.order)} allocated ({len(self.flags.used)} in use) of {JOHTO_FLAG_BUDGET} for Johto; "
              f"{2048 - KANTO_FLAG_BUDGET - len(self.flags.order)} of the 2048 DITTO flags remain after Kanto's budget")
        for key in sorted(set(johto_items.SWAPS) - self.swapped):
            print("johto_items.py: no such item in Crystal:", key)
        if self.dropped_items:
            print("items dropped (not in this game):", dict(self.dropped_items))
        if self.dropped_marts:
            print("mart stock dropped (not in this game):", dict(self.dropped_marts))
        for k, v in sorted(self.problems.items()):
            print(f"  note: {k} x{v}")
        for n in self.notes:
            print("  note:", n)
        reasons = Counter(r.split(":")[0].split(" (")[0] for _, _, r, _, _ in self.stubs)
        print(f"stubs needing hand scripts: {len(self.stubs)}")
        for r, c in reasons.most_common():
            print(f"  {c:4} {r}")
        if verbose:
            for m, label, reason, crystal_label, text in self.stubs:
                print(f"  {m}: {label} [{reason}] {text}")


# -------------------------------------------------------------------- checks

class Checker:
    """Static checks on the Johto maps as they are now (after an import)."""

    def __init__(self, imp):
        self.imp = imp
        self.issues = []
        self.layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}
        self.repo_labels = set()
        for path in list((REPO / "data").rglob("*.inc")) + list((REPO / "data").rglob("*.s")):
            self.repo_labels |= defined_labels(path.read_text(encoding="utf-8"))
        self.gfx = c_names("include/constants/event_objects.h")
        self.movement = c_names("include/constants/event_object_movement.h")
        self.flags = c_names("include/constants/flags.h") | set(imp.flags.order) | {imp.fruit_flag_name(c) for c in imp.fruit_trees}
        self.items = imp.items
        self.behaviors = self.load_behaviors()
        self.attr_cache = {}

    @staticmethod
    def load_behaviors():
        body = re.search(r"enum\s*\{(.*?)\};", (REPO / "include/constants/metatile_behaviors.h").read_text(), re.S).group(1)
        body = re.sub(r"//.*", "", body)
        names, i = {}, 0
        for entry in body.split(","):
            entry = entry.strip()
            if not entry:
                continue
            if "=" in entry:
                entry, v = (p.strip() for p in entry.split("="))
                i = int(v, 0)
            names[i] = entry
            i += 1
        return names

    def tile_attrs(self, layout):
        heads = "".join(f.read_text() for f in sorted((REPO / "src/data/tilesets").glob("*.h")))
        out = []
        for ts in (layout["primary_tileset"], layout["secondary_tileset"]):
            m = re.search(rf"struct Tileset {ts}\s*=\s*\{{[^}}]*?\.metatileAttributes\s*=\s*(\w+)", heads, re.S)
            sym = m.group(1)
            m = re.search(rf"{sym}\[\]\s*=\s*INCBIN_U16\(\"([^\"]+)\"\)", heads)
            data = (REPO / m.group(1)).read_bytes()
            out.append([v for (v,) in struct.iter_unpack("<H", data)])
        return out

    def run(self):
        for name in sorted(self.imp.maps):
            d = REPO / "data/maps" / name
            mj = json.loads((d / "map.json").read_text())
            lay = self.layouts[mj["layout"]]
            w, h = lay["width"], lay["height"]
            raw = (REPO / lay["blockdata_filepath"]).read_bytes()
            grid = struct.unpack(f"<{w * h}H", raw[: w * h * 2])
            key = (lay["primary_tileset"], lay["secondary_tileset"])
            if key not in self.attr_cache:
                self.attr_cache[key] = self.tile_attrs(lay)
            prim, sec = self.attr_cache[key]

            def behavior(x, y):
                mt = grid[y * w + x] & 0x3FF
                attrs = prim if mt < 512 else sec
                i = mt if mt < 512 else mt - 512
                return self.behaviors.get(attrs[i] & 0xFF, "?") if i < len(attrs) else "?"

            warps = {(wp["x"], wp["y"]) for wp in mj["warp_events"]}
            spots = Counter()
            gfxs = set()
            for o in mj["object_events"]:
                x, y = o["x"], o["y"]
                where = f"{name} ({x},{y}) {o['graphics_id'][len('OBJ_EVENT_GFX_'):]} {o['script']}"
                hidden = o["flag"] != "0"
                gfxs.add(o["graphics_id"])
                for field, known in (("graphics_id", self.gfx), ("movement_type", self.movement)):
                    if o[field] not in known and o[field] != "0":
                        self.issues.append(("unknown constant", f"{where}: {field} {o[field]}"))
                if o["flag"] != "0" and o["flag"] not in self.flags:
                    self.issues.append(("unknown constant", f"{where}: flag {o['flag']}"))
                if not (0 <= x < w and 0 <= y < h):
                    self.issues.append(("object off the map", where))
                    continue
                coll = (grid[y * w + x] >> 10) & 3
                b = behavior(x, y)
                common = o["script"] in ("EventScript_CutTree", "EventScript_RockSmash", "EventScript_StrengthBoulder")
                swimmer = "WATER" in o["graphics_id"] or o["graphics_id"].endswith(("LAPRAS", "SEEL", "PSYDUCK"))
                if coll and not common:
                    self.issues.append(("object on an impassable tile", where + (f" (hidden by {o['flag']})" if hidden else "")))
                if ("WATER" in b or "OCEAN" in b or "POND" in b) and "SHALLOW" not in b and not swimmer and not common:
                    self.issues.append(("object on water", f"{where} [{b}]"))
                if (x, y) in warps:
                    self.issues.append(("object on a warp", where))
                spots[(x, y)] += 1
            for (x, y), n in spots.items():
                if n > 1:
                    who = [f"{o['script']}[{o['flag']}]" for o in mj["object_events"] if (o["x"], o["y"]) == (x, y)]
                    self.issues.append(("objects share a tile", f"{name} ({x},{y}): {', '.join(who)}"))
            if len(gfxs - {"OBJ_EVENT_GFX_ITEM_BALL", "OBJ_EVENT_GFX_CUTTABLE_TREE", "OBJ_EVENT_GFX_BREAKABLE_ROCK",
                           "OBJ_EVENT_GFX_PUSHABLE_BOULDER"}) > 8:
                self.issues.append(("more than 8 distinct NPC graphics (palette limit)", f"{name}: {len(gfxs)}"))
            for b in mj["bg_events"] or []:
                if b["type"] == "hidden_item":
                    if b["item"] not in self.items:
                        self.issues.append(("unknown constant", f"{name}: hidden item {b['item']}"))
                    if b["flag"] not in self.flags:
                        self.issues.append(("unknown constant", f"{name}: hidden item flag {b['flag']}"))
            for ev in (mj["object_events"] + (mj["bg_events"] or []) + (mj["coord_events"] or [])):
                s = ev.get("script")
                if s and s != "0x0" and s not in self.repo_labels:
                    self.issues.append(("script referenced but undefined", f"{name}: {s}"))
            self.check_scripts(name, (d / "scripts.inc").read_text())
        return self.issues

    def check_scripts(self, name, text):
        m = re.search(re.escape(BEGIN) + r"(.*?)" + re.escape(END), text, re.S)
        if not m:
            return
        cur, texts = None, {}
        for line in m.group(1).splitlines():
            lm = re.match(r"^(\w+)::?$", line)
            if lm:
                cur = lm.group(1)
                continue
            sm = re.match(r'^\t\.string "(.*)"$', line)
            if sm and cur:
                texts.setdefault(cur, []).append(sm.group(1))
                continue
            cm = re.match(r"^\t(\w+)\s*(.*)$", line)
            if not cm:
                continue
            args = [a.strip() for a in cm.group(2).split(",")] if cm.group(2) else []
            for a in args:
                if re.match(r"^(gText_|Common_|EventScript_|DittoJohto_)\w+$", a) or re.match(r"^\w+_(Text|Items)_\w+$", a):
                    if a not in self.repo_labels:
                        self.issues.append(("script referenced but undefined", f"{name}: {cm.group(1)} {a}"))
                elif a.startswith("ITEM_") and a not in self.items:
                    self.issues.append(("unknown constant", f"{name}: {a}"))
                elif a.startswith("FLAG_") and a not in self.flags:
                    self.issues.append(("unknown constant", f"{name}: {a}"))
        for label, parts in texts.items():
            for line in re.split(r"\\[nlp]", "".join(parts)):
                line = line.rstrip("$")
                px = self.imp.charmap.width(line)
                if px > TEXT_WIDTH:
                    self.issues.append(("text too wide", f"{name}: {label}: {px}px \"{line}\""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("crystal", type=Path)
    ap.add_argument("--check", action="store_true", help="after importing, check the Johto maps")
    ap.add_argument("--stats", action="store_true", help="list every stub")
    args = ap.parse_args()
    imp = Importer(args.crystal.resolve())
    imp.run()
    imp.report(args.stats)
    if args.check:
        issues = Checker(imp).run()
        kinds = Counter(k for k, _ in issues)
        print(f"check: {len(issues)} findings")
        for k, v in kinds.most_common():
            print(f"  {v:4} {k}")
        for k, v in issues:
            print(f"  [{k}] {v}")


if __name__ == "__main__":
    main()
