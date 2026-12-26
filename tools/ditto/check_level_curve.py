#!/usr/bin/env python3
"""Does a normal player keep up with the levels? (report: docs/ditto/level_curve.md)

Reads what the game builds from (trainers*.h, trainer_parties*.h, species_info.h,
wild_encounters.json, every map's scripts.inc, the level cap table) and adds up the
experience along the authored route. Changes nothing.

    python3 tools/ditto/check_level_curve.py               # boss table and flags
    python3 tools/ditto/check_level_curve.py --markdown    # the tables of the report
    python3 tools/ditto/check_level_curve.py --chart       # docs/ditto/overview/level_curve.png
    python3 tools/ditto/check_level_curve.py --vanilla     # control: Emerald's own Hoenn
    python3 tools/ditto/check_level_curve.py --self-check

The model (assumptions):
- A fainted foe gives floor(expYield * level / 7), then x1.5 (floor) for a trainer's. This
  is Cmd_getexp. The pool is split evenly over the whole team (in the game it goes to
  whoever took part; switching or an Exp. Share moves it around without changing the total).
- No Lucky Egg, no traded-Pokemon bonus, no Exp. Share (which halves and redistributes,
  never adds). No losses, no Day-Care, no Rare Candies, no rematches.
- Every team member starts at level 5 and is Medium Fast (level = cube root of exp). The
  team is the same all game; late joiners are ignored.
- Players: "all" fights every trainer; "60%" gets 60% of the experience of every trainer
  that is not mandatory; "story" fights only the mandatory ones (bosses, and MANDATORY).
- Wild variant: WILD_BATTLES wild battles on every map of the route that has grass, cave
  or water encounters, against that map's table average.
- MANDATORY is a hand list: trainer sight that cannot be walked around is not computed.
- Which maps belong to which leg of the route is SEGMENTS below, a hand list.
"""
import argparse
import json
import re
import sys
from fnmatch import fnmatchcase
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools/ditto"))
import gen_level_cap  # noqa: E402

START_LEVEL = 5
WILD_BATTLES = 5
OPTIONAL_SHARE = 0.6
TRAINER_MODES = {"all": 1.0, "60%": OPTIONAL_SHARE, "story": 0.0}
CHART = REPO / "docs/ditto/overview/level_curve.png"
# Not reached on the route: the Frontier's and Trainer Hill's stand-ins and the TV crew.
EXCLUDED = re.compile(r"^(PHILLIP$|GABBY_AND_TY_|WALLY_VR_[2-5]$)")
EXCLUDED_MAPS = ("BattleFrontier_", "TrainerHill_")


def S(region, key, maps, bosses=(), trainers=()):
    """One leg of the route. maps: patterns. bosses: (label, [trainers]) in order, fought at
    the end of the leg. trainers: extra trainers moved here from another leg's map."""
    return {"region": region, "key": key, "maps": maps.split(), "bosses": list(bosses), "extra": list(trainers)}


def rivals(prefix, suffixes):
    return [f"{prefix}_{s}" for s in suffixes.split()]


HSTART = "TREECKO TORCHIC MUDKIP"
KSTART = "BULBASAUR CHARMANDER SQUIRTLE"
JSTART = "CHIKORITA CYNDAQUIL TOTODILE"
BADGE = {}  # boss label -> the flag beating it sets (for the level cap)


def boss(label, trainers, flag=None):
    if flag:
        BADGE[label] = flag
    return (label, trainers if isinstance(trainers, list) else trainers.split())


