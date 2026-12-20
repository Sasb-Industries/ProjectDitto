#!/usr/bin/env python3
"""Put FireRed's people, signs and items onto the Kanto mainland maps.

Usage:
    python3 tools/ditto/import_frlg_events.py <pokefirered checkout>           # import
    python3 tools/ditto/import_frlg_events.py <pokefirered checkout> --check   # import, then check
    python3 tools/ditto/import_frlg_events.py <pokefirered checkout> --stats   # import, list every stub

import_frlg.py brought Kanto's layouts, warps and connections. This brings, for every
one of its 256 maps, FireRed's object events (people, item balls, cut trees, boulders)
and bg events (signs, hidden items), and translates FireRed's scripts by pattern:

  item balls          finditem, with a saved flag (FLAG_KANTO_ITEM_*)
  hidden items        bg hidden items, with a saved flag (FLAG_KANTO_HIDDEN_ITEM_*)
  signs and talkers   lock / faceplayer / msgbox / release, cries, player-gender lines
  trainers            trainerbattle_single / _double with TRAINER_KANTO_<FireRed name>;
                      the Vs. Seeker rematch branch is dropped
  conditionals        goto_if_set / goto_if_unset on a flag this game has or that is
                      allocated here (badges, FireRed story flags as FLAG_KANTO_*),
                      when every branch is itself translatable
  nurses, marts       this engine's nurse script and pokemart with FireRed's stock
  cut trees, boulders this engine's common scripts (FireRed's temporary flags kept)

Every other script (cutscenes, gifts, trades, gym leaders, rival, Rocket events,
legendaries, puzzles...) becomes a stub that says the first paragraph of its FireRed
text, marked "@ Project Ditto placeholder: needs hand script (<reason>; FireRed <label>)".
grep for that marker to find what still needs hand scripting. A trainer whose script is a
stub loses its trainer type, so it never spots the player. FireRed's coord triggers and
map scripts all depend on story vars this game lacks; they are not placed, but each map's
block lists them for whoever scripts that map.

Mystery Gift deliverymen and Mystery Gift men are left out (Mystery Gift was cut).
Hidden Game Corner coins are left out (FireRed hidden items with ITEM_NONE).

Generated and hand-made content
-------------------------------
Each map's scripts.inc gets one generated block between "@ BEGIN ditto:import_frlg_events"
and "@ END ditto:import_frlg_events". Re-running replaces the block and the generated
events in map.json, and keeps everything else:

  * An object, sign or trigger whose script label is defined in the map's scripts.inc
    OUTSIDE the block is hand-made and is kept as it is. Everything else in object_events
    and bg_events (including objects that use common scripts such as EventScript_CutTree,
    and hidden items with a FLAG_KANTO_HIDDEN_ITEM_* flag) is generated and is rewritten.
    To hand-place a cut tree or a hidden item, give it a hand-written script label or a
    flag of your own.
  * HAND_MERGES below lists hand-written placeholders that stand in for a FireRed NPC
    (gym leaders, HM givers). That NPC keeps FireRed's place in the object list, sprite
    and movement, but runs the hand-written script (and, where listed, stands where the
    placeholder must stand). Add an entry here when hand-scripting replaces a FireRed NPC.
  * Generated objects come first, in FireRed's order, so FireRed's local ids still hold
    (FireRed's local_id names are kept; mapjson turns them into LOCALID_* constants).
    Hand-made objects follow them.
  * If the map's <Map>_MapScripts table is defined outside the block, the block does not
    make one (and the importer warns if FireRed's map needed setrespawn). Otherwise the
    block holds the table; the trivial table import_frlg.py wrote is removed once.

Other generated files:
  include/constants/ditto_kanto_flags.h    FLAG_KANTO_* names (included from flags.h)
  tools/ditto/import_frlg_events.flags.json  the flag allocation; only ever appended to,
                                           so flag numbers never move
  data/scripts/ditto_kanto_events.inc      EventScript_DittoKantoResetMapFlags (called at
                                           new game: FireRed's initially hidden NPCs)
  src/data/heal_locations.json             the HEAL_LOCATION_KANTO_* entries
  include/constants/ditto_kanto_trainers_standin.h and the block marked
  ditto:import_frlg_events in data/event_scripts.s
                                           only while tools/ditto/frlg_trainer_map.py does
                                           not exist: temporary TRAINER_KANTO_* stand-ins
                                           (all TRAINER_GRUNT_UNUSED). Once the trainer data
                                           is merged, re-running deletes both.

Kanto (mainland and, later, the Sevii Islands) owns the first KANTO_FLAG_BUDGET flags of
the DITTO_FLAGS_START block; Johto's importer should allocate after them.
"""
import argparse
import importlib
import json
import re
import struct
import sys
from collections import Counter, OrderedDict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import import_frlg  # noqa: E402  (map selection and names)
from frlg_gfx_map import gfx as fr_gfx, movement as fr_movement  # noqa: E402

REPO = Path(__file__).resolve().parents[2]
BEGIN = "@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)"
END = "@ END ditto:import_frlg_events"
PLACEHOLDER = "@ Project Ditto placeholder:"
FLAG_MANIFEST = REPO / "tools/ditto/import_frlg_events.flags.json"
FLAG_HEADER = REPO / "include/constants/ditto_kanto_flags.h"
COMMON_INC = REPO / "data/scripts/ditto_kanto_events.inc"
STANDIN_HEADER = REPO / "include/constants/ditto_kanto_trainers_standin.h"
HEAL_JSON = REPO / "src/data/heal_locations.json"
KANTO_FLAG_BUDGET = 1024
STANDIN_TRAINER = "TRAINER_GRUNT_UNUSED"
# FireRed's {RIVAL} is the Kanto rival, whom the player names. This engine's {RIVAL} is the
# Hoenn rival, so it becomes {KANTO_RIVAL} (the saved name); on a tree without that
# placeholder in charmap.txt it falls back to the default name.
KANTO_RIVAL = "{KANTO_RIVAL}"
RIVAL_FALLBACK = "BLUE"
TEXT_WIDTH = 208  # pixels of text on one line of the field message box

# Hand-written placeholders that stand in for a FireRed NPC:
# map -> {FireRed script label: (hand-written script label, (x, y) to stand at or None for FireRed's spot)}
HAND_MERGES = {
    "PewterCity_Gym": {"PewterCity_Gym_EventScript_Brock": ("PewterCity_Gym_EventScript_Brock", None)},
    "CeruleanCity_Gym": {"CeruleanCity_Gym_EventScript_Misty": ("CeruleanCity_Gym_EventScript_Misty", None)},
    "VermilionCity_Gym": {"VermilionCity_Gym_EventScript_LtSurge": ("VermilionCity_Gym_EventScript_LtSurge", None)},
    "CeladonCity_Gym": {"CeladonCity_Gym_EventScript_Erika": ("CeladonCity_Gym_EventScript_Erika", None)},
    "FuchsiaCity_Gym": {"FuchsiaCity_Gym_EventScript_Koga": ("FuchsiaCity_Gym_EventScript_Koga", None)},
    "SaffronCity_Gym": {"SaffronCity_Gym_EventScript_Sabrina": ("SaffronCity_Gym_EventScript_Sabrina", None)},
    # (area 7: the quiz doors are scripted, so Blaine stands at FireRed's (5, 4) again)
    "CinnabarIsland_Gym": {"CinnabarIsland_Gym_EventScript_Blaine": ("CinnabarIsland_Gym_EventScript_Blaine", None)},
    "ViridianCity_Gym": {"ViridianCity_Gym_EventScript_Giovanni": ("ViridianCity_Gym_EventScript_Giovanni", None)},
    "Route16_House": {"Route16_House_EventScript_Woman": ("Route16_House_EventScript_FlyWoman", None)},
    "Route2_EastBuilding": {"Route2_EastBuilding_EventScript_Aide": ("Route2_EastBuilding_EventScript_FlashAide", None)},
    "FuchsiaCity_WardensHouse": {"FuchsiaCity_WardensHouse_EventScript_Warden": ("FuchsiaCity_WardensHouse_EventScript_Warden", None)},
    "CinnabarIsland_PokemonLab_Entrance": {
        "CinnabarIsland_PokemonLab_Entrance_EventScript_Scientist": ("CinnabarIsland_PokemonLab_Entrance_EventScript_WaterfallScientist", None)},
}

