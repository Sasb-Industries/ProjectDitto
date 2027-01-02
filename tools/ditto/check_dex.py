#!/usr/bin/env python3
"""Can every one of the 386 species be obtained in one solo playthrough of Project Ditto?

Reads the repository's data: wild tables (all kinds and times), Johto's headbutt tables, the
scripts reachable from the maps (setwildbattle, seteventmon, givemon, giveegg, in-game trades, the Odd Egg,
Mania's Shuckle, the roamer, item gifts, marts, hidden items), evolution.h, species_info.h and
the daycare rules. A source counts only if its map is reached from InsideOfTruck over map
connections, warps and the warps scripts perform.

What it does NOT model (so "obtainable" is optimistic about gating): collision, roadblocks,
story flags, badges, HMs, or script conditions. A script reachable from a map's objects is
assumed to run. Levels and level caps are ignored. Story legs are approximate (see LEG_*).

Hand-written facts, all marked HAND below: the start map, excluded scripts, ticket islands,
choice groups, fossil revival items, the Hoenn leg split and the decided-but-unbuilt homes
(read from route.md and design.md where possible).

Usage:
  python3 tools/ditto/check_dex.py                 # full report
  python3 tools/ditto/check_dex.py --species EEVEE
  python3 tools/ditto/check_dex.py --missing       # only species not freely obtainable
  python3 tools/ditto/check_dex.py --markdown > docs/ditto/dex_coverage.md
  python3 tools/ditto/check_dex.py --self-check
"""
import argparse
import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import johto_levels  # noqa: E402
import kanto_levels  # noqa: E402

REPO = Path(__file__).resolve().parents[2]


def read(rel):
    return (REPO / rel).read_text()


# ------------------------------------------------------------------ HAND facts
START_MAP = "MAP_INSIDE_OF_TRUCK"
# HAND: the ROUTE TESTER (development aid) and link-only scripts never count.
EXCLUDED_LABELS = re.compile(r"LittlerootTown_EventScript_(KantoSailor$|Tester)")
EXCLUDED_FILES = {"data/scripts/cable_club.inc"}  # link play only
# HAND: ticket-only maps. The tickets came from Mystery Gift / link events, which are cut.
# Emerald's own Navel Rock only: FireRed's (MAP_KANTO_NAVEL_ROCK_*, MAP_NAVEL_ROCK_1F, _SUMMIT*,
# _BASE*) is reached by the Sevii ferry.
EMERALD_NAVEL_ROCK = ["MAP_NAVEL_ROCK_" + m for m in
    ["EXTERIOR", "HARBOR", "ENTRANCE", "B1F", "FORK", "TOP", "BOTTOM"]
    + ["UP%d" % n for n in range(1, 5)] + ["DOWN%02d" % n for n in range(1, 12)]]
TICKET_MAPS = {**{m: "MysticTicket" for m in EMERALD_NAVEL_ROCK}, "MAP_BIRTH_ISLAND": "AuroraTicket",
               "MAP_SOUTHERN_ISLAND": "Eon Ticket"}  # the ditto route there is added at the roamer
# HAND: ways C code moves the player that no map or script records.
C_WARPS = {"MAP_ROUTE105": ["MAP_UNDERWATER_MARINE_CAVE"],  # abnormal weather (src/field_specials.c)
           "MAP_ROUTE114": ["MAP_METEOR_SUMMIT"]}  # Rock Climb (Task_RockClimb, src/ditto_field_moves.c)
# The Sevii ferry warps from C: a script with this special reaches its harbors (not Birth Island's,
# which no sailor offers).
FERRY_SPECIAL = "special DittoSeagallopScene"
FERRY_MAPS = [m for stop, m in re.findall(r"\[SEA_(\w+)\]\s*=\s*\{(MAP_\w+)", read("src/ditto_seagallop.c")) if stop != "BIRTH"]
# HAND: exclusive one-of-several choices. Each option is one (map folder, species) or item.
# The Hoenn, Kanto and Johto starter options are read from the data below.
ITEM_CHOICES = {"Mt. Moon fossil": ["ITEM_DOME_FOSSIL", "ITEM_HELIX_FOSSIL"]}
GIFT_CHOICE_MAPS = {"ElmsLab": "New Bark starter (Elm)", "PalletTown_ProfessorOaksLab": "Kanto starter (Oak)"}
# HAND: prize counters can be used again and again.
REPEATABLE_GIFT_MAPS = {"GoldenrodGameCorner", "CeladonCity_GameCorner_PrizeRoom"}
# HAND: fossil item -> revived species (checked against a givemon in the named lab map).
FOSSILS = {"ITEM_HELIX_FOSSIL": ("OMANYTE", "CinnabarIsland_PokemonLab_ExperimentRoom"),
           "ITEM_DOME_FOSSIL": ("KABUTO", "CinnabarIsland_PokemonLab_ExperimentRoom"),
           "ITEM_OLD_AMBER": ("AERODACTYL", "CinnabarIsland_PokemonLab_ExperimentRoom"),
           "ITEM_ROOT_FOSSIL": ("LILEEP", "RustboroCity_DevonCorp_2F"),
           "ITEM_CLAW_FOSSIL": ("ANORITH", "RustboroCity_DevonCorp_2F")}