SEGMENTS = [
    # ------------------------------------------------------------ Hoenn, badges 1-5
    S("Hoenn", "h1", "LittlerootTown* Route101 OldaleTown* Route102 Route103 PetalburgCity Route104* PetalburgWoods "
      "RustboroCity*", [boss("Roxanne", "ROXANNE_1", "FLAG_BADGE01_GET")]),
    S("Hoenn", "h2", "Route116 RusturfTunnel DewfordTown* Route106 GraniteCave*",
      [boss("Brawly", "BRAWLY_1", "FLAG_BADGE02_GET")]),
    S("Hoenn", "h3", "Route109* SlateportCity* Route110 Route110_TrickHousePuzzle1 MauvilleCity*",
      [boss("Wattson", "WATTSON_1", "FLAG_BADGE03_GET")]),
    S("Hoenn", "h4", "Route117 Route111 Route112 FieryPath Route113 Route114 MeteorFalls_1F* Route115 MtChimney "
      "JaggedPass LavaridgeTown*", [boss("Maxie (Mt. Chimney)", "MAXIE_MT_CHIMNEY"),
                                    boss("Flannery", "FLANNERY_1", "FLAG_BADGE04_GET")]),
    S("Hoenn", "h5", "PetalburgCity_Gym", [boss("Norman", "NORMAN_1", "FLAG_BADGE05_GET")]),
    S("Hoenn", "h5x", "Route105 Route107 Route108 AbandonedShip* Route118 Route134 Route135 TidalHollow_* Route110_TrickHousePuzzle[2-5]"),
    # ------------------------------------------------------------ Kanto, first visit
    S("Kanto", "k1", "Route21_* PalletTown* Route1 ViridianCity* Route22 Route2 Route2_* ViridianForest PewterCity*",
      [boss("Brock", "KANTO_LEADER_BROCK", "FLAG_BADGE_KANTO_1_GET")]),
    S("Kanto", "k2", "Route3 MtMoon_* Route4 Route4_* CeruleanCity*",
      [boss("Misty", "KANTO_LEADER_MISTY", "FLAG_BADGE_KANTO_2_GET")]),
    S("Kanto", "k3", "Route24 Route25* Route5 Route5_* Route6 Route6_* UndergroundPath_*North* UndergroundPath_South* "
      "VermilionCity* SSAnne_* Route11 Route11_* DiglettsCave_*",
      [boss("Rival (S.S. Anne)", rivals("KANTO_RIVAL_SS_ANNE", KSTART)),
       boss("Lt. Surge", "KANTO_LEADER_LT_SURGE", "FLAG_BADGE_KANTO_3_GET")]),
    S("Kanto", "k4", "Route9 Route10* RockTunnel_* LavenderTown* Route8 Route8_* Route7 Route7_* "
      "UndergroundPath_*East* UndergroundPath_*West* CeladonCity* RocketHideout_* PokemonTower_*",
      [boss("Giovanni (Celadon)", "KANTO_BOSS_GIOVANNI"),
       boss("Erika", "KANTO_LEADER_ERIKA", "FLAG_BADGE_KANTO_4_GET")]),
    S("Kanto", "k5", "Route1[2-8] Route1[2-8]_* FuchsiaCity* SafariZone_* Kanto_SafariZone_North",
      [boss("Koga", "KANTO_LEADER_KOGA", "FLAG_BADGE_KANTO_5_GET")]),
    S("Kanto", "k6", "SaffronCity* SilphCo_*",
      [boss("Rival (Silph)", rivals("KANTO_RIVAL_SILPH", KSTART)), boss("Giovanni (Silph)", "KANTO_BOSS_GIOVANNI_2"),
       boss("Sabrina", "KANTO_LEADER_SABRINA", "FLAG_BADGE_KANTO_6_GET")]),
    S("Kanto", "k7", "Route19 Route19_* Route20 SeafoamIslands_* CinnabarIsland* PokemonMansion_* PowerPlant",
      [boss("Blaine", "KANTO_LEADER_BLAINE", "FLAG_BADGE_KANTO_7_GET")]),
    S("Sevii 1-3", "s1", "OneIsland* TwoIsland* ThreeIsland* MtEmber_Exterior MtEmber_Summit* MtEmber_Ember*",
      [boss("Bikers (Three Island)", "KANTO_CUE_BALL_PAXTON")]),
    # ------------------------------------------------------------ Johto
    S("Johto", "j0", "Route26* Route27* TohjoFalls VictoryRoadGate NewBarkTown ElmsLab PlayersHouse* Route29* "
      "Cherrygrove* Route30* Route31 DarkCaveVioletEntrance MrPokemonsHouse",
      [boss("Silver (Cherrygrove)", rivals("JOHTO_RIVAL1_1", JSTART))]),
    S("Johto", "j1", "Violet* SproutTower*", [boss("Falkner", "JOHTO_FALKNER1", "FLAG_BADGE_JOHTO_1_GET")]),
    S("Johto", "j2", "Route32* RuinsOfAlph* UnionCave* Route33 AzaleaGym AzaleaTown AzaleaMart SlowpokeWell*",
      [boss("Bugsy", "JOHTO_BUGSY1", "FLAG_BADGE_JOHTO_2_GET"),
       boss("Silver (Azalea)", rivals("JOHTO_RIVAL1_2", JSTART))]),
    S("Johto", "j3", "IlexForest* Route34* GoldenrodGym GoldenrodCity GoldenrodUnderground Route35* NationalPark* "
      "Route36*", [boss("Whitney", "JOHTO_WHITNEY1", "FLAG_BADGE_JOHTO_3_GET")]),
    S("Johto", "j4", "Route37 Route38* Route39* Ecruteak* BurnedTower* DanceTheater TinTower*",
      [boss("Silver (Burned Tower)", rivals("JOHTO_RIVAL1_3", JSTART)),
       boss("Morty", "JOHTO_MORTY1", "FLAG_BADGE_JOHTO_4_GET")]),
    S("Johto", "j5", "OlivineCity OlivineLighthouse* Route40* Route41 Cianwood* WhirlIsland*",
      [boss("Chuck", "JOHTO_CHUCK1", "FLAG_BADGE_JOHTO_5_GET")]),
    S("Johto", "j6", "OlivineGym", [boss("Jasmine", "JOHTO_JASMINE1", "FLAG_BADGE_JOHTO_6_GET")]),
    S("Johto", "j7", "Route42* Route43* Mahogany* MountMortar* LakeOfRage* TeamRocketBase* WiseTriosRoom",
      [boss("Executive (Rocket base)", "JOHTO_EXECUTIVEM_4"),
       boss("Pryce", "JOHTO_PRYCE1", "FLAG_BADGE_JOHTO_7_GET")]),
    S("Johto", "j8", "RadioTower* GoldenrodUnderground?*",
      [boss("Silver (Underground)", rivals("JOHTO_RIVAL1_4", JSTART)),
       boss("Executives (Radio Tower)", "JOHTO_EXECUTIVEM_1"),
       boss("Giovanni (Radio Tower)", "DITTO_GIOVANNI_TOWER")]),
    S("Johto", "j9", "Route44 Route45 Route46 IcePath* Blackthorn* DragonsDen* DragonShrine",
      [boss("Clair", "JOHTO_CLAIR1", "FLAG_BADGE_JOHTO_8_GET")]),
    # ------------------------------------------------------------ Kanto return
    S("Kanto return", "r1", "ViridianCity_Gym",
      [boss("Giovanni (Viridian)", "KANTO_LEADER_GIOVANNI", "FLAG_BADGE_KANTO_8_GET")]),
    S("Kanto return", "r2", "Route23* Kanto_VictoryRoad_1F VictoryRoad_2F VictoryRoad_3F",
      [boss("Rival (Route 22)", rivals("KANTO_RIVAL_ROUTE22_LATE", KSTART))],
      rivals("KANTO_RIVAL_ROUTE22_LATE", KSTART)),
    S("Kanto return", "i1", "PokemonLeague_LoreleisRoom", [boss("Lorelei", "KANTO_ELITE_FOUR_LORELEI")]),
    S("Kanto return", "i2", "PokemonLeague_BrunosRoom", [boss("Bruno", "KANTO_ELITE_FOUR_BRUNO")]),
    S("Kanto return", "i3", "PokemonLeague_AgathasRoom", [boss("Agatha", "KANTO_ELITE_FOUR_AGATHA")]),
    S("Kanto return", "i4", "PokemonLeague_LancesRoom", [boss("Lance", "KANTO_ELITE_FOUR_LANCE")]),
    S("Kanto return", "i5", "PokemonLeague_ChampionsRoom IndigoPlateau_*",
      [boss("Champion (rival)", rivals("KANTO_CHAMPION_FIRST", KSTART), "FLAG_DITTO_INDIGO_CLEARED")]),
    S("Kanto return", "s4", "FourIsland* FiveIsland* SixIsland* SevenIsland* MtEmber_RubyPath* TrainerTower_*",
      [boss("Rocket admins (Sevii)", "KANTO_TEAM_ROCKET_ADMIN KANTO_TEAM_ROCKET_ADMIN_2")]),
    # ------------------------------------------------------------ Hoenn return
    S("Hoenn return", "f1", "Route119* Route120 FortreeCity*",
      [boss("Shelly (Institute)", "SHELLY_WEATHER_INSTITUTE"),
       boss("Winona", "WINONA_1", "FLAG_BADGE06_GET")]),
    S("Hoenn return", "f2", "Route121* Route122 Route123 MtPyre_* MagmaHideout_*",
      [boss("Maxie (Hideout)", "MAXIE_MAGMA_HIDEOUT")], ["GRUNT_JAGGED_PASS"]),
    S("Hoenn return", "f3", "LilycoveCity* AquaHideout_* Route124*", [boss("Matt", "MATT")]),
    S("Hoenn return", "f4", "Route125 Route126 Route127 MossdeepCity* ShoalCave_*",
      [boss("Tate and Liza", "TATE_AND_LIZA_1", "FLAG_BADGE07_GET"), boss("Maxie (Mossdeep)", "MAXIE_MOSSDEEP")]),
    S("Hoenn return", "f5", "Route128 SeafloorCavern_* SootopolisCity* CaveOfOrigin_* Route110_TrickHousePuzzle6 "
      "SkyPillar_*", [boss("Archie", "ARCHIE"), boss("Juan", "JUAN_1", "FLAG_BADGE08_GET")]),
    S("Hoenn return", "f6", "Route129 Route130 Route131 Route132 Route133 PacifidlogTown* VictoryRoad_1F "
      "VictoryRoad_B1F VictoryRoad_B2F EverGrandeCity Route110_TrickHousePuzzle7",
      [boss("Wally", "WALLY_VR_1")]),
    S("Hoenn return", "l1", "EverGrandeCity_SidneysRoom", [boss("Sidney", "SIDNEY")]),
    S("Hoenn return", "l2", "EverGrandeCity_PhoebesRoom", [boss("Phoebe", "PHOEBE")]),
    S("Hoenn return", "l3", "EverGrandeCity_GlaciasRoom", [boss("Glacia", "GLACIA")]),
    S("Hoenn return", "l4", "EverGrandeCity_DrakesRoom", [boss("Drake", "DRAKE")]),
    S("Hoenn return", "l5", "EverGrandeCity_ChampionsRoom EverGrandeCity_*",
      [boss("Wallace", "WALLACE", "FLAG_SYS_GAME_CLEAR")]),
    # ------------------------------------------------------------ after the credits
    S("After credits", "p", "MeteorFalls_StevensCave Route28* SilverCave* FastShip* SSTidal* Route110_TrickHousePuzzle8 MarineCave_* "
      "TerraCave_* ArtisanCave_*", [boss("Red", "JOHTO_RED1")]),
]