# Area 3 (Vermilion, S.S. Anne, Route 11): the NPCs whose FireRed script is replaced by a hand-written
# one (same label). A third element True keeps FireRed's trainer type and sight range.
HAND_MERGES.setdefault("VermilionCity_Gym", {})["VermilionCity_Gym_EventScript_Tucker"] = (
    "VermilionCity_Gym_EventScript_Tucker", None, True)
for _map, _labels in {
    "VermilionCity": ["OldMan1", "FerrySailor", "OaksAide"],
    "VermilionCity_PokemonFanClub": ["Chairman", "Woman", "FatMan"],
    "VermilionCity_House1": ["FishingGuru"],
    "Route11_EastEntrance_2F": ["Aide"],
    "SSAnne_CaptainsOffice": ["Captain"],
    "SSAnne_Kitchen": ["Chef4"],
    "SSAnne_1F_Room6": ["Woman"],
}.items():
    for _l in _labels:
        HAND_MERGES.setdefault(_map, {})[f"{_map}_EventScript_{_l}"] = (f"{_map}_EventScript_{_l}", None)

# Signs (bg events) whose script is hand-written under FireRed's own label: the Vermilion Gym trash cans.
HAND_BG = {"VermilionCity_Gym": {f"VermilionCity_Gym_EventScript_TrashCan{i}" for i in range(1, 16)}}

# Merged NPCs that keep FireRed's hide flag (the aide who appears after Lt. Surge).
MERGE_KEEP_FLAG = {("VermilionCity", "VermilionCity_EventScript_OaksAide")}

# Area 2 (Route 3 to Misty and Bill): hand scripts that replace FireRed NPCs, same name as FireRed's.
MERGE_KEEPS_HIDE_FLAG = set()  # maps whose merged NPCs keep FireRed's hide flag (the older merges have none)


def _same(map_name, *labels):
    MERGE_KEEPS_HIDE_FLAG.add(map_name)
    HAND_MERGES.setdefault(map_name, {}).update({l: (l, None) for l in labels})


_same("Route4_PokemonCenter_1F", "Route4_PokemonCenter_1F_EventScript_MagikarpSalesman")
_same("CeruleanCity", "CeruleanCity_EventScript_Policeman", "CeruleanCity_EventScript_Grunt",
      "CeruleanCity_EventScript_Slowbro", "CeruleanCity_EventScript_Lass", "CeruleanCity_EventScript_Woman")
_same("CeruleanCity_BikeShop", "CeruleanCity_BikeShop_EventScript_Clerk")
_same("Route25_SeaCottage", "Route25_SeaCottage_EventScript_Bill")
_same("Route24", "Route24_EventScript_Rocket")
_same("MtMoon_B2F", "MtMoon_B2F_EventScript_Miguel", "MtMoon_B2F_EventScript_DomeFossil", "MtMoon_B2F_EventScript_HelixFossil")

# Objects whose sprite FireRed sets from a var in a map script; the sprite they show here.
VAR_GFX_DEFAULTS = {
    # The fossil POKéMON statue in the pond: Kabuto until the Dome Fossil is taken, then Omanyte.
    ("FuchsiaCity", "OBJ_EVENT_GFX_VAR_0"): "OBJ_EVENT_GFX_KANTO_KABUTO",
    # The old man north of town: lying across the road until Oak's Parcel is delivered, then
    # standing (FireRed moves him too). Here he stands at FireRed's spot, out of the way.
    # The old man north of town: lying across the road until Oak's Parcel is delivered, then
    # standing (FireRed moves him too). The hand-written map script sets VAR_OBJ_GFX_ID_0
    # and his place, as FireRed's does, so he keeps the var sprite.
    ("ViridianCity", "OBJ_EVENT_GFX_VAR_0"): "OBJ_EVENT_GFX_VAR_0",
}

# FireRed objects moved because a Project Ditto change to the map put something else on
# their tile: map -> {FireRed script label: (x, y)}.
OBJECT_MOVES = {
    # The Rock Climb gate (tools/ditto/map_overrides.py) lands climbers on (13, 61) and
    # (14, 61), where FireRed's VOLCANOBADGE guard stood; he steps aside onto the same row.
    "Route23": {"Route23_EventScript_VolcanoBadgeGuard": (12, 61)},
}

# FireRed flags with an equivalent here (anything else used in a conditional is allocated as FLAG_KANTO_*).
FLAG_EQUIV = {
    **{f"FLAG_BADGE0{n}_GET": f"FLAG_BADGE_KANTO_{n}_GET" for n in range(1, 9)},
    "FLAG_SYS_POKEDEX_GET": "FLAG_SYS_POKEDEX_GET",
    "FLAG_SYS_POKEMON_GET": "FLAG_SYS_POKEMON_GET",
    "FLAG_SYS_GAME_CLEAR": "FLAG_DITTO_INDIGO_CLEARED",
    # The gym leaders here hand over their badge when beaten.
    **{f"FLAG_DEFEATED_{leader}": f"FLAG_BADGE_KANTO_{n}_GET" for n, leader in enumerate(
        ["BROCK", "MISTY", "LT_SURGE", "ERIKA", "KOGA", "SABRINA", "BLAINE", "LEADER_GIOVANNI"], 1)},
}
# FireRed flags that must never become Kanto story flags (their scripts are stubbed instead).
FLAG_NEVER = re.compile(r"FLAG_(SYS_|TEMP_|HIDDEN_ITEM|DEFEATED_|WORLD_MAP|VISITED_|BADGE)")

SAME = {"lock", "faceplayer", "release", "end", "lockall", "releaseall", "closemessage", "waitmessage",
        "waitbuttonpress", "return", "waitse", "waitmoncry", "checkplayergender"}
DROPPED = {"textcolor", "famechecker", "goto_if_questlog", "call_if_questlog"}
# FireRed specials with nothing to do here (quest log, help system, message walk-away, Pokedex "seen").
DROPPED_SPECIALS = {"QuestLog_CutRecording", "DisableMsgBoxWalkaway", "SetSeenMon", "Script_SetHelpContext"}
MSGBOX_TYPES = {"MSGBOX_NPC", "MSGBOX_SIGN", "MSGBOX_DEFAULT", "MSGBOX_YESNO", "MSGBOX_AUTOCLOSE"}
TERMINATORS = {"end", "return", "goto"}
COMMON_OBJECT_SCRIPTS = {"EventScript_CutTree", "EventScript_StrengthBoulder", "EventScript_RockSmash"}

# Why a script is a stub: the first command found (in this order) names the reason.
SPECIAL_REASONS = {
    "GetRandomSlotMachineId": "Game Corner slots", "SetVermilionTrashCans": "Vermilion Gym trash cans",
    "ChooseMonForMoveTutor": "move tutor", "DrawWholeMapView": "changes the map", "CloseLink": "link or Union Room",
    "Script_BufferFanClubTrainerName": "Fan Club", "DrawElevatorCurrentFloorWindow": "elevator",
    "OpenMuseumFossilPic": "museum fossil", "GetPokedexCount": "Pokedex count", "HealPlayerParty": "heals the party",
}
STUB_REASONS = [
    ("trywondercardscript", "Mystery Gift"),
    ("givemon", "gift POKéMON"), ("giveegg", "gift egg"),
    ("setwildbattle", "static encounter"),
    ("special:StartInGameTrade|special:CreateInGameTradePokemon|special:GetInGameTradeSpeciesInfo", "in-game trade"),
    ("trainerbattle_single:4|trainerbattle_no_intro|trainerbattle_earlyrival|trainerbattle_rematch|dotrainerbattle",
     "trainer battle with a scripted outcome"),
    ("pokemartdecoration|pokemart", "shop"),
    ("showcoinsbox|addcoins|removecoins|checkcoins", "Game Corner coins"),
    ("special:ChangePokemonNickname|special:ChoosePartyMon|special:BufferMoveDeleterNicknameAndMove", "party menu service"),
    ("special:", "FireRed special"), ("specialvar", "FireRed special"),
    ("giveitem|giveitem_msg|checkitemspace|additem|removeitem|checkitem", "gives or checks items"),
    ("applymovement|removeobject|addobject|setobjectxyperm|moveobjectoffscreen", "cutscene"),
    ("setflag|clearflag|setvar|addvar|copyvar", "sets story state"),
    ("goto_if_set|goto_if_unset|call_if_set|call_if_unset", "depends on a story flag"),
    ("goto_if_eq|goto_if_ne|goto_if_lt|goto_if_ge|goto_if_le|goto_if_gt|call_if_eq|call_if_ne|switch", "depends on story state"),
    ("multichoice|yesnobox|msgbox:MSGBOX_YESNO", "asks a question"),
    ("random", "random lines"),
    ("setmetatile|special:DrawWholeMapView", "changes the map"),
    ("playbgm|playfanfare|fadescreen|showmonpic|showmoneybox", "presentation"),
]