# HAND: statics met early but only catchable once a later field move is had (maps: earliest leg).
LATE_STATICS = {"SeafoamIslands_B4F": 4}  # Articuno's ledge needs Rock Climb (Johto's 8th badge)
LEGS = {1: "1 Hoenn", 2: "2 Kanto", 3: "3 Johto", 4: "4 Kanto return", 5: "5 Hoenn return", 6: "after the credits"}
# HAND: Hoenn maps shut during legs 1-4 (route.md: eastern Hoenn, Dive) and after the Hoenn league.
LEG_HOENN_EAST = re.compile(
    r"Route1(19|2\d|3[0-4])(_|$)|Fortree|Lilycove|Mossdeep|Sootopolis|Pacifidlog|EverGrande|MtPyre|"
    r"SafariZone_|AquaHideout|MagmaHideout|SeafloorCavern|CaveOfOrigin|ShoalCave|SkyPillar|Underwater|"
    r"Ancient|Sealed|IslandCave|ScorchedSlab|NewMauville|AbandonedShip|MirageIsland|VictoryRoad_|BattlePyramid")
LEG_POST = re.compile(r"MarineCave|TerraCave|DesertUnderpass|ArtisanCave|AlteringCave|SafariZone_(North|South)east|"
                      r"BattleFrontier|TrainerHill|MagmaHideout_DUMMY|MeteorFalls_StevensCave")


# ------------------------------------------------------------------ species, evolution
def load_species():
    names = []
    for m in re.finditer(r"^#define SPECIES_(\w+)\s+(\d+)\s*$", read("include/constants/species.h"), re.M):
        n = m.group(1)
        if n in ("NONE", "EGG") or n.startswith("OLD_UNOWN"):
            continue
        names.append(n)
    return names


def load_info():
    info, cur = {}, None
    for line in read("src/data/pokemon/species_info.h").splitlines():
        m = re.match(r"\s*\[SPECIES_(\w+)\]", line)
        if m:
            cur = info.setdefault(m.group(1), {"gender": None, "groups": [], "items": []})
        if cur is None:
            continue
        m = re.search(r"\.genderRatio\s*=\s*(.+?),", line)
        if m:
            cur["gender"] = m.group(1).strip()
        m = re.search(r"\.eggGroups\s*=\s*\{(.+?)\}", line)
        if m:
            cur["groups"] = [g.strip().replace("EGG_GROUP_", "") for g in m.group(1).split(",")]
        m = re.search(r"\.item(Common|Rare)\s*=\s*(ITEM_\w+)", line)
        if m and m.group(2) != "ITEM_NONE":
            cur["items"].append(m.group(2))
    return info


def load_evolutions():
    """[(from, method, param, to)], and whether trade items work as use-from-bag items."""
    evos = []
    text = read("src/data/pokemon/evolution.h")
    for m in re.finditer(r"\[SPECIES_(\w+)\]\s*=\s*\{(.*?)\}\s*(?:,\s*(?=\[|\};)|\s*\};)", text, re.S):
        for e in re.finditer(r"\{\s*(EVO_\w+)\s*,\s*(\w+)\s*,\s*SPECIES_(\w+)\s*\}", m.group(2) + "}"):
            evos.append((m.group(1), e.group(1), e.group(2), e.group(3)))
    src = read("src/pokemon.c")
    use = re.search(r"case EVO_MODE_ITEM_USE:(.*?)\n    \}", src, re.S)
    trade_items_usable = bool(use and "EVO_TRADE_ITEM" in use.group(1))
    return evos, trade_items_usable


# ------------------------------------------------------------------ scripts and maps
class Scripts:
    def __init__(self):
        self.blocks, self.order = {}, {}
        files = sorted(REPO.glob("data/maps/*/scripts.inc")) + sorted(REPO.glob("data/scripts/*.inc"))
        for f in files:
            if str(f.relative_to(REPO)) in EXCLUDED_FILES:
                continue
            prev = None
            label = None
            for raw in f.read_text().splitlines():
                if raw.lstrip().startswith(".string"):
                    continue
                line = raw.split("@")[0].strip()
                if not line:
                    continue
                m = re.match(r"^([A-Za-z_]\w*):{1,2}$", line)
                if m:
                    new = m.group(1)
                    # fall through into the next label unless the block ended
                    if prev is not None and self.blocks[prev] and not re.match(
                            r"(end|return|goto|step_end|pokemartlistend|\.byte 0|\.2byte 0)\b",
                            self.blocks[prev][-1]):
                        self.order[prev] = new
                    label = prev = new
                    self.blocks[label] = []
                elif label:
                    self.blocks[label].append(line)

    def closure(self, roots):
        seen, todo = set(), [r for r in roots if r in self.blocks]
        while todo:
            l = todo.pop()
            if l in seen or EXCLUDED_LABELS.search(l):
                continue
            seen.add(l)
            nxt = [self.order[l]] if l in self.order else []
            for line in self.blocks[l]:
                nxt += re.findall(r"[A-Za-z_]\w*", line)
            todo += [t for t in nxt if t in self.blocks and t not in seen]
        return seen