# Trainers that stand on an early map but are fought on a later leg (hoenn_levels.py's
# EARLY_MAP_TRAINERS), and the Rustboro rival, met after Roxanne.
def moved_trainers():
    import hoenn_levels as H
    out = {t: "f2" for t in H.EARLY_MAP_TRAINERS["mt_pyre"]}
    out.update({t: "f6" for t in H.EARLY_MAP_TRAINERS["east_sea"]})
    out.update({t: "h2" for p in ("MAY_RUSTBORO", "BRENDAN_RUSTBORO") for t in rivals(p, HSTART)})
    for seg in SEGMENTS:
        out.update({t: seg["key"] for t in seg["extra"]})
    return out


# Mandatory besides the bosses (hand list: forced by the story in the originals).
MANDATORY = re.compile(
    r"^((MAY|BRENDAN)_(ROUTE_103|ROUTE_110|ROUTE_119)_\w+|GRUNT_(PETALBURG_WOODS|RUSTURF_TUNNEL|MUSEUM_\d|"
    r"MT_CHIMNEY_\d|WEATHER_INST_\d|MT_PYRE_\d|SEAFLOOR_CAVERN_\d|SPACE_CENTER_\d)|TABITHA_\w+|WALLY_MAUVILLE|"
    r"KANTO_RIVAL_(OAKS_LAB|CERULEAN|POKEMON_TOWER)_\w+|KANTO_TEAM_ROCKET_GRUNT_(6|19|20|21)|"
    r"KANTO_BIKER_GOON(_\d)?|JOHTO_EXECUTIVE[MF]_\d|JOHTO_GRUNT[MF]_(1|2|29))$")