# ------------------------------------------------------------------ helpers

def replace_block(text, body):
    block = f"{BEGIN}\n{body.rstrip()}\n{END}\n"
    if BEGIN in text:
        return re.sub(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n?", lambda _: block, text, flags=re.S)
    return text.rstrip("\n") + "\n\n" + block


def strip_block(text):
    return re.sub(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n?", "", text, flags=re.S)


def defined_labels(text):
    return set(re.findall(r"^([A-Za-z_]\w*)::?", text, re.M))


def c_names(path, pattern=r"\b([A-Z][A-Z0-9_]+)\b"):
    """Every #define name and enum entry in a header."""
    text = (REPO / path).read_text()
    names = set(re.findall(r"^\s*#define\s+([A-Z_][A-Z0-9_]*)", text, re.M))
    for body in re.findall(r"enum\s*\w*\s*\{(.*?)\}", text, re.S):
        names |= set(re.findall(r"^\s*([A-Z_][A-Z0-9_]*)\s*(?:=[^,]*)?,?", body, re.M))
    return names


# ------------------------------------------------------------- FireRed asm

class Label:
    def __init__(self, name, path):
        self.name, self.path = name, path
        self.cmds = []      # (cmd, [args])
        self.strings = []   # .string contents, as written
        self.data = []      # .2byte values
        self.next = None    # the label that follows in the same file (fallthrough)


class FireRedAsm:
    def __init__(self, frlg):
        self.labels = {}
        files = sorted((frlg / "data").rglob("*.inc")) + [frlg / "data/event_scripts.s"]
        for path in files:
            prev = None
            for raw in path.read_text(encoding="utf-8").splitlines():
                m = re.match(r"^([A-Za-z_]\w*)::?\s*(@.*)?$", raw)
                if m:
                    lab = Label(m.group(1), path)
                    if m.group(1) not in self.labels:
                        self.labels[m.group(1)] = lab
                    if prev is not None:
                        prev.next = m.group(1)
                    prev = lab
                    continue
                if prev is None:
                    continue
                s = raw.strip()
                sm = re.match(r'^\.string\s+"(.*)"\s*$', s)
                if sm:
                    prev.strings.append(sm.group(1))
                    continue
                s = s.split("@")[0].strip()
                if not s:
                    continue
                if s.startswith(".2byte"):
                    prev.data.append(s.split(None, 1)[1].strip())
                    continue
                if s.startswith("."):
                    continue
                parts = s.split(None, 1)
                args = [a.strip() for a in parts[1].split(",")] if len(parts) > 1 else []
                prev.cmds.append((parts[0], args))

    def text(self, name):
        lab = self.labels.get(name)
        return lab.strings if lab and lab.strings else None


# ------------------------------------------------------------------ charmaps

class Charmap:
    def __init__(self):
        self.chars, self.names = set(), set()
        for line in (REPO / "charmap.txt").read_text(encoding="utf-8").splitlines():
            line = line.split("@")[0]
            m = re.match(r"\s*'((?:[^'\\]|\\.)+)'\s*=\s*([0-9A-F ]+)", line)
            if m:
                key = m.group(1)
                self.chars.add(key[1:] if key.startswith("\\") and len(key) == 2 else key)
                continue
            m = re.match(r"\s*([A-Z_][A-Z0-9_]*)\s*=", line)
            if m:
                self.names.add(m.group(1))
        # widths: charmap byte -> pixels in the normal font
        codes = {}
        for line in (REPO / "charmap.txt").read_text(encoding="utf-8").splitlines():
            m = re.match(r"\s*'((?:[^'\\]|\\.)+)'\s*=\s*([0-9A-F]{2})\s*$", line.split("@")[0])
            if m:
                key = m.group(1)
                key = key[1:] if key.startswith("\\") and len(key) == 2 else key
                codes.setdefault(key, int(m.group(2), 16))
        fonts = (REPO / "src/fonts.c").read_text()
        table = re.search(r"gFontNormalLatinGlyphWidths\[\]\s*=\s*\{(.*?)\}", fonts, re.S).group(1)
        widths = [int(v) for v in re.findall(r"\d+", table)]
        self.widths = {ch: widths[c] for ch, c in codes.items() if c < len(widths)}

    def width(self, line):
        line = line.replace("{PLAYER}", "WWWWWWW")  # 7 letters, the longest name
        line = line.replace("{KANTO_RIVAL}", "WWWWWWW")
        line = re.sub(r"\{STR_VAR_\d\}", "WWWWWWWWWW", line)
        line = re.sub(r"\{[^}]*\}", "", line)
        return sum(self.widths.get(ch, 6) for ch in line)


STRIP_CODES = re.compile(r"\{(?:COLOR|SHADOW|COLOR_HIGHLIGHT_SHADOW) [A-Z_]+\}|\{FONT_[A-Z_0-9]+\}|"
                         r"\{PLAY_BGM(?: [A-Z_0-9]+)?\}|\{(?:MUS|SE)_[A-Z0-9_]+\}|\{PAUSE_MUSIC\}|\{RESUME_MUSIC\}")


def convert_string(s, charmap, problems):
    s = STRIP_CODES.sub("", s)
    s = s.replace("{RIVAL}", KANTO_RIVAL if "KANTO_RIVAL" in charmap.names else RIVAL_FALLBACK).replace("{LEFT_PAREN}", "(").replace("{RIGHT_PAREN}", ")")
    s = s.replace("‥", "..")

    def code(m):
        name = m.group(1).split()[0]
        if name in charmap.names:
            return m.group(0)
        problems[f"text code {{{name}}} (stripped)"] += 1
        return ""
    s = re.sub(r"\{([^}]*)\}", code, s)
    plain = re.sub(r"\{[^}]*\}|\\.", "", s)
    for ch in plain:
        if ch not in charmap.chars:
            problems[f"character {ch!r}"] += 1
    return s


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
            "comment": "Kanto flag allocation (import_frlg_events.py). Append only: a flag's number is "
                       "DITTO_FLAGS_START + its index, and must never move.",
            "flags": self.order}, indent=1) + "\n")
        lines = [
            "#ifndef GUARD_CONSTANTS_DITTO_KANTO_FLAGS_H",
            "#define GUARD_CONSTANTS_DITTO_KANTO_FLAGS_H",
            "",
            "// Generated by tools/ditto/import_frlg_events.py from its allocation file",
            "// tools/ditto/import_frlg_events.flags.json; do not edit by hand.",
            "// Saved flags for Kanto's item balls, hidden items, hidden NPCs and story state.",
            f"// Kanto (mainland and the Sevii Islands) owns the first {KANTO_FLAG_BUDGET} flags from DITTO_FLAGS_START.",
            "",
            "#define DITTO_KANTO_FLAGS_START DITTO_FLAGS_START",
            f"#define DITTO_KANTO_FLAGS_BUDGET {KANTO_FLAG_BUDGET}",
            f"#define DITTO_KANTO_FLAGS_USED {len(self.order)}",
            "",
        ]
        width = max([len(n) for n in self.order] + [10])
        for i, name in enumerate(self.order):
            lines.append(f"#define {name:<{width}} (DITTO_KANTO_FLAGS_START + {i})")
        lines += ["", "#if DITTO_KANTO_FLAGS_USED > DITTO_KANTO_FLAGS_BUDGET",
                  '#error "Kanto uses more flags than it has room for"', "#endif", "",
                  "#endif // GUARD_CONSTANTS_DITTO_KANTO_FLAGS_H", ""]
        FLAG_HEADER.write_text("\n".join(lines))