class Maps:
    def __init__(self, scripts):
        self.scripts = scripts
        self.maps, self.name = {}, {}
        for f in sorted(REPO.glob("data/maps/*/map.json")):
            d = json.loads(f.read_text())
            self.maps[d["id"]] = d
            self.name[d["id"]] = f.parent.name
        self.group = {m: g for g, ms in json.loads(read("data/maps/map_groups.json")).items()
                      if g.startswith("gMapGroup") for m in ms}
        self.reach, self.labels = self.walk()

    def roots(self, mid):
        d, folder = self.maps[mid], self.name[mid]
        r = [folder + "_MapScripts"]
        for key in ("object_events", "coord_events", "bg_events"):
            r += [o["script"] for o in (d.get(key) or []) if o.get("script")]
        return r

    def walk(self):
        seen, todo, labels = set(), [START_MAP], {}
        while todo:
            mid = todo.pop()
            if mid in seen or mid not in self.maps or any(mid.startswith(t) for t in TICKET_MAPS):
                continue
            seen.add(mid)
            d = self.maps[mid]
            todo += C_WARPS.get(mid, [])
            todo += [c["map"] for c in (d.get("connections") or [])]
            todo += [w["dest_map"] for w in (d.get("warp_events") or [])]
            labels[mid] = self.scripts.closure(self.roots(mid))
            for l in labels[mid]:
                for line in self.scripts.blocks[l]:
                    if line == FERRY_SPECIAL:
                        todo += FERRY_MAPS
                    m = re.match(r"(?:warp\w*|setwarp|setdynamicwarp|setescapewarp|setholewarp|setdivewarp)\s+(.*)", line)
                    if m:
                        todo += re.findall(r"MAP_\w+", m.group(1))
        return seen, labels

    def leg(self, mid):
        folder = self.name[mid]
        if folder.startswith("FarawayIsland"):
            return 5  # reached from Mirage Island (Route 130), on the Hoenn return
        for mod, prefix in ((kanto_levels, "gMapGroup_Kanto"), (johto_levels, "gMapGroup_Johto")):
            sevii = mod is kanto_levels and self.group[folder].startswith("gMapGroup_Sevii")
            if not (self.group[folder].startswith(prefix) or sevii):
                continue  # Hoenn's Safari Zone shares names with Kanto's level patterns
            try:
                stage = mod.stage_of(folder)
            except KeyError:
                continue
            if mod is kanto_levels:
                # Islands 1-3 are the trip after Blaine; 4-7 (and the Ruby Path) come after Indigo (ditto_seagallop.inc)
                if stage == "sevii_4567":
                    return 4
                return 4 if stage in ("return_road", "viridian_gym", "indigo", "cerulean_cave") else 2
            return 6 if stage == "postgame" else 3
        if LEG_POST.search(folder):
            return 6
        return 5 if LEG_HOENN_EAST.search(folder) else 1


# ------------------------------------------------------------------ sources
class Source:
    def __init__(self, species, kind, mid, level, leg, repeat=False, choice=None, needs=()):
        self.species, self.kind, self.mid, self.level, self.leg = species, kind, mid, level, leg
        self.repeat, self.choice, self.needs = repeat, choice, tuple(needs)  # needs: species or items