# ------------------------------------------------------------------ data

def species_yields():
    text = (REPO / "src/data/pokemon/species_info.h").read_text()
    out = {}
    for m in re.finditer(r"\[(SPECIES_\w+)\] =\s*\{(.*?)\n    \}", text, re.S):
        y = re.search(r"\.expYield = (\d+)", m[2])
        if y:
            out[m[1]] = int(y[1])
    return out


def foe_exp(yield_, level, trainer=True):
    e = yield_ * level // 7
    return e * 150 // 100 if trainer else e


def trainer_parties():
    """{trainer without TRAINER_: [(species, level)]}"""
    parties, out = {}, {}
    for suffix in ("", "_kanto", "_johto", "_ditto"):
        text = (REPO / f"src/data/trainer_parties{suffix}.h").read_text()
        for m in re.finditer(r"\b(sParty_\w+)\[\] = \{(.*?)\n\};", text, re.S):
            mons = []
            for e in re.findall(r"\{[^{}]*?\.lvl = (\d+),[^{}]*?\.species = (SPECIES_\w+)", m[2]):
                mons.append((e[1], int(e[0])))
            parties[m[1]] = mons
    for suffix in ("", "_kanto", "_johto"):
        text = (REPO / f"src/data/trainers{suffix}.h").read_text()
        for m in re.finditer(r"\[TRAINER_(\w+)\] =\s*\{(.*?)\n    \}", text, re.S):
            p = re.search(r"\b(sParty_\w+)\b", m[2])
            if p:
                out[m[1]] = parties[p[1]]
    return out