# ----------------------------------------------------------------- trainers

def load_trainer_map():
    """FireRed trainer id -> ours, from tools/ditto/frlg_trainer_map.py if the trainer
    data is merged; None if not."""
    if not (REPO / "tools/ditto/frlg_trainer_map.py").exists():
        return None
    mod = importlib.import_module("frlg_trainer_map")
    if isinstance(getattr(mod, "FRLG_TRAINERS", None), dict):
        return mod.FRLG_TRAINERS
    for value in vars(mod).values():
        if isinstance(value, dict) and value and all(isinstance(k, str) and k.startswith("TRAINER_") for k in value):
            vals = [v for v in value.values() if isinstance(v, str)]
            if vals and all(v.startswith("TRAINER_") for v in vals):
                return value
    raise SystemExit("tools/ditto/frlg_trainer_map.py has no FireRed -> Ditto trainer dict")


def kanto_trainer(fr_id):
    return "TRAINER_KANTO_" + fr_id[len("TRAINER_"):]


# ----------------------------------------------------------------- importer

class Importer:
    def __init__(self, frlg):
        self.frlg = frlg
        self.asm = FireRedAsm(frlg)
        self.charmap = Charmap()
        self.flags = FlagAllocator()
        self.problems = Counter()
        self.stats = Counter()
        self.stubs = []         # (map, label, reason, first text)
        self.notes = []
        self.items = c_names("include/constants/items.h")
        self.species = c_names("include/constants/species.h")
        self.flag_names = c_names("include/constants/flags.h")
        self.trainer_map = load_trainer_map()
        self.trainers_used = set()
        self.dropped_items = Counter()

        _, self.fr_maps, self.map_name, self.map_id = import_frlg.choose_maps(frlg)
        self.fr_names = {m["name"]: mid for mid, m in self.fr_maps.items()}  # FireRed name -> FireRed map id
        all_fr = json.loads((frlg / "data/maps/map_groups.json").read_text())
        self.all_fr_names = sorted({n for k, v in all_fr.items() if k.startswith("gMapGroup_") for n in v},
                                   key=len, reverse=True)
        # Labels defined anywhere in this repo outside our blocks: generated labels must not clash.
        self.hand_labels = set()
        for path in list((REPO / "data").rglob("*.inc")) + list((REPO / "data").rglob("*.s")):
            if path == COMMON_INC:
                continue
            self.hand_labels |= defined_labels(strip_block(path.read_text(encoding="utf-8")))
        # Local id names used by maps that are not ours.
        ours = set(self.map_name.values())
        self.other_local_ids = set()
        for mj in (REPO / "data/maps").glob("*/map.json"):
            if mj.parent.name in ours:
                continue
            for o in json.loads(mj.read_text()).get("object_events") or []:
                if "local_id" in o:
                    self.other_local_ids.add(o["local_id"])
        self.emitted = OrderedDict()   # our label -> (owner map, kind, lines)
        self.label_owner = {}
        self.heal = self.heal_locations()

    # ---------------------------------------------------------------- names

    def our_map_of_fr_name(self, fr_name):
        mid = self.fr_names.get(fr_name)
        return self.map_name[mid] if mid else None

    def rename(self, label, current_map, avoid_hand=True):
        """Our name for a FireRed label, and the map whose block should hold it. With
        avoid_hand, a name already defined by hand gets "_FR" so generated labels never clash."""
        for n in self.all_fr_names:
            if label.startswith(n + "_"):
                ours = self.our_map_of_fr_name(n)
                if ours:
                    new, owner = ours + label[len(n):], ours
                    break
                new, owner = f"{current_map}_{label}", current_map
                break
        else:
            new, owner = f"{current_map}_{label}", current_map
        if avoid_hand and new in self.hand_labels:
            new += "_FR"
        return new, owner

    def emit(self, our_label, owner, kind, lines):
        if our_label not in self.emitted:
            self.emitted[our_label] = (owner, kind, lines)

    # ---------------------------------------------------------------- flags

    def story_flag(self, fr_flag):
        """Our flag for a FireRed flag tested in a conditional, or None."""
        if fr_flag in FLAG_EQUIV:
            return FLAG_EQUIV[fr_flag]
        if FLAG_NEVER.match(fr_flag) or not fr_flag.startswith("FLAG_"):
            return None
        if fr_flag.startswith("FLAG_HIDE_"):
            return self.flags.get("FLAG_KANTO_HIDE_" + fr_flag[len("FLAG_HIDE_"):])
        return self.flags.get("FLAG_KANTO_" + fr_flag[len("FLAG_"):])

    def object_flag(self, fr_flag, item_ball):
        if fr_flag in ("0", 0, None):
            return "0"
        if fr_flag.startswith("FLAG_TEMP_"):
            if fr_flag not in self.flag_names:
                self.problems[f"unknown temp flag {fr_flag}"] += 1
                return "0"
            return fr_flag
        if fr_flag.startswith("FLAG_HIDE_"):
            rest = fr_flag[len("FLAG_HIDE_"):]
            return self.flags.get(("FLAG_KANTO_ITEM_" if item_ball else "FLAG_KANTO_HIDE_") + rest)
        return self.flags.get("FLAG_KANTO_" + fr_flag[len("FLAG_"):])

    # ---------------------------------------------------------------- text

    def text_label(self, fr_label, current_map, override_strings=None):
        strings = override_strings or self.asm.text(fr_label)
        if strings is None:
            return None
        ours, owner = self.rename(fr_label, current_map)
        if override_strings is not None:
            ours = ours + "_Placeholder"
        if ours not in self.emitted:
            lines = [f'\t.string "{convert_string(s, self.charmap, self.problems)}"' for s in strings]
            self.emit(ours, owner, "text", lines)
        return ours

    def first_paragraph(self, fr_label):
        strings = self.asm.text(fr_label)
        out = []
        for s in strings:
            s = re.sub(r"\{STR_VAR_\d\}", "…", s)
            if "\\p" in s:
                out.append(s.split("\\p")[0] + "$")
                break
            out.append(s)
        return out

    # ---------------------------------------------------------------- scripts

    def closure_cmds(self, root):
        """Every (cmd, args) reachable from a label through jumps (for stub reasons)."""
        seen, queue, out = set(), [root], []
        while queue:
            name = queue.pop(0)
            if name in seen or name not in self.asm.labels:
                continue
            seen.add(name)
            lab = self.asm.labels[name]
            out += lab.cmds
            for cmd, args in lab.cmds:
                for a in args:
                    if a in self.asm.labels and self.asm.labels[a].cmds and a not in seen:
                        queue.append(a)
            if lab.cmds and lab.cmds[-1][0] not in TERMINATORS and lab.next:
                queue.append(lab.next)
        return out

    def stub_reason(self, cmds):
        for pattern, reason in STUB_REASONS:
            for alt in pattern.split("|"):
                name, _, arg = alt.partition(":")
                for cmd, args in cmds:
                    if cmd != name:
                        continue
                    if not arg or (arg.isdigit() and len(args) >= int(arg)) or (args and arg in args):
                        if cmd == "special" and args and args[0] in DROPPED_SPECIALS:
                            continue
                        what = args[-1] if cmd in ("special", "specialvar") and args else ""
                        if what in SPECIAL_REASONS:
                            return f"{SPECIAL_REASONS[what]}: {cmd} {what}"
                        return f"{reason}: {cmd}" + (f" {what}" if what else "")
        return "unported commands: " + ", ".join(sorted({c for c, _ in cmds} - SAME - DROPPED))[:60]

    def translate(self, root, current_map):
        """Translate a FireRed script and everything it jumps to. Returns (our label, None)
        on success or (None, reason)."""
        todo, done, bodies = [root], set(), {}
        while todo:
            name = todo.pop(0)
            if name in done:
                continue
            done.add(name)
            lab = self.asm.labels.get(name)
            if lab is None or not lab.cmds:
                return None, f"missing script {name}"
            out, skip_rematch = [], False
            for cmd, args in lab.cmds:
                if cmd in DROPPED or (cmd == "special" and args and args[0] in DROPPED_SPECIALS):
                    continue
                if skip_rematch and cmd == "goto_if_eq" and args[:2] == ["VAR_RESULT", "TRUE"]:
                    skip_rematch = False
                    continue
                if cmd == "specialvar" and args == ["VAR_RESULT", "ShouldTryRematchBattle"]:
                    skip_rematch = True
                    continue
                if cmd in SAME:
                    out.append(f"\t{cmd}" + (" " + ", ".join(args) if args else ""))
                elif cmd in ("msgbox", "message"):
                    if len(args) > 1 and args[1] not in MSGBOX_TYPES:
                        return None, f"msgbox type {args[1]}"
                    if self.asm.text(args[0]) is None:
                        return None, f"text {args[0]} not found"
                    if any("STR_VAR" in s for s in self.asm.text(args[0])):
                        return None, "text with buffered strings"
                    out.append(("text", cmd, args))
                elif cmd in ("goto", "call"):
                    if args[0] not in self.asm.labels:
                        return None, f"jumps to {args[0]}"
                    todo.append(args[0])
                    out.append(("jump", cmd, [], args[0]))
                elif cmd in ("goto_if_set", "goto_if_unset", "call_if_set", "call_if_unset"):
                    flag = self.story_flag(args[0])
                    if flag is None:
                        return None, f"depends on {args[0]}"
                    todo.append(args[1])
                    out.append(("jump", cmd, [flag], args[1]))
                elif cmd == "goto_if_eq" and len(args) == 3 and args[0] == "VAR_RESULT" and args[1] in ("MALE", "FEMALE"):
                    todo.append(args[2])
                    out.append(("jump", cmd, args[:2], args[2]))
                elif cmd in ("trainerbattle_single", "trainerbattle_double"):
                    if len(args) != (3 if cmd == "trainerbattle_single" else 4):
                        return None, f"trainer battle with a scripted outcome: {cmd}"
                    ours = self.trainer_const(args[0])
                    if ours is None:
                        return None, f"trainer {args[0]} has no data"
                    for t in args[1:]:
                        if self.asm.text(t) is None:
                            return None, f"text {t} not found"
                    out.append(("trainer", cmd, [ours], args[1:]))
                elif cmd == "finditem":
                    if args[0] not in self.items:
                        self.dropped_items[args[0]] += 1
                        return None, f"item {args[0]} does not exist here"
                    out.append("\tfinditem " + ", ".join(args))
                elif cmd == "setvar" and len(args) == 2 and args[0] == "VAR_0x8004" and args[1].startswith("SPECIES_"):
                    continue  # the argument of FireRed's SetSeenMon special, which is dropped
                elif cmd == "showmonpic" and len(args) == 3 and args[0] in self.species:
                    out.append("\tshowmonpic " + ", ".join(args))
                elif cmd == "hidemonpic":
                    out.append("\thidemonpic")
                elif cmd == "playmoncry":
                    if args[0] not in self.species:
                        return None, f"species {args[0]}"
                    out.append("\tplaymoncry " + ", ".join(args))
                else:
                    return None, None  # not a pattern we translate; the caller picks the reason
            if lab.cmds[-1][0] not in TERMINATORS:
                if not lab.next:
                    return None, "falls off the end of its file"
                todo.append(lab.next)
                out.append(("jump", "goto", [], lab.next))
            bodies[name] = out
        # Everything translated: emit.
        for name, out in bodies.items():
            ours, owner = self.rename(name, current_map)
            lines = []
            for item in out:
                if isinstance(item, str):
                    lines.append(item)
                elif item[0] == "text":
                    _, cmd, args = item
                    t = self.text_label(args[0], current_map)
                    lines.append(f"\t{cmd} {t}" + (f", {args[1]}" if len(args) > 1 else ""))
                elif item[0] == "jump":
                    _, cmd, pre, target = item
                    lines.append(f"\t{cmd} " + ", ".join(pre + [self.rename(target, current_map)[0]]))
                elif item[0] == "trainer":
                    _, cmd, pre, texts = item
                    lines.append(f"\t{cmd} " + ", ".join(pre + [self.text_label(t, current_map) for t in texts]))
            self.emit(ours, owner, "script", lines)
        return self.rename(root, current_map)[0], None

    def trainer_const(self, fr_id):
        if self.trainer_map is not None:
            ours = self.trainer_map.get(fr_id)
            if ours is None:
                return None
        else:
            ours = kanto_trainer(fr_id)
        self.trainers_used.add(ours)
        return ours

    def stub(self, fr_label, current_map, kind, reason):
        ours, owner = self.rename(fr_label, current_map)
        if ours in self.emitted:
            return ours
        cmds = self.closure_cmds(fr_label)
        if reason is None:
            reason = self.stub_reason(cmds)
        text = None
        for cmd, args in cmds:
            if cmd in ("msgbox", "message") and args and self.asm.text(args[0]):
                text = args[0]
                break
            if cmd.startswith("trainerbattle") and len(args) > 1 and self.asm.text(args[1] if cmd != "trainerbattle_no_intro" else ""):
                text = args[1]
                break
        lines = [f"{PLACEHOLDER} needs hand script ({reason}; FireRed {fr_label})"]
        if text:
            t = self.text_label(text, current_map, override_strings=self.first_paragraph(text))
            lines.append(f"\tmsgbox {t}, {'MSGBOX_SIGN' if kind == 'bg' else 'MSGBOX_NPC'}")
        lines.append("\tend")
        self.emit(ours, owner, "stub", lines)
        preview = " ".join(self.asm.text(text))[:70] if text else ""
        self.stubs.append((current_map, ours, reason, fr_label, preview))
        return ours

    # ---------------------------------------------------------- special scripts

    def nurse_script(self, fr_label, current_map, local_id):
        ours, owner = self.rename(fr_label, current_map)
        self.emit(ours, owner, "script", [
            f"\tsetvar VAR_0x800B, {local_id}",
            "\tcall Common_EventScript_PkmnCenterNurse",
            "\twaitmessage",
            "\twaitbuttonpress",
            "\trelease",
            "\tend"])
        return ours

    def mart_script(self, fr_label, current_map, list_label):
        ours, owner = self.rename(fr_label, current_map)
        items_label = self.rename(list_label, current_map)[0]
        items, dropped = [], []
        for v in self.asm.labels[list_label].data:
            if v == "ITEM_NONE":
                break
            (items if v in self.items else dropped).append(v)
        for d in dropped:
            self.dropped_items[d] += 1
        lines = ["\tlock", "\tfaceplayer", "\tmessage gText_HowMayIServeYou", "\twaitmessage",
                 f"\tpokemart {items_label}", "\tmsgbox gText_PleaseComeAgain, MSGBOX_DEFAULT", "\trelease", "\tend"]
        if dropped:
            lines.insert(0, f"@ FireRed's stock also had {', '.join(dropped)}, which this game does not have.")
        self.emit(ours, owner, "script", lines)
        self.emit(items_label, owner, "data", ["\t.align 2"] + [f"\t.2byte {i}" for i in items] + ["\tpokemartlistend"])
        return ours

    # ------------------------------------------------------------- heal locations

    def heal_locations(self):
        fr = json.loads((self.frlg / "src/data/heal_locations.json").read_text())["heal_locations"]
        out = {}
        for h in fr:
            rm = h.get("respawn_map", "")
            m_fr = h["map"]
            if not rm.endswith("POKEMON_CENTER_1F") or rm not in self.fr_maps or m_fr not in self.fr_maps:
                continue
            ours = "HEAL_LOCATION_KANTO_" + h["id"][len("HEAL_LOCATION_"):]
            out[h["id"]] = {"id": ours, "map": self.map_id[m_fr], "x": h["x"], "y": h["y"]}
        return out

    def write_heal_locations(self):
        data = json.loads(HEAL_JSON.read_text())
        kept = [h for h in data["heal_locations"] if not h["id"].startswith("HEAL_LOCATION_KANTO_")]
        data["heal_locations"] = kept + list(self.heal.values())
        HEAL_JSON.write_text(json.dumps(data, indent=2) + "\n")

    # ----------------------------------------------------------------- one map

    def map_scripts(self, fr_map):
        """FireRed's map script table: [(type, label)]."""
        lab = self.asm.labels.get(fr_map["name"] + "_MapScripts")
        out = []
        if lab:
            for cmd, args in lab.cmds:
                if cmd == "map_script" and len(args) == 2:
                    out.append((args[0], args[1]))
        return out

    def do_map(self, fr_id):
        fr = self.fr_maps[fr_id]
        name = self.map_name[fr_id]
        d = REPO / "data/maps" / name
        mj = json.loads((d / "map.json").read_text())
        scripts_path = d / "scripts.inc"
        scripts_text = scripts_path.read_text()
        outside = strip_block(scripts_text)
        hand = defined_labels(outside)
        merges = HAND_MERGES.get(name, {})
        merge_targets = {v[0] for v in merges.values()}
        header = [f"@ FireRed's events for {fr['name']}, translated by tools/ditto/import_frlg_events.py."]

        # objects
        objects = []
        auto_merged = set()
        for i, o in enumerate(fr["object_events"]):
            if o.get("type", "object") == "clone":
                self.stats["clone objects skipped (the engine has no clones)"] += 1
                continue
            if o.get("type", "object") != "object":
                self.problems[f"{name}: {o.get('type')} event skipped"] += 1
                continue
            script = o["script"]
            flag = o.get("flag", "0")
            if str(flag).startswith("FLAG_HIDE_MG_DELIVERYMAN") or script in ("CableClub_EventScript_MysteryGiftMan",):
                self.stats["dropped (Mystery Gift)"] += 1
                continue
            try:
                g = VAR_GFX_DEFAULTS.get((name, o["graphics_id"])) or fr_gfx(o["graphics_id"])
                if "_VAR_" in g and (name, o["graphics_id"]) not in VAR_GFX_DEFAULTS:
                    self.problems[f"{name}: object with a var sprite ({g}) needs a default in VAR_GFX_DEFAULTS"] += 1
            except KeyError:
                self.problems[f"{name}: graphics {o['graphics_id']} not ported"] += 1
                continue
            obj = OrderedDict()
            if "local_id" in o:
                lid = o["local_id"]
                obj["local_id"] = lid if lid not in self.other_local_ids else "LOCALID_KANTO_" + lid[len("LOCALID_"):]
            obj.update({
                "graphics_id": g, "x": o["x"], "y": o["y"], "elevation": o["elevation"],
                "movement_type": fr_movement(o["movement_type"]),
                "movement_range_x": o["movement_range_x"], "movement_range_y": o["movement_range_y"],
                "trainer_type": o["trainer_type"], "trainer_sight_or_berry_tree_id": o["trainer_sight_or_berry_tree_id"],
                "script": script, "flag": "0",
            })
            if not obj["trainer_type"].startswith("TRAINER_TYPE_"):
                # FireRed keeps a flag here for Strength boulders that drop through holes
                # (Seafoam Islands, Victory Road); this engine has no such boulders.
                self.stats["boulder hole flags dropped (Seafoam/Victory Road puzzles)"] += 1
                obj["trainer_type"], obj["trainer_sight_or_berry_tree_id"] = "TRAINER_TYPE_NONE", "0"
            if script in OBJECT_MOVES.get(name, {}):
                obj["x"], obj["y"] = OBJECT_MOVES[name][script]
            local_id = obj.get("local_id", str(len(objects) + 1))
            item_ball = False
            our_label = self.rename(script, name, avoid_hand=False)[0]
            if script not in merges and our_label in hand and our_label not in merge_targets:
                # Hand-scripted in place: the map's scripts.inc defines this object's label
                # outside the block. The object keeps FireRed's place, sprite, movement,
                # trainer sight and hide flag, and runs the hand-written script.
                obj["script"] = our_label
                obj["flag"] = self.object_flag(flag, False)
                auto_merged.add(our_label)
                self.stats["objects: hand-scripted in place"] += 1
                objects.append(obj)
                continue
            if script in merges:
                hand_label, pos, *keep_trainer = merges[script]
                obj["script"] = hand_label
                if pos:
                    obj["x"], obj["y"] = pos
                if not (keep_trainer and keep_trainer[0]):
                    obj["trainer_type"], obj["trainer_sight_or_berry_tree_id"] = "TRAINER_TYPE_NONE", "0"
                if (name, script) in MERGE_KEEP_FLAG or name in MERGE_KEEPS_HIDE_FLAG:
                    obj["flag"] = self.object_flag(flag, False)  # keeps FireRed's hide flag
                self.stats["objects: merged with a hand-written placeholder"] += 1
                objects.append(obj)
                continue
            if script in COMMON_OBJECT_SCRIPTS:
                self.stats[f"objects: {script}"] += 1
                obj["flag"] = self.object_flag(flag, False)
                objects.append(obj)
                continue
            if script in ("0x0", "0", "NULL"):
                obj["script"] = "0x0"
                obj["flag"] = self.object_flag(flag, False)
                self.stats["objects: no script (decoration)"] += 1
                objects.append(obj)
                continue
            cmds = self.closure_cmds(script)
            names = {c for c, _ in cmds}
            if "call" in names and any(a == ["EventScript_PkmnCenterNurse"] for c, a in cmds if c == "call"):
                if "local_id" not in obj:
                    obj["local_id"] = f"LOCALID_{self.map_id[fr_id][len('MAP_'):]}_NURSE"
                    local_id = obj["local_id"]
                obj["script"] = self.nurse_script(script, name, local_id)
                self.stats["objects: nurse"] += 1
            elif "pokemart" in names:
                lst = next(a[0] for c, a in cmds if c == "pokemart")
                obj["script"] = self.mart_script(script, name, lst)
                self.stats["objects: mart clerk"] += 1
            else:
                ours, reason = self.translate(script, name)
                if ours:
                    obj["script"] = ours
                    if "trainerbattle_single" in names or "trainerbattle_double" in names:
                        self.stats["objects: trainer"] += 1
                    elif "finditem" in names:
                        self.stats["objects: item ball"] += 1
                        item_ball = True
                    elif names & {"goto_if_set", "goto_if_unset", "call_if_set", "call_if_unset", "goto_if_eq"}:
                        self.stats["objects: talker with a condition"] += 1
                    else:
                        self.stats["objects: talker"] += 1
                else:
                    obj["script"] = self.stub(script, name, "object", reason)
                    obj["trainer_type"], obj["trainer_sight_or_berry_tree_id"] = "TRAINER_TYPE_NONE", "0"
                    self.stats["objects: stub (needs hand script)"] += 1
            if obj["trainer_type"] != "TRAINER_TYPE_NONE" and not obj["script"]:
                obj["trainer_type"] = "TRAINER_TYPE_NONE"
            obj["flag"] = self.object_flag(flag, item_ball)
            objects.append(obj)

        # bg events
        bgs = []
        for b in fr["bg_events"]:
            if b["type"] == "hidden_item":
                if b["item"] == "ITEM_NONE" or b.get("quantity", 1) != 1:
                    self.stats["hidden items dropped (Game Corner coins)"] += 1
                    continue
                if b["item"] not in self.items:
                    self.dropped_items[b["item"]] += 1
                    continue
                flag = self.flags.get("FLAG_KANTO_HIDDEN_ITEM_" + b["flag"][len("FLAG_HIDDEN_ITEM_"):])
                bgs.append(OrderedDict(type="hidden_item", x=b["x"], y=b["y"], elevation=b["elevation"],
                                       item=b["item"], flag=flag))
                self.stats["bg: hidden item"] += 1
                continue
            if b["type"] != "sign":
                self.problems[f"{name}: bg {b['type']} skipped"] += 1
                continue
            if b["script"] in HAND_BG.get(name, ()):
                # hand-written in the map's scripts.inc under FireRed's own label
                bgs.append(OrderedDict(type="sign", x=b["x"], y=b["y"], elevation=b["elevation"],
                                       player_facing_dir=b["player_facing_dir"], script=b["script"]))
                self.stats["bg: hand-written"] += 1
                continue
            if name in MERGE_KEEPS_HIDE_FLAG and b["script"] in hand:
                self.stats["bg: sign taken over by a hand script"] += 1
                continue  # the hand-made sign in map.json is kept below
            our_label = self.rename(b["script"], name, avoid_hand=False)[0]
            if our_label in hand:
                # hand-scripted in place, as for objects above
                auto_merged.add(our_label)
                self.stats["bg: sign hand-scripted in place"] += 1
                bgs.append(OrderedDict(type="sign", x=b["x"], y=b["y"], elevation=b["elevation"],
                                       player_facing_dir=b["player_facing_dir"], script=our_label))
                continue
            ours, reason = self.translate(b["script"], name)
            if ours:
                self.stats["bg: sign"] += 1
            else:
                ours = self.stub(b["script"], name, "bg", reason)
                self.stats["bg: stub (needs hand script)"] += 1
            bgs.append(OrderedDict(type="sign", x=b["x"], y=b["y"], elevation=b["elevation"],
                                   player_facing_dir=b["player_facing_dir"], script=ours))

        # FireRed map scripts and triggers that are not ported: listed for whoever scripts the map.
        tables = self.map_scripts(fr)
        respawn = None
        for kind, label in tables:
            if kind == "MAP_SCRIPT_ON_TRANSITION":
                for cmd, args in (self.asm.labels.get(label).cmds if label in self.asm.labels else []):
                    if cmd == "setrespawn" and args[0] in self.heal:
                        respawn = self.heal[args[0]]["id"]
        def only_respawn(label):
            cmds = self.asm.labels[label].cmds if label in self.asm.labels else []
            return respawn and all(c in ("setrespawn", "end") for c, _ in cmds)
        notported = [f"{k} {l}" for k, l in tables if l not in ("CableClub_OnResume",) and not only_respawn(l)]
        if notported:
            header.append("@ FireRed map scripts not ported (story state): " + "; ".join(notported))
        for c in fr["coord_events"]:
            header.append(f"@ FireRed trigger not placed: ({c['x']}, {c['y']}) {c.get('var')} == {c.get('var_value')}"
                          f" -> {c['script']}")
            self.stats["coord triggers not placed"] += 1

        # merge with hand-made events
        kept_objs = [o for o in mj.get("object_events") or []
                     if o.get("script") in hand and o.get("script") not in merge_targets | auto_merged]
        missing_merge = merge_targets - {o["script"] for o in objects}
        if missing_merge:
            self.problems[f"{name}: merge target never placed {sorted(missing_merge)}"] += 1
        kept_bgs = [b for b in mj.get("bg_events") or []
                    if (b.get("type") == "hidden_item" and not str(b.get("flag", "")).startswith("FLAG_KANTO_HIDDEN_ITEM_"))
                    or (b.get("type") != "hidden_item" and b.get("script") in hand
                        and b.get("script") not in auto_merged
                        and b.get("script") not in HAND_BG.get(name, ()))]
        kept_coords = [c for c in mj.get("coord_events") or [] if c.get("script") in hand]
        self.stats["hand-made objects kept"] += len(kept_objs)
        mj["object_events"] = objects + kept_objs
        mj["bg_events"] = bgs + kept_bgs
        mj["coord_events"] = kept_coords
        (d / "map.json").write_text(json.dumps(mj, indent=2, ensure_ascii=False) + "\n")

        # map script table
        map_scripts = []
        trivial = f"{name}_MapScripts::\n\t.byte 0\n"
        if trivial in outside:
            outside = outside.replace(trivial, "", 1)
            hand.discard(f"{name}_MapScripts")
        if f"{name}_MapScripts" not in hand:
            if respawn:
                map_scripts = [f"{name}_MapScripts::", f"\tmap_script MAP_SCRIPT_ON_TRANSITION, {name}_OnTransition_Respawn",
                               "\t.byte 0", "", f"{name}_OnTransition_Respawn:", f"\tsetrespawn {respawn}", "\tend"]
            else:
                map_scripts = [f"{name}_MapScripts::", "\t.byte 0"]
        elif respawn:
            self.notes.append(f"{name}: has hand-written map scripts; add setrespawn {respawn} by hand")
        return name, header, map_scripts, outside, scripts_path

    # ----------------------------------------------------------------- run

    def run(self):
        per_map = []
        for fr_id in sorted(self.fr_maps, key=lambda k: self.map_name[k]):
            per_map.append(self.do_map(fr_id))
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
                    parts.append("\n".join([lines[0], f"{label}:"] + lines[1:]))
                elif kind == "text":
                    parts.append("\n".join([f"{label}:"] + lines))
                else:
                    head = [l for l in lines if l.startswith("@")]
                    body = [l for l in lines if not l.startswith("@")]
                    parts.append("\n".join(head + [f"{label}::"] + body))
            text = outside.rstrip("\n")
            text = (text + "\n\n" if text else "") + f"{BEGIN}\n" + "\n\n".join(parts) + f"\n{END}\n"
            path.write_text(text)
        if by_owner:
            raise SystemExit(f"labels with no map to hold them: {sorted(by_owner)[:5]}")
        self.flags.write()
        self.write_common()
        self.write_heal_locations()
        self.write_standin()

    def write_common(self):
        fr_reset = self.asm.labels["EventScript_ResetAllMapFlags"].cmds
        lines = ["@ Generated by tools/ditto/import_frlg_events.py; do not edit by hand.", "",
                 "@ FireRed's new-game map flags, for the Kanto flags this game has: the Kanto NPCs",
                 "@ that start hidden. Called from EventScript_ResetAllMapFlags.",
                 "EventScript_DittoKantoResetMapFlags::"]
        n = 0
        for cmd, args in fr_reset:
            if cmd == "setflag" and args[0].startswith("FLAG_HIDE_"):
                ours = "FLAG_KANTO_HIDE_" + args[0][len("FLAG_HIDE_"):]
                if ours in self.flags.used:
                    lines.append(f"\tsetflag {ours}")
                    n += 1
        lines.append("\treturn")
        COMMON_INC.write_text("\n".join(lines) + "\n")
        self.stats["flags set at new game"] = n

    def write_standin(self):
        es = REPO / "data/event_scripts.s"
        text = es.read_text()
        if self.trainer_map is not None:
            if STANDIN_HEADER.exists():
                STANDIN_HEADER.unlink()
            text = strip_block(text)
            es.write_text(text)
            return
        lines = ["#ifndef GUARD_CONSTANTS_DITTO_KANTO_TRAINERS_STANDIN_H",
                 "#define GUARD_CONSTANTS_DITTO_KANTO_TRAINERS_STANDIN_H", "",
                 "// TEMPORARY. Generated by tools/ditto/import_frlg_events.py while the Kanto trainer data",
                 "// (tools/ditto/frlg_trainer_map.py, TRAINER_KANTO_* in constants/opponents.h) is not merged.",
                 f"// Every Kanto trainer battles as {STANDIN_TRAINER}, an unused Emerald trainer, and all of",
                 "// them share its trainer flag. Re-running the importer after the merge deletes this file",
                 "// and its #include in data/event_scripts.s.", ""]
        for t in sorted(self.trainers_used):
            lines += [f"#ifndef {t}", f"#define {t} {STANDIN_TRAINER}", "#endif"]
        lines += ["", "#endif // GUARD_CONSTANTS_DITTO_KANTO_TRAINERS_STANDIN_H", ""]
        STANDIN_HEADER.write_text("\n".join(lines))
        anchor = '#include "constants/trainers.h"\n'
        if BEGIN not in text:
            text = text.replace(anchor, anchor + f"{BEGIN}\n{END}\n", 1)
        text = re.sub(re.escape(BEGIN) + r".*?" + re.escape(END) + r"\n",
                      lambda _: f"{BEGIN}\n#include \"constants/ditto_kanto_trainers_standin.h\"\n{END}\n", text, flags=re.S)
        es.write_text(text)

    def report(self, verbose):
        print("Kanto events imported:")
        for k, v in sorted(self.stats.items()):
            print(f"  {k}: {v}")
        print(f"  trainers referenced: {len(self.trainers_used)}"
              + ("" if self.trainer_map is not None else " (stand-ins; trainer data not merged)"))
        print(f"flags: {len(self.flags.order)} allocated ({len(self.flags.used)} in use) of {KANTO_FLAG_BUDGET} for Kanto; "
              f"{2048 - len(self.flags.order)} of the 2048 DITTO flags remain")
        if self.dropped_items:
            print("items dropped (not in this game):", dict(self.dropped_items))
        for k, v in sorted(self.problems.items()):
            print(f"  note: {k} x{v}")
        for n in self.notes:
            print("  note:", n)
        reasons = Counter(r.split(":")[0] for _, _, r, _, _ in self.stubs)
        print(f"stubs needing hand scripts: {len(self.stubs)}")
        for r, c in reasons.most_common():
            print(f"  {c:4} {r}")
        if verbose:
            for m, label, reason, fr_label, text in self.stubs:
                print(f"  {m}: {label} [{reason}] {text}")