class Data:
    def __init__(self):
        self.species = load_species()
        self.info = load_info()
        self.evos, self.trade_usable = load_evolutions()
        self.scripts = Scripts()
        self.maps = Maps(self.scripts)
        self.sources = []
        self.item_sources = defaultdict(list)  # item -> [(leg, mapname, how, choice)]
        self.daycare_leg = None
        self.notes = []
        self.scan_wild()
        self.scan_headbutt()
        self.scan_scripts()
        self.scan_c()
        self.decided = self.load_decided()

    def add(self, sp, kind, mid, level, **kw):
        if sp in self.info:
            self.sources.append(Source(sp, kind, mid, level, self.maps.leg(mid), **kw))

    def item(self, it, mid, how, choice=None):
        name = self.maps.name[mid]
        leg = self.maps.leg(mid)
        if name == "PewterCity_Museum_1F" and it in ITEM_CHOICES["Mt. Moon fossil"]:
            leg = max(leg, 4)  # only after the Indigo league
        self.item_sources[it].append((leg, name, how, choice))

    def scan_wild(self):
        d = json.loads(read("src/data/wild_encounters.json"))
        group = next(g for g in d["wild_encounter_groups"] if g["label"] == "gWildMonHeaders")
        altering = 0
        for e in group["encounters"]:
            mid = e["map"]
            if mid == "MAP_ALTERING_CAVE":
                altering += 1
                if altering > 1:  # other tables need a Mystery Event, which was cut
                    continue
            if mid not in self.maps.reach:
                continue
            for key, table in e.items():
                if isinstance(table, dict) and "mons" in table:
                    levels = defaultdict(list)
                    for mon in table["mons"]:
                        levels[mon["species"][8:]] += [mon["min_level"], mon["max_level"]]
                    for sp, lv in levels.items():
                        self.add(sp, "wild " + key.replace("_mons", "").replace("_", " "), mid,
                                 "%d-%d" % (min(lv), max(lv)), repeat=True)

    def scan_headbutt(self):
        text = read("src/data/johto_field_moves.h")
        tables = {m.group(1): re.findall(r"\{\s*(\d+),\s*SPECIES_(\w+),\s*(\d+)\s*\}", m.group(2))
                  for m in re.finditer(r"struct TreeMon (\w+)\[\] =\s*\{(.*?)\};", text, re.S)}
        sets = re.findall(r"\{ (sTreeMons_\w+), (sTreeMons_\w+) \}",
                          re.search(r"sTreeMonSets\[\] =\s*\{(.*?)\};", text, re.S).group(1))
        for mname, idx in re.findall(r"MAP_GROUP\((MAP_\w+)\), MAP_NUM\(\1\), (\d+)", text):
            if mname not in self.maps.reach:
                continue
            for tname in sets[int(idx)]:
                if "_Rock_" in tname:  # Crystal's rock-smash tables; this game's rocks use wild_encounters.json
                    continue
                for pct, sp, lv in tables[tname]:
                    if int(pct) and sp != "NONE":
                        self.add(sp, "headbutt", mname, lv, repeat=True)

    def scan_scripts(self):
        trades = {}
        for m in re.finditer(r"\[(INGAME_TRADE_\w+)\]\s*=\s*\{(.*?)\n    \}", read("src/data/trade.h"), re.S):
            give = re.search(r"\.species = SPECIES_(\w+)", m.group(2)).group(1)
            want = re.search(r"\.requestedSpecies = SPECIES_(\w+)", m.group(2)).group(1)
            trades[m.group(1)] = (give, want)
        roamers = sorted(set(re.findall(r"species = SPECIES_(\w+)", read("src/roamer.c"))))
        odd = re.findall(r"\{ SPECIES_(\w+),\s*\d+, \d+ \}",
                         re.search(r"sOddEggs\[\] =\s*\{(.*?)\};", read("src/daycare.c"), re.S).group(1))
        starters = re.findall(r"SPECIES_(\w+)", re.search(r"sStarterMon\[\w*\] =\s*\{(.*?)\};",
                                                          read("src/starter_choose.c"), re.S).group(1))
        done = set()
        for mid in sorted(self.maps.reach):
            folder = self.maps.name[mid]
            lines = [(l, x) for l in sorted(self.maps.labels[mid]) for x in self.scripts.blocks[l]]
            vars_ = defaultdict(set)
            for _, x in lines:
                m = re.match(r"(?:setvar|copyvar) (VAR_\w+), (SPECIES_\w+|VAR_\w+)", x)
                if m:
                    vars_[m.group(1)].add(m.group(2))

            def resolve(tok, seen=()):
                if tok.startswith("SPECIES_"):
                    return {tok[8:]}
                out = set()
                for v in vars_.get(tok, ()):
                    if v not in seen:
                        out |= resolve(v, seen + (tok,))
                return out

            def once(*key):
                if (mid,) + key in done:
                    return False
                done.add((mid,) + key)
                return True

            for label, x in lines:
                cmd, _, rest = x.partition(" ")
                args = [a.strip() for a in rest.split(",")]
                if cmd in ("setwildbattle", "seteventmon"):
                    for sp in resolve(args[0]):
                        # the ghost Marowak is never catchable (src/ditto_ghost.c)
                        if sp == "MAROWAK" and "PokemonTower" in folder:
                            continue
                        if once("static", sp):
                            self.add(sp, "static battle", mid, args[1])
                            if folder in LATE_STATICS:
                                src = self.sources[-1]
                                src.leg = max(src.leg, LATE_STATICS[folder])
                elif cmd == "givemon":
                    species = resolve(args[0])
                    rep = folder in REPEATABLE_GIFT_MAPS
                    choice = GIFT_CHOICE_MAPS.get(folder)
                    for sp in species:
                        if once("gift", sp):
                            self.add(sp, "prize" if rep else "gift", mid, args[1], repeat=rep, choice=choice)
                elif cmd == "giveegg":
                    for sp in resolve(args[0]):
                        if once("egg", sp):
                            self.add(sp, "gift egg", mid, "egg")
                elif cmd == "special" and args[0] == "GiveOddEgg" and once("odd"):
                    for sp in odd:
                        self.add(sp, "Odd Egg (random, one only)", mid, "egg", choice="Odd Egg")
                elif cmd == "special" and args[0] == "DittoGiveManiaShuckle" and once("mania"):
                    self.add("SHUCKLE", "gift (Mania's Shuckle)", mid, "set in C")
                elif cmd == "special" and args[0] == "ChooseStarter" and once("starter"):
                    for sp in starters:
                        self.add(sp, "starter", mid, "5", choice="Hoenn starter")
                elif cmd == "special" and args[0] == "InitRoamer" and once("roam"):
                    level = re.search(r"#define DITTO_ROAMER_LEVEL (\d+)", read("src/roamer.c")).group(1)
                    for sp in roamers:
                        self.add(sp, "roamer (colour chosen)", mid, level, choice="Latias or Latios")
                    if "MAP_SOUTHERN_ISLAND" in read("data/scripts/ditto_mythicals.inc"):
                        # whichever one roams, the lookout on Route 115 leads to the other
                        for sp in roamers:
                            level = re.search(r"seteventmon SPECIES_%s, (\d+)" % sp, read("data/maps/SouthernIsland_Interior/scripts.inc")).group(1)
                            self.add(sp, "static battle (the one that does not roam)", "MAP_ROUTE115", level)
                elif cmd == "special" and args[0] == "GiveEggFromDaycare":
                    leg = self.maps.leg(mid)
                    self.daycare_leg = min(leg, self.daycare_leg or leg)
                elif cmd == "setvar" and len(args) == 2 and args[1].startswith("INGAME_TRADE_"):
                    if args[1] in trades and once("trade", args[1]):
                        give, want = trades[args[1]]
                        self.add(give, "trade for " + want, mid, "trade", needs=[want])
                if cmd in ("finditem", "giveitem", "additem") and args[0].startswith("ITEM_"):
                    self.item(args[0], mid, "given or picked up")
                if cmd == "giveitem" and args[0].startswith("VAR_"):
                    for v in vars_items(lines, args[0]):
                        self.item(v, mid, "sold for coins or given")
                if cmd.startswith("pokemart") and args[0] in self.scripts.blocks:
                    for it in re.findall(r"ITEM_\w+", " ".join(self.scripts.blocks[args[0]])):
                        self.item(it, mid, "sold")
            for b in self.maps.maps[mid].get("bg_events") or []:
                if b.get("type") == "hidden_item":
                    self.item(b["item"], mid, "hidden")
        for name, items in ITEM_CHOICES.items():
            for it in items:
                # the choice binds only Mt. Moon; Pewter's museum hands over the other one after Indigo
                self.item_sources[it] = [(l, m, h, name if m.startswith("MtMoon") else None)
                                         for l, m, h, _ in self.item_sources.get(it, [])]
        for it, (sp, lab) in FOSSILS.items():
            gifts = [s for s in self.sources if s.species == sp and self.maps.name[s.mid] == lab
                     and s.kind == "gift"]
            for g in gifts:
                g.needs += (it,)
                g.kind = "fossil revival (%s)" % it[5:]

    def scan_c(self):
        # Feebas: a special fishing spot on Route 119 (src/wild_encounter.c)
        if "sWildFeebas" in read("src/wild_encounter.c") and "MAP_ROUTE119" in self.maps.reach:
            self.add("FEEBAS", "fishing (hidden spots)", "MAP_ROUTE119", "20-25", repeat=True)
        tv = re.search(r"sPokeOutbreakSpeciesList\[\] = \{(.*?)\n\};", read("src/tv.c"), re.S).group(1)
        for sp, lv, mp in re.findall(r"SPECIES_(\w+),.*?\.level = (\d+),.*?MAP_NUM\((MAP_\w+)\)", tv, re.S):
            if mp in self.maps.reach:
                self.add(sp, "TV swarm", mp, lv, repeat=True)

    def load_decided(self):
        """Homes route.md / design.md give that are not built: {species: (quote, kind)}."""
        out = {}
        route, design = read("docs/ditto/route.md"), read("docs/ditto/design.md")
        sect = route.split("## Legendaries and mythicals")[1].split("\n## ")[0]
        for row in re.findall(r"^\| ([^|]+) \| ([^|]+) \| ([^|]+) \|$", sect, re.M):
            names = [n for n in self.species if re.search(r"\b%s\b" % n.replace("_", "[- ]"), row[0], re.I)]
            if row[0].strip() == "The other Lati":
                names = ["LATIAS", "LATIOS"]
            for n in names:
                out[n] = ("route.md: %s: %s" % (row[0].strip(), row[1].strip()), "legend")
        quote = next(l for l in route.splitlines() if "rival's starter comes as an egg" in l).lstrip("- ")
        quote2 = next(l for l in route.splitlines() if "remaining one comes from the professor" in l).lstrip("- ")
        for n in ("BULBASAUR", "CHARMANDER", "SQUIRTLE", "CHIKORITA", "CYNDAQUIL", "TOTODILE",
                  "TREECKO", "TORCHIC", "MUDKIP"):
            out[n] = ("route.md: %s %s" % (quote, quote2), "starter")
        row = next(l for l in design.splitlines() if l.startswith("| Completeness |"))
        for n in ("OMANYTE", "KABUTO", "LILEEP", "ANORITH"):
            out[n] = ("design.md: " + row.split("|")[2].strip(), "fossil")
        self.trade_quote = "design.md: " + next(
            l for l in design.splitlines() if l.startswith("| Trade evolutions |")).split("|")[2].strip()
        return out