def map_trainers():
    """{map folder: [trainers its script battles, rematches apart]}"""
    out = {}
    for p in sorted((REPO / "data/maps").glob("*/scripts.inc")):
        name = p.parent.name
        if name.startswith(EXCLUDED_MAPS):
            continue
        for line in p.read_text().split("\n"):
            line = line.split("@")[0]
            m = re.search(r"\btrainerbattle(\w*)\s+(?:TRAINER_BATTLE_\w+,\s*)?TRAINER_(\w+)", line)
            if m and "rematch" not in m[1] and not EXCLUDED.match(m[2]):
                out.setdefault(name, [])
                if m[2] not in out[name]:
                    out[name].append(m[2])
    return out


def variant(t):
    """One key for trainers of which the player meets only one (rival by starter and gender)."""
    t = re.sub(r"^(MAY|BRENDAN)_", "HOENN_RIVAL_", t)
    return re.sub(r"_(TREECKO|TORCHIC|MUDKIP|BULBASAUR|CHARMANDER|SQUIRTLE|CHIKORITA|CYNDAQUIL|TOTODILE)$", "", t)


def map_folders():
    out = {}
    for p in (REPO / "data/maps").glob("*/map.json"):
        out[json.loads(p.read_text())["id"]] = p.parent.name
    return out


def wild_tables():
    """{map folder: {type: (mons, weights)}} for the day land and water tables."""
    data = json.loads((REPO / "src/data/wild_encounters.json").read_text())["wild_encounter_groups"][0]
    rates = {f["type"]: f["encounter_rates"] for f in data["fields"]}
    folders, out = map_folders(), {}
    for e in data["encounters"]:
        name = folders.get(e["map"])
        # AlteringCave has several tables for one map; the first is the one a player meets.
        if not name or name in out:
            continue
        out[name] = {k: (e[k]["mons"], rates[k]) for k in ("land_mons", "water_mons") if k in e}
    return out


def place(patterns_by_seg, name):
    """The segment of a map: an exact name wins, then the first pattern that matches."""
    for seg in patterns_by_seg:
        if name in seg["maps"]:
            return seg["key"]
    for seg in patterns_by_seg:
        if any(fnmatchcase(name, p) for p in seg["maps"]):
            return seg["key"]
    return None