# -------------------------------------------------------------------- checks

class Checker:
    """Static checks on the Kanto maps as they are now (after an import)."""

    def __init__(self, imp):
        self.imp = imp
        self.issues = []
        layouts = {l["id"]: l for l in json.loads((REPO / "data/layouts/layouts.json").read_text())["layouts"] if l}
        self.layouts = layouts
        self.repo_labels = set()
        for path in list((REPO / "data").rglob("*.inc")) + list((REPO / "data").rglob("*.s")):
            self.repo_labels |= defined_labels(path.read_text(encoding="utf-8"))
        self.gfx = c_names("include/constants/event_objects.h")
        self.movement = c_names("include/constants/event_object_movement.h")
        self.flags = c_names("include/constants/flags.h") | c_names("include/constants/ditto_kanto_story.h") | set(imp.flags.order)
        self.items = imp.items
        self.trainers = c_names("include/constants/opponents.h") | set(imp.trainers_used)
        self.behaviors = self.load_behaviors()

    def load_behaviors(self):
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
        heads_cache = {}
        for name in sorted(self.imp.map_name.values()):
            d = REPO / "data/maps" / name
            mj = json.loads((d / "map.json").read_text())
            lay = self.layouts[mj["layout"]]
            w, h = lay["width"], lay["height"]
            raw = (REPO / lay["blockdata_filepath"]).read_bytes()
            grid = struct.unpack(f"<{w * h}H", raw[: w * h * 2])
            key = (lay["primary_tileset"], lay["secondary_tileset"])
            if key not in heads_cache:
                heads_cache[key] = self.tile_attrs(lay)
            prim, sec = heads_cache[key]

            def behavior(x, y):
                mt = grid[y * w + x] & 0x3FF
                attrs = prim if mt < 512 else sec
                i = mt if mt < 512 else mt - 512
                return self.behaviors.get(attrs[i] & 0xFF, "?") if i < len(attrs) else "?"

            warps = {(wp["x"], wp["y"]) for wp in mj["warp_events"]}
            spots = Counter()
            for o in mj["object_events"]:
                x, y = o["x"], o["y"]
                where = f"{name} ({x},{y}) {o['graphics_id'][len('OBJ_EVENT_GFX_'):]} {o['script']}"
                hidden = o["flag"] != "0"
                for field, known in (("graphics_id", self.gfx), ("movement_type", self.movement)):
                    if o[field] not in known and o[field] != "0":
                        self.issues.append(("unknown constant", f"{where}: {field} {o[field]}"))
                if o["flag"] != "0" and o["flag"] not in self.flags:
                    self.issues.append(("unknown constant", f"{where}: flag {o['flag']}"))
                if not (0 <= x < w and 0 <= y < h):
                    self.issues.append(("object off the map", where))
                    continue
                if o["movement_type"] == "MOVEMENT_TYPE_INVISIBLE" or o["graphics_id"] == "0":
                    continue
                coll = (grid[y * w + x] >> 10) & 3
                b = behavior(x, y)
                swimmer = "WATER" in o["graphics_id"] or o["graphics_id"].endswith(("LAPRAS", "SEEL", "SS_ANNE"))
                if coll and o["script"] not in COMMON_OBJECT_SCRIPTS:
                    self.issues.append(("object on an impassable tile", where + ("" if not hidden else f" (hidden by {o['flag']})")))
                if ("WATER" in b or "OCEAN" in b or "POND" in b) and "SHALLOW" not in b and not swimmer \
                        and o["script"] != "0x0" and o["graphics_id"] != "OBJ_EVENT_GFX_PUSHABLE_BOULDER":
                    self.issues.append(("object on water", f"{where} [{b}]"))
                if (x, y) in warps:
                    self.issues.append(("object on a warp", where))
                spots[(x, y)] += 1
            for (x, y), n in spots.items():
                if n > 1:
                    who = [f"{o['script']}[{o['flag']}]" for o in mj["object_events"] if (o["x"], o["y"]) == (x, y)]
                    self.issues.append(("objects share a tile", f"{name} ({x},{y}): {', '.join(who)}"))
            for b in mj["bg_events"]:
                if b["type"] == "hidden_item":
                    if b["item"] not in self.items:
                        self.issues.append(("unknown constant", f"{name}: hidden item {b['item']}"))
                    if b["flag"] not in self.flags:
                        self.issues.append(("unknown constant", f"{name}: hidden item flag {b['flag']}"))
            for ev in (mj["object_events"] + mj["bg_events"] + mj["coord_events"]):
                s = ev.get("script")
                if s and s != "0x0" and s not in self.repo_labels:
                    self.issues.append(("script referenced but undefined", f"{name}: {s}"))
            self.check_scripts(name, (d / "scripts.inc").read_text())
        return self.issues

    def check_scripts(self, name, text):
        m = re.search(re.escape(BEGIN) + r"(.*?)" + re.escape(END), text, re.S)
        if not m:
            return
        block = m.group(1)
        cur, strings = None, []
        texts = {}
        for line in block.splitlines():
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
            cmd, args = cm.group(1), [a.strip() for a in cm.group(2).split(",")] if cm.group(2) else []
            for a in args:
                if re.match(r"^[A-Z][A-Za-z0-9]*_[A-Za-z0-9_]*(EventScript|Text|Movement|Items|OnTransition)\w*$", a) or \
                        re.match(r"^(gText_|Common_|EventScript_)\w+$", a):
                    if a not in self.repo_labels:
                        self.issues.append(("script referenced but undefined", f"{name}: {cmd} {a}"))
                elif a.startswith("ITEM_") and a not in self.items:
                    self.issues.append(("unknown constant", f"{name}: {a}"))
                elif a.startswith("FLAG_") and a not in self.flags:
                    self.issues.append(("unknown constant", f"{name}: {a}"))
                elif a.startswith("TRAINER_") and a not in self.trainers:
                    self.issues.append(("unknown constant", f"{name}: {a}"))
        for label, parts in texts.items():
            whole = "".join(parts)
            for line in re.split(r"\\[nlp]", whole):
                line = line.rstrip("$")
                px = self.imp.charmap.width(line)
                if px > TEXT_WIDTH:
                    self.issues.append(("text too wide", f"{name}: {label}: {px}px \"{line}\""))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("frlg", type=Path)
    ap.add_argument("--check", action="store_true", help="after importing, check the Kanto maps")
    ap.add_argument("--stats", action="store_true", help="list every stub")
    args = ap.parse_args()
    imp = Importer(args.frlg.resolve())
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