def vars_items(lines, var):
    """Every ITEM_ a variable can hold in a map's scripts (following copyvar)."""
    m = defaultdict(set)
    for _, x in lines:
        g = re.match(r"(?:setvar|copyvar) (VAR_\w+), (ITEM_\w+|VAR_\w+)", x)
        if g:
            m[g.group(1)].add(g.group(2))
    out, todo, seen = set(), [var], set()
    while todo:
        t = todo.pop()
        if t.startswith("ITEM_"):
            out.add(t)
        elif t not in seen:
            seen.add(t)
            todo += m.get(t, ())
    return out


# ------------------------------------------------------------------ solver
MALE_ONLY, FEMALE_ONLY, NO_GENDER = "MON_MALE", "MON_FEMALE", "MON_GENDERLESS"


class Solver:
    """Least earliest-leg fixpoint. free: no exclusive choice used. decided: adds unbuilt decisions."""

    def __init__(self, data, choices=False, decided=False):
        self.d, self.choices, self.with_decided = data, choices, decided
        self.best = {}   # species -> (leg, how, repeatable)
        self.rep = {}    # species -> leg
        parents = defaultdict(list)
        for a, m, p, b in data.evos:
            parents[b].append((a, m, p))
        self.parents = parents
        branches = defaultdict(set)
        for a, m, p, b in data.evos:
            if m != "EVO_LEVEL_SHEDINJA":
                branches[a].add(b)
        self.branches = {a for a, bs in branches.items() if len(bs) > 1}
        self.run()

    def base(self, sp):
        while self.parents.get(sp):
            sp = self.parents[sp][0][0]
        return sp

    def set(self, sp, leg, how, repeat):
        changed = False
        if sp not in self.best or leg < self.best[sp][0]:
            self.best[sp] = (leg, how, repeat)
            changed = True
        if repeat and (sp not in self.rep or leg < self.rep[sp]):
            self.rep[sp] = leg
            changed = True
        return changed

    def item_leg(self, item):
        legs = [l for l, _, _, c in self.d.item_sources.get(item, []) if self.choices or not c]
        for sp, (leg, how, _) in self.best.items():
            if item in self.d.info[sp]["items"] and any(
                    s.species == sp and s.kind.startswith(("wild", "headbutt", "static")) for s in self.d.sources):
                legs.append(leg)
        return min(legs) if legs else None

    def run(self):
        d = self.d
        decided_edges = self.with_decided
        changed = True
        while changed:
            changed = False
            for s in d.sources:
                if s.choice and not self.choices:
                    continue
                legs = [s.leg]
                for n in s.needs:
                    l = self.item_leg(n) if n.startswith("ITEM_") else self.best.get(n, (None,))[0]
                    legs.append(l)
                if None not in legs:
                    changed |= self.set(s.species, max(legs), s.kind, s.repeat)
            if self.with_decided:
                for sp, (quote, kind) in d.decided.items():
                    changed |= self.set(sp, 6 if kind == "legend" else 5, "decided", False)
            for a, m, p, b in d.evos:
                if a not in self.best:
                    continue
                leg, _, repeat = self.best[a]
                if a in self.rep:
                    leg, repeat = self.rep[a], True
                elif a in self.branches and not self.choices:
                    continue  # one copy, several evolutions: a choice
                need = None
                if m == "EVO_ITEM" or (m == "EVO_TRADE_ITEM" and d.trade_usable):
                    need = p
                elif m in ("EVO_TRADE", "EVO_TRADE_ITEM"):
                    if not decided_edges:
                        continue  # link trade only
                elif m == "EVO_BEAUTY":
                    need = "ITEM_POKEBLOCK_CASE"
                if need:
                    il = self.item_leg(need)
                    if il is None:
                        continue
                    leg = max(leg, il)
                changed |= self.set(b, leg, "evolve %s (%s %s)" % (a, m[4:].lower(), p), repeat)
            changed |= self.breed()

    def breed(self):
        d = self.d
        if d.daycare_leg is None:
            return False
        ditto = self.best.get("DITTO", (None,))[0]
        males = defaultdict(list)
        for sp, (leg, _, _) in self.best.items():
            if d.info[sp]["gender"] not in (FEMALE_ONLY, NO_GENDER):
                for g in d.info[sp]["groups"]:
                    males[g].append(leg)
        changed = False
        for sp, (leg, _, _) in list(self.best.items()):
            i = d.info[sp]
            if "NO_EGGS_DISCOVERED" in i["groups"] or "DITTO" in i["groups"]:
                continue
            partners = []
            if ditto is not None:
                partners.append(ditto)
            if i["gender"] not in (MALE_ONLY, NO_GENDER) and sp in self.rep:
                partners += [l for g in i["groups"] for l in males[g]]
            if not partners:
                continue
            egg_leg = max(leg, d.daycare_leg, min(partners))
            eggs = [self.base(sp)]
            incense = {"AZURILL": "ITEM_SEA_INCENSE", "WYNAUT": "ITEM_LAX_INCENSE"}
            if eggs[0] in incense:
                il = self.item_leg(incense[eggs[0]])
                adult = {"AZURILL": "MARILL", "WYNAUT": "WOBBUFFET"}[eggs[0]]
                if il is None:
                    eggs = [adult]
                else:
                    changed |= self.set(adult, egg_leg, "breed " + sp, True)
                    egg_leg = max(egg_leg, il)
            if eggs[0] == "NIDORAN_F":
                eggs.append("NIDORAN_M")
            if eggs[0] == "ILLUMISE":
                eggs.append("VOLBEAT")
            for e in eggs:
                changed |= self.set(e, egg_leg, "breed " + sp, True)
        return changed