class Route:
    def __init__(self, vanilla=False):
        self.vanilla = vanilla
        self.yields = species_yields()
        self.parties = trainer_parties()
        self.wild = wild_tables()
        self.segments = SEGMENTS
        if vanilla:
            self.segments = [s for s in SEGMENTS if s["region"] in ("Hoenn", "Hoenn return")]
            self.restore_emerald()
        moved = moved_trainers()
        self.trainers = {s["key"]: [] for s in SEGMENTS}
        self.unplaced, seen = [], set()
        for name, names in map_trainers().items():
            for t in names:
                key = moved.get(t) or place(SEGMENTS, name)
                if key is None:
                    self.unplaced.append((name, t))
                elif variant(t) not in seen:
                    seen.add(variant(t))
                    self.trainers[key].append(t)
        self.maps = {}
        for name in self.wild:
            key = place(SEGMENTS, name)
            if key:
                self.maps.setdefault(key, []).append(name)

    def restore_emerald(self):
        """Puts back the levels, species and wild tables hoenn_levels.py replaced."""
        snap = json.loads((REPO / "tools/ditto/hoenn_levels.original.json").read_text())
        text = (REPO / "src/data/trainers.h").read_text()
        for m in re.finditer(r"\[TRAINER_(\w+)\] =\s*\{(.*?)\n    \}", text, re.S):
            p = re.search(r"\b(sParty_\w+)\b", m[2])
            if p and p[1] in snap["parties"]:
                self.parties[m[1]] = [(x["species"], x["lvl"]) for x in snap["parties"][p[1]]]
        folders = map_folders()
        data = json.loads((REPO / "src/data/wild_encounters.json").read_text())["wild_encounter_groups"][0]
        for e in data["encounters"]:
            name = folders.get(e["map"])
            for k in ("land_mons", "water_mons"):
                key = f"{e['base_label']}.{k}"
                if name in self.wild and k in self.wild[name] and key in snap["wild"]:
                    self.wild[name][k] = (snap["wild"][key], self.wild[name][k][1])

    def party_exp(self, t):
        return sum(foe_exp(self.yields[s], lv) for s, lv in self.parties[t])

    def wild_exp(self, key):
        """Expected experience of WILD_BATTLES fights on each wild map of a segment."""
        total = 0
        for name in self.maps.get(key, []):
            table = self.wild[name].get("land_mons") or self.wild[name].get("water_mons")
            if not table:
                continue
            mons, rates = table
            total += WILD_BATTLES * sum(
                r * foe_exp(self.yields[m["species"]], (m["min_level"] + m["max_level"]) / 2 // 1, False)
                for m, r in zip(mons, rates)) / sum(rates)
        return total

    def wild_range(self, key):
        """Grass and cave levels on the leg's maps (surfing levels only if it has neither)."""
        tables = [self.wild[n] for n in self.maps.get(key, [])]
        kind = "land_mons" if any("land_mons" in t for t in tables) else "water_mons"
        levels = [(m["min_level"], m["max_level"]) for t in tables if kind in t for m in t[kind][0]]
        return (min(a for a, _ in levels), max(b for _, b in levels)) if levels else None

    def run(self, mode="60%", size=6, wild=False):
        """[checkpoint dicts] for one player."""
        share = TRAINER_MODES[mode]
        exp = START_LEVEL ** 3 * size
        caps = level_caps()
        cap = caps["0"]
        out, last_wild = [], None
        for seg in self.segments:
            key = seg["key"]
            entry = level_of(exp / size)
            bosses = [(label, [t for t in ts if t in self.parties]) for label, ts in seg["bosses"]]
            boss_names = {variant(t) for _, ts in bosses for t in ts}
            top_trainer = 0
            for t in self.trainers[key]:
                top_trainer = max(top_trainer, max(lv for _, lv in self.parties[t]))
                if variant(t) not in boss_names:
                    exp += self.party_exp(t) * (1.0 if MANDATORY.match(t) else share)
            if wild:
                exp += self.wild_exp(key)
            last_wild = self.wild_range(key) or last_wild
            seg_info = {"seg": key, "region": seg["region"], "entry": entry, "top_trainer": top_trainer,
                        "wild": self.wild_range(key)}
            if not bosses:
                out.append(dict(seg_info, boss=None, team=level_of(exp / size)))
            for label, ts in bosses:
                party = self.parties[ts[0]]
                if label == "Rocket admins (Sevii)":
                    party = [m for t in ts for m in self.parties[t]]
                levels = [lv for _, lv in party]
                team = level_of(exp / size)
                out.append(dict(seg_info, boss=label, team=team, top=max(levels), avg=sum(levels) / len(levels),
                                cap=cap, wild=last_wild, gym=label in BADGE))
                seen = set()
                for t in ts:
                    if t in self.trainers[key] or label != "Rocket admins (Sevii)":
                        if variant(t) not in seen:
                            seen.add(variant(t))
                            exp += self.party_exp(t)
                if label in BADGE and BADGE[label] in caps:
                    cap = max(cap, caps[BADGE[label]])
                exp = min(exp, 100 ** 3 * size)
        return out


def level_of(exp):
    n = 1
    while n < 100 and (n + 1) ** 3 <= exp:
        n += 1
    return n


def level_caps():
    text = (REPO / "src/data/ditto_level_cap.h").read_text()
    return {m[1]: int(m[2]) for m in re.finditer(r"\{(\w+), (\d+)\}", text)}


# ------------------------------------------------------------------ output

PLAYERS = [(m, n) for n in (6, 4) for m in TRAINER_MODES]


def players(route):
    runs = {(m, n): route.run(m, n) for m, n in PLAYERS}
    runs["wild6"] = route.run("60%", 6, True)
    runs["wild4"] = route.run("60%", 4, True)
    return runs


def bosses(run):
    return [c for c in run if c["boss"]]


def flags(run):
    out = []
    rows = bosses(run)
    for c in rows:
        gap = c["team"] - c["top"]
        if abs(gap) > 5:
            out.append(f"{c['boss']}: team {c['team']} against boss {c['top']} ({gap:+d})")
        if c["team"] > c["cap"]:
            out.append(f"{c['boss']}: team {c['team']} is over the cap {c['cap']}")
        if c["wild"]:
            hi = c["wild"][1]
            if hi - c["team"] > 5:
                out.append(f"{c['boss']}: wild Pokemon up to {hi}, team {c['team']}: a catch is much stronger")
            elif c["team"] - hi > 10:
                out.append(f"{c['boss']}: wild Pokemon up to {hi}, team {c['team']}: a catch is much weaker")
    gyms = [c for c in rows if c["gym"]]
    for a, b in zip(gyms, gyms[1:]):
        if abs(b["top"] - a["top"]) > 6:
            out.append(f"step {a['boss']} {a['top']} -> {b['boss']} {b['top']} ({b['top'] - a['top']:+d})")
    for c in run:
        if c["top_trainer"] and c["entry"] - c["top_trainer"] > 5:
            line = f"area {c['seg']}: team enters at {c['entry']}, strongest trainer there {c['top_trainer']}"
            if line not in out:
                out.append(line)
    return out


def table(runs, region):
    rows = ["| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |",
            "|---|---|---|---|---|---|---|---|"]
    base = bosses(runs[("60%", 6)])
    for i, c in enumerate(base):
        if c["region"] != region:
            continue
        t = lambda k: bosses(runs[k])[i]["team"]  # noqa: E731
        wild = f"{c['wild'][0]}-{c['wild'][1]}" if c["wild"] else "-"
        gap = c["team"] - c["top"]
        mark = f"**{gap:+d}**" if abs(gap) > 5 else f"{gap:+d}"
        rows.append(f"| {c['boss']} | {c['top']} / {c['avg']:.0f} | {c['cap']} | {wild} "
                    f"| {t(('all', 6))} / {t(('60%', 6))} / {t(('story', 6))} "
                    f"| {t(('all', 4))} / {t(('60%', 4))} / {t(('story', 4))} "
                    f"| {t('wild6')} / {t('wild4')} | {mark} |")
    return "\n".join(rows)


def chart(runs):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt
    base = bosses(runs[("60%", 6)])
    x = range(len(base))
    fig, ax = plt.subplots(figsize=(17, 8), dpi=110)
    ax.plot(x, [c["top"] for c in base], color="black", lw=2.2, marker="o", ms=4, label="boss's top level")
    ax.plot(x, [c["cap"] for c in base], color="#888888", ls=":", label="disobedience cap")
    for key, color, ls, label in ((("all", 4), "#d62728", "-", "fights all, team of 4"),
                                  (("60%", 4), "#ff7f0e", "-", "60%, team of 4"),
                                  (("all", 6), "#1f77b4", "--", "fights all, team of 6"),
                                  (("60%", 6), "#2ca02c", "-", "60%, team of 6"),
                                  (("story", 6), "#9467bd", "-", "story only, team of 6")):
        ax.plot(x, [c["team"] for c in bosses(runs[key])], color=color, ls=ls, label=label)
    start = 0
    for i in range(1, len(base) + 1):
        if i == len(base) or base[i]["region"] != base[start]["region"]:
            if start:
                ax.axvline(start - 0.5, color="#cccccc", lw=1)
            ax.text((start + i - 1) / 2, 101, base[start]["region"], ha="center", fontsize=9)
            start = i
    ax.set_xticks(list(x))
    ax.set_xticklabels([c["boss"] for c in base], rotation=70, ha="right", fontsize=8)
    ax.set_ylim(0, 105)
    ax.set_ylabel("level")
    ax.set_title("Project Ditto: team level against boss levels (no wild battles)", pad=14)
    ax.grid(axis="y", alpha=0.3)
    ax.legend(loc="lower right", fontsize=8)
    fig.tight_layout()
    fig.savefig(CHART)
    print("wrote", CHART.relative_to(REPO))


# What an Emerald player meets: leader or champion and the level of their strongest.
def vanilla():
    route = Route(vanilla=True)
    runs = players(route)
    print(f"{'boss':22}{'top':>4}  team: all6 60%6 story6 | all4 60%4 story4 | wild6 wild4")
    base = bosses(runs[("60%", 6)])
    for i, c in enumerate(base):
        t = [bosses(runs[k])[i]["team"] for k in PLAYERS]
        w = [bosses(runs[k])[i]["team"] for k in ("wild6", "wild4")]
        print(f"{c['boss']:22}{c['top']:4}  " + "      ".join(f"{v:3}" for v in t + w))


def self_check():
    checks = []

    def ok(cond, what):
        checks.append(cond)
        print(("ok   " if cond else "FAIL ") + what)

    y = species_yields()
    ok(y["SPECIES_POOCHYENA"] == 55 and y["SPECIES_BLISSEY"] == 255, "species exp yields are read")
    ok(foe_exp(55, 2) == 22 and foe_exp(55, 2, False) == 15, "exp formula: 55 * 2 / 7 = 15, x1.5 = 22")
    ok(level_of(125) == 5 and level_of(124) == 4 and level_of(10 ** 7) == 100, "medium fast levels")
    p = trainer_parties()
    ok([lv for _, lv in p["ROXANNE_1"]] == [11, 11, 14], "Roxanne's party is read")
    ok(max(lv for _, lv in p["JOHTO_RED1"]) == 100, "Red's party is read")
    ok(level_caps()["0"] == 26 and level_caps()["FLAG_BADGE_KANTO_7_GET"] == 73, "level cap table is read")
    route = Route()
    ok(not route.unplaced, f"every trainer has a leg of the route {route.unplaced[:8]}")
    missing = [t for s in SEGMENTS for _, ts in s["bosses"] for t in ts if t not in p]
    ok(not missing, f"every boss has a party {missing}")
    stray = [t for s in SEGMENTS for label, ts in s["bosses"]
             if not any(t in route.trainers[s["key"]] for t in ts) for t in ts[:1]]
    ok(not stray, f"every boss stands in its own leg {stray}")
    a, b, c = (bosses(route.run(m, 6)) for m in TRAINER_MODES)
    ok(all(x["team"] >= y_["team"] >= z["team"] for x, y_, z in zip(a, b, c)), "more fights, never a lower level")
    ok(all(x["team"] <= y_["team"] for x, y_ in zip(a, a[1:])), "the team never loses levels")
    v = Route(vanilla=True)
    ok(max(lv for _, lv in v.parties["WALLACE"]) == 58, "the control restores Emerald's Wallace (58)")
    print(f"{sum(checks)}/{len(checks)} checks passed")
    return 0 if all(checks) else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--exp", metavar="TRAINER", help="experience one participant gets for beating a trainer")
    for f in ("markdown", "chart", "vanilla", "self-check"):
        ap.add_argument("--" + f, action="store_true")
    args = ap.parse_args()
    if args.exp:
        r = Route.__new__(Route)
        r.yields, r.parties = species_yields(), trainer_parties()
        return print(r.party_exp(args.exp.removeprefix("TRAINER_")))
    if args.self_check:
        sys.exit(self_check())
    if args.vanilla:
        return vanilla()
    route = Route()
    runs = players(route)
    if args.chart:
        chart(runs)
    if args.markdown:
        for region in dict.fromkeys(s["region"] for s in SEGMENTS):
            print(f"\n### {region}\n\n{table(runs, region)}")
        return
    if args.chart:
        return
    for key in (("60%", 6), ("60%", 4)):
        print(f"\n== {key[0]}, team of {key[1]}")
        for c in bosses(runs[key]):
            print(f"{c['region']:14} {c['boss']:26} team {c['team']:3}  boss {c['top']:3}/{c['avg']:5.1f}  "
                  f"gap {c['team'] - c['top']:+4}  cap {c['cap']:3}  wild {c['wild']}")
        print("\n".join(flags(runs[key])))


if __name__ == "__main__":
    main()