class Report:
    def __init__(self):
        self.d = Data()
        self.free = Solver(self.d)
        self.all = Solver(self.d, choices=True)
        self.dec = Solver(self.d, choices=True, decided=True)
        self.status, self.why = {}, {}
        for sp in self.d.species:
            if sp in self.free.best:
                self.status[sp] = "obtainable"
            elif sp in self.dec.best and (sp not in self.all.best or self.decided_for(sp)):
                self.status[sp] = "decided"
            elif sp in self.all.best:
                self.status[sp] = "choice"
            else:
                self.status[sp] = "missing"
            self.why[sp] = self.reason(sp)

    def family_root(self, sp):
        return self.dec.base(sp)

    def decided_for(self, sp):
        """The species (or its family root) has a decided home that would free it."""
        chain = [sp]
        while self.dec.parents.get(chain[-1]):
            chain.append(self.dec.parents[chain[-1]][0][0])
        return any(c in self.d.decided for c in chain)

    def reason(self, sp):
        st = self.status[sp]
        if st == "obtainable":
            return ""
        if st == "decided":
            c = sp
            while c not in self.d.decided and self.dec.parents.get(c):
                a, m, _ = self.dec.parents[c][0]
                if m.startswith("EVO_TRADE") and a in self.all.best:
                    return self.d.trade_quote
                c = a
            note = self.d.decided.get(c, (self.d.trade_quote,))[0]
            if sp in self.all.best:
                note += " (today only through a choice: %s)" % ", ".join(self.choice_names(sp))
            return note
        if st == "choice":
            return "choice: " + ", ".join(self.choice_names(sp))
        bits = []
        for a, m, p in self.dec.parents.get(sp, []):
            if a not in self.all.best:
                bits.append("evolves from %s, which is not obtainable" % a)
            elif m == "EVO_ITEM" and self.all.item_leg(p) is None:
                bits.append("needs %s, which no reachable script, shop, hidden item or wild Pokemon gives" % p)
            elif m == "EVO_BEAUTY":
                bits.append("needs a Pokeblock Case")
            else:
                bits.append("evolves from %s (%s %s), condition not met" % (a, m, p))
        return "; ".join(bits) or "no source in any reachable map"

    def choice_names(self, sp):
        names, seen, todo = set(), set(), [sp]
        while todo:
            c = todo.pop()
            if c in seen:
                continue
            seen.add(c)
            names |= {s.choice for s in self.d.sources if s.species == c and s.choice}
            for a, m, p in self.all.parents.get(c, []):
                todo.append(a)
                if a in self.all.branches:
                    names.add("which evolution of %s (only one copy)" % a)
                if m == "EVO_ITEM":
                    names |= {x[3] for x in self.d.item_sources.get(p, []) if x[3]}
            names |= {x[3] for s in self.d.sources if s.species == c for n in s.needs
                      for x in self.d.item_sources.get(n, []) if x[3]}
            if not names:  # bred from a chosen relative
                how = self.all.best.get(c, (0, ""))[1]
                if how.startswith("breed "):
                    todo.append(how.split()[1])
        return sorted(names) or ["see sources"]

    def lines_for(self, sp):
        out = []
        for s in self.d.sources:
            if s.species == sp:
                extra = " [choice: %s]" % s.choice if s.choice else ""
                out.append("%s: %s Lv %s, leg %d%s" % (s.kind, self.d.maps.name[s.mid], s.level, s.leg, extra))
        for a, m, p in self.all.parents.get(sp, []):
            if a in self.all.best:
                out.append("evolve %s (%s %s)" % (a, m[4:].lower(), p))
        how = self.all.best.get(sp, (0, ""))[1]
        if how.startswith("breed "):
            out.append("%s at the Day-Care" % how)
        return out

    def leg(self, sp):
        for solver in (self.free, self.all, self.dec):
            if sp in solver.best:
                return solver.best[sp][0]
        return None

    def of(self, status):
        return [s for s in self.d.species if self.status[s] == status]


TITLES = [("obtainable", "Obtainable"), ("choice", "Obtainable only through a choice that excludes others"),
          ("decided", "Decided, not built"), ("missing", "Not obtainable")]


def commit():
    head = subprocess.run(["git", "-C", str(REPO), "log", "-1", "--format=%h (%s)"],
                          capture_output=True, text=True).stdout.strip()
    dirty = subprocess.run(["git", "-C", str(REPO), "status", "--porcelain", "--", "data", "src", "include"],
                           capture_output=True, text=True).stdout.strip()
    return head + (" plus uncommitted data changes" if dirty else "")


def print_species(r, sp):
    print("%s: %s, earliest leg %s" % (sp, dict(TITLES)[r.status[sp]], LEGS.get(r.leg(sp), "-")))
    if r.why[sp]:
        print("  " + r.why[sp])
    for l in r.lines_for(sp):
        print("  - " + l)


def markdown(r):
    d = r.d
    print("# Pokédex coverage\n")
    print("Generated by `tools/ditto/check_dex.py --markdown` from commit %s. Re-run it after merging content; "
          "do not edit by hand.\n" % commit())
    print("Limits: map reachability is warps and connections only (no roadblocks, flags, badges or HMs), "
          "story legs are approximate, and a script is assumed to run if its map is reached.\n")
    print("| Result | Species |\n|---|---|")
    for key, title in TITLES:
        print("| %s | %d |" % (title, len(r.of(key))))
    print("| Total | %d |\n" % len(d.species))
    skipped = sorted({"Emerald's own MAP_NAVEL_ROCK_*" if t in EMERALD_NAVEL_ROCK else t for t in TICKET_MAPS})
    print("Ticket-only maps excluded: %s.\n" % ", ".join(skipped))
    for key, title in TITLES[1:]:
        print("## %s\n" % title)
        if not r.of(key):
            print("None. Every species now held back by a choice also has a decided second source "
                  "(see the next list).\n")
            continue
        groups = defaultdict(list)
        for sp in r.of(key):
            groups[r.why[sp]].append(sp)
        print("| Species | Why |\n|---|---|")
        for why, sps in groups.items():
            print("| %s | %s |" % (", ".join(sps), why.replace("|", "/")))
        print()
    print("## Plain options for the ones not obtainable\n")
    print("For Sasha to choose among; none is decided. Each missing family needs one source for its first "
          "stage: a wild-table slot, a gift or egg, a static battle, an in-game trade, a Game Corner or shop "
          "prize, a fossil, or (for a missing item) selling or placing the item.\n")
    print("## Obtainable, with first source\n")
    print("| Species | Earliest leg | One source |\n|---|---|---|")
    for sp in r.of("obtainable"):
        leg = r.free.best[sp][0]
        hits = sorted((s for s in d.sources if s.species == sp and not s.choice), key=lambda s: s.leg)
        if hits and hits[0].leg <= leg:
            s = hits[0]
            src = "%s, %s, Lv %s" % (s.kind, d.maps.name[s.mid], s.level)
        else:
            src = r.free.best[sp][1]
        print("| %s | %s | %s |" % (sp, LEGS[leg], src))


def self_check(r):
    checks, fails = 0, []

    def check(name, cond):
        nonlocal checks
        checks += 1
        if not cond:
            fails.append(name)

    def has(sp, kind, mapname):
        return any(s.species == sp and s.kind.startswith(kind) and r.d.maps.name[s.mid] == mapname
                   for s in r.d.sources)

    st = r.status
    check("386 species", len(r.d.species) == 386)
    check("Zigzagoon wild on Route101", has("ZIGZAGOON", "wild land", "Route101"))
    check("Ditto obtainable", st["DITTO"] == "obtainable")
    check("Lapras gift in Silph Co 7F", has("LAPRAS", "gift", "SilphCo_7F"))
    check("Sudowoodo static", any(s.species == "SUDOWOODO" and s.kind == "static battle" for s in r.d.sources))
    check("Hoenn's first starter is a choice", all(s.choice for s in r.d.sources if s.kind == "starter"))
    check("all nine starters obtainable", all(st[x] == "obtainable" for x in ("BULBASAUR", "CHARMANDER", "SQUIRTLE",
          "CHIKORITA", "CYNDAQUIL", "TOTODILE", "TREECKO", "TORCHIC", "MUDKIP")))
    check("both Mt. Moon fossils: one there, the other from Pewter after Indigo", st["OMANYTE"] == "obtainable" and st["KABUTO"] == "obtainable")
    check("Aerodactyl from Old Amber", st["AERODACTYL"] == "obtainable")
    check("Alakazam evolves by level", st["ALAKAZAM"] == "obtainable")
    check("Abra obtainable", st["ABRA"] == "obtainable")
    check("Steelix from a Metal Coat", st["STEELIX"] == "obtainable")
    check("Mew on Faraway Island", has("MEW", "static battle", "FarawayIsland_Interior"))
    check("Jirachi on the peak above Meteor Falls", has("JIRACHI", "static", "MeteorSummit"))
    check("Lugia in the Whirl Islands, not from Navel Rock", has("LUGIA", "static", "WhirlIslandLugiaChamber")
          and not has("LUGIA", "static", "NavelRock_Bottom"))
    for sp, mapname in (("MEWTWO", "CeruleanCave_B1F"), ("ZAPDOS", "PowerPlant"), ("MOLTRES", "MtEmber_Summit"),
                        ("ARTICUNO", "SeafoamIslands_B4F")):
        check(sp + " static", has(sp, "static", mapname))
    check("Articuno waits for Rock Climb", r.free.best["ARTICUNO"][0] == 4)
    check("Mt. Ember is the first Sevii trip", r.d.maps.leg("MAP_MT_EMBER_SUMMIT") == 2)
    check("Islands 4-7 are the Kanto return", r.d.maps.leg("MAP_FIVE_ISLAND_LOST_CAVE_ROOM1") == 4)
    check("Murkrow in the Lost Cave", has("MURKROW", "wild", "FiveIsland_LostCave_Room1"))
    check("Regirock static", st["REGIROCK"] == "obtainable")
    check("Kyogre and Rayquaza static", st["KYOGRE"] == st["RAYQUAZA"] == "obtainable")
    check("both Lati obtainable", st["LATIAS"] == st["LATIOS"] == "obtainable")
    check("Route tester gives nothing", not any(s.mid == "MAP_LITTLEROOT_TOWN" and s.kind == "gift" for s in r.d.sources))
    check("Ghost Marowak is not a source", not any(s.species == "MAROWAK" and s.kind == "static battle" for s in r.d.sources))
    check("Pichu from breeding or Odd Egg", "PICHU" in r.all.best)
    check("Fire Stone sold in Celadon", any(m == "CeladonCity_DepartmentStore_4F" for _, m, _, _ in r.d.item_sources["ITEM_FIRE_STONE"]))
    check("Arcanine obtainable", st["ARCANINE"] == "obtainable")
    check("Kyogre's sea cave reached", "MAP_UNDERWATER_MARINE_CAVE" in r.d.maps.reach)
    check("Hoenn's Safari Zone is not Kanto's", r.d.maps.leg("MAP_SAFARI_ZONE_NORTHEAST") == 6)
    check("Surskit, Roselia, Meditite have wild spots", all(st[x] == "obtainable" for x in ("SURSKIT", "ROSELIA", "MEDITITE")))
    check("Day-Care works", r.d.daycare_leg == 1)
    for f in fails:
        print("FAIL:", f)
    print("%d/%d checks passed" % (checks - len(fails), checks))
    return 1 if fails else 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--species")
    ap.add_argument("--missing", action="store_true")
    ap.add_argument("--markdown", action="store_true")
    ap.add_argument("--self-check", action="store_true")
    args = ap.parse_args()
    r = Report()
    if args.self_check:
        sys.exit(self_check(r))
    if args.species:
        sp = args.species.upper().replace("SPECIES_", "")
        if sp not in r.d.species:
            sys.exit("unknown species " + sp)
        print_species(r, sp)
        return
    if args.markdown:
        markdown(r)
        return
    print("Commit: " + commit())
    for key, title in TITLES:
        if args.missing and key == "obtainable":
            continue
        print("\n== %s (%d) ==" % (title, len(r.of(key))))
        for sp in r.of(key):
            print_species(r, sp)


if __name__ == "__main__":
    main()
