"""Hand-made teams for Kanto's key trainers, read by tools/ditto/import_frlg_trainers.py.

Covers the seven first-visit gym leaders, Giovanni's three fights, the Rocket admins, the
rival's eight fights (three starter variants each), the Elite Four and the champion. Every
other Kanto trainer is derived from FireRed by the importer's rules.

Each entry, keyed by FireRed's trainer constant:
    base   (kind, stage): the level the offsets count from. kind is "ace" (the stage's gym
           ace in tools/ditto/kanto_levels.py) or "trainer_max" (the top of the stage's
           ordinary-trainer range). Default ("ace", the trainer's own stage).
    shift  added to that level (the rival fights one level under the next gym's ace).
    party  (SPECIES, level offset, held item or None, moves); moves is a list of up to four
           MOVE_ names without the prefix, or "auto" to take the moveset from MOVESETS for
           the level the Pokemon ends up at.
    ai     AI flags. bag: items the trainer can use. iv: 0-255 (default 200).
    draft  True for later-leg teams that are first drafts (Viridian Gym, the Elite Four, the
           champion, Sevii admins): rebalance them when that content is built.
The importer checks that every move is legal for the species in Gen 3 (level-up up to its
level, TM/HM, tutor or egg move, through its pre-evolutions) and that the species could
exist at its level. No Fairy moves, no Rock Climb, nothing past Gen 3.

Design rules (project owner): each keeps its FireRed signature Pokemon as the ace at the
stage's gym-ace level and its FireRed TM move; leaders field 4 (Brock, Misty), 5 (Surge,
Erika, Koga) or 6 (Sabrina, Blaine) Pokemon of their type, preferring Kanto species, then
Johto and Hoenn ones; no legendaries; no two leaders share a species.
"""

GOOD_AI = "AI_SCRIPT_CHECK_BAD_MOVE | AI_SCRIPT_TRY_TO_FAINT | AI_SCRIPT_CHECK_VIABILITY"
BEST_AI = GOOD_AI + " | AI_SCRIPT_HP_AWARE"

TEAMS = {
    # ---------------------------------------------------------------- gym leaders, leg 2
    "TRAINER_LEADER_BROCK": dict(ai=GOOD_AI, bag=["SUPER_POTION", "SUPER_POTION"], iv=100, party=[
        ("GRAVELER", -2, "QUICK_CLAW", ["ROCK_TOMB", "MAGNITUDE", "ROLLOUT", "DEFENSE_CURL"]),
        ("SUDOWOODO", -2, "LUM_BERRY", ["ROCK_SLIDE", "LOW_KICK", "FLAIL", "PROTECT"]),
        ("KABUTO", -1, "HARD_STONE", ["ROCK_TOMB", "MUD_SHOT", "AURORA_BEAM", "HARDEN"]),
        ("ONIX", 0, "SITRUS_BERRY", ["ROCK_TOMB", "DIG", "IRON_TAIL", "SCREECH"]),
    ]),
    "TRAINER_LEADER_MISTY": dict(ai=GOOD_AI, bag=["SUPER_POTION", "SUPER_POTION"], iv=100, party=[
        ("SEAKING", -2, "LUM_BERRY", ["WATER_PULSE", "HORN_ATTACK", "FURY_ATTACK", "SUPERSONIC"]),
        ("GOLDUCK", -2, "QUICK_CLAW", ["WATER_PULSE", "CONFUSION", "DISABLE", "SCREECH"]),
        ("VAPOREON", -1, "MYSTIC_WATER", ["WATER_PULSE", "AURORA_BEAM", "BITE", "QUICK_ATTACK"]),
        ("STARMIE", 0, "SITRUS_BERRY", ["WATER_PULSE", "PSYCHIC", "RECOVER", "RAPID_SPIN"]),
    ]),
    "TRAINER_LEADER_LT_SURGE": dict(ai=GOOD_AI, bag=["HYPER_POTION", "FULL_HEAL"], iv=150, party=[
        ("ELECTRODE", -2, None, ["SHOCK_WAVE", "SCREECH", "ROLLOUT", "SELF_DESTRUCT"]),
        ("MAGNETON", -2, "MAGNET", ["SHOCK_WAVE", "SWIFT", "THUNDER_WAVE", "SUPERSONIC"]),
        ("AMPHAROS", -1, "LUM_BERRY", ["THUNDER_PUNCH", "FIRE_PUNCH", "THUNDER_WAVE", "COTTON_SPORE"]),
        ("ELECTABUZZ", -1, "QUICK_CLAW", ["THUNDER_PUNCH", "BRICK_BREAK", "QUICK_ATTACK", "SCREECH"]),
        ("RAICHU", 0, "SITRUS_BERRY", ["SHOCK_WAVE", "IRON_TAIL", "QUICK_ATTACK", "THUNDER_WAVE"]),
    ]),
    "TRAINER_LEADER_ERIKA": dict(ai=GOOD_AI, bag=["HYPER_POTION", "FULL_HEAL"], iv=150, party=[
        ("TANGELA", -2, "LUM_BERRY", ["GIGA_DRAIN", "STUN_SPORE", "SLUDGE_BOMB", "INGRAIN"]),
        ("JUMPLUFF", -2, None, ["LEECH_SEED", "SLEEP_POWDER", "MEGA_DRAIN", "SYNTHESIS"]),
        ("VICTREEBEL", -1, "MIRACLE_SEED", ["RAZOR_LEAF", "SLUDGE_BOMB", "SLEEP_POWDER", "SWORDS_DANCE"]),
        ("BELLOSSOM", -1, None, ["MAGICAL_LEAF", "MOONLIGHT", "STUN_SPORE", "SUNNY_DAY"]),
        ("VILEPLUME", 0, "SITRUS_BERRY", ["GIGA_DRAIN", "PETAL_DANCE", "SLUDGE_BOMB", "STUN_SPORE"]),
    ]),
    "TRAINER_LEADER_KOGA": dict(ai=GOOD_AI, bag=["HYPER_POTION", "HYPER_POTION", "FULL_HEAL"], iv=200, party=[
        ("ARIADOS", -2, None, ["SLUDGE_BOMB", "NIGHT_SHADE", "SPIDER_WEB", "SCARY_FACE"]),
        ("VENOMOTH", -2, "SILVER_POWDER", ["PSYCHIC", "SLUDGE_BOMB", "SLEEP_POWDER", "SILVER_WIND"]),
        ("MUK", -2, "QUICK_CLAW", ["SLUDGE_BOMB", "TOXIC", "MINIMIZE", "THUNDERBOLT"]),
        ("CROBAT", -1, "LUM_BERRY", ["AIR_CUTTER", "BITE", "CONFUSE_RAY", "TOXIC"]),
        ("WEEZING", 0, "SITRUS_BERRY", ["TOXIC", "SLUDGE_BOMB", "FLAMETHROWER", "EXPLOSION"]),
    ]),
    "TRAINER_LEADER_SABRINA": dict(ai=GOOD_AI, bag=["HYPER_POTION", "HYPER_POTION", "FULL_HEAL"], iv=200, party=[
        ("MR_MIME", -2, None, ["PSYCHIC", "REFLECT", "LIGHT_SCREEN", "THUNDERBOLT"]),
        ("HYPNO", -2, "LUM_BERRY", ["PSYCHIC", "HYPNOSIS", "FIRE_PUNCH", "SHADOW_BALL"]),
        ("XATU", -2, None, ["PSYCHIC", "AERIAL_ACE", "CONFUSE_RAY", "NIGHT_SHADE"]),
        ("GIRAFARIG", -1, "QUICK_CLAW", ["CRUNCH", "PSYBEAM", "AGILITY", "THUNDERBOLT"]),
        ("GARDEVOIR", -1, "TWISTED_SPOON", ["PSYCHIC", "THUNDERBOLT", "HYPNOSIS", "DOUBLE_TEAM"]),
        ("ALAKAZAM", 0, "SITRUS_BERRY", ["PSYCHIC", "CALM_MIND", "RECOVER", "SHADOW_BALL"]),
    ]),
    "TRAINER_LEADER_BLAINE": dict(ai=GOOD_AI, bag=["HYPER_POTION", "HYPER_POTION", "FULL_HEAL"], iv=220, party=[
        ("MAGCARGO", -3, "LUM_BERRY", ["FLAMETHROWER", "ROCK_SLIDE", "AMNESIA", "YAWN"]),
        ("NINETALES", -2, None, ["FLAMETHROWER", "WILL_O_WISP", "CONFUSE_RAY", "QUICK_ATTACK"]),
        ("RAPIDASH", -2, "QUICK_CLAW", ["FLAMETHROWER", "BOUNCE", "AGILITY", "STOMP"]),
        ("HOUNDOOM", -2, None, ["FLAMETHROWER", "CRUNCH", "FAINT_ATTACK", "ROAR"]),
        ("MAGMAR", -1, "CHARCOAL", ["FIRE_BLAST", "FIRE_PUNCH", "THUNDER_PUNCH", "CONFUSE_RAY"]),
        ("ARCANINE", 0, "SITRUS_BERRY", ["FIRE_BLAST", "EXTREME_SPEED", "BITE", "AERIAL_ACE"]),
    ]),

    # ---------------------------------------------------------------- Giovanni
    # Rocket Hideout (erika stage) and Silph Co. (sabrina stage): one under the next gym's ace.
    "TRAINER_BOSS_GIOVANNI": dict(base=("ace", "erika"), shift=-1, ai=GOOD_AI, bag=["HYPER_POTION"], iv=150, party=[
        ("PERSIAN", -2, None, ["FAINT_ATTACK", "FURY_SWIPES", "BITE", "SCREECH"]),
        ("DUGTRIO", -2, "SOFT_SAND", ["DIG", "SLASH", "SAND_TOMB", "MUD_SLAP"]),
        ("RHYHORN", -1, None, ["ROCK_BLAST", "HORN_DRILL", "STOMP", "SCARY_FACE"]),
        ("MAROWAK", -1, "THICK_CLUB", ["BONEMERANG", "HEADBUTT", "FOCUS_ENERGY", "ROCK_TOMB"]),
        ("KANGASKHAN", 0, "SITRUS_BERRY", ["DIZZY_PUNCH", "BITE", "EARTHQUAKE", "ENDURE"]),
    ]),
    "TRAINER_BOSS_GIOVANNI_2": dict(base=("ace", "sabrina"), shift=-1, ai=GOOD_AI, bag=["HYPER_POTION", "HYPER_POTION"], iv=200, party=[
        ("PERSIAN", -2, None, ["FAINT_ATTACK", "SHADOW_BALL", "BITE", "SCREECH"]),
        ("DUGTRIO", -2, "SOFT_SAND", ["EARTHQUAKE", "SLASH", "SAND_TOMB", "ROCK_SLIDE"]),
        ("KANGASKHAN", -2, None, ["DIZZY_PUNCH", "BITE", "EARTHQUAKE", "ENDURE"]),
        ("RHYDON", -1, "QUICK_CLAW", ["EARTHQUAKE", "ROCK_BLAST", "HORN_DRILL", "SCARY_FACE"]),
        ("NIDOKING", -1, None, ["EARTHQUAKE", "POISON_STING", "THRASH", "THUNDERBOLT"]),
        ("NIDOQUEEN", 0, "SITRUS_BERRY", ["EARTHQUAKE", "BODY_SLAM", "DOUBLE_KICK", "ICE_BEAM"]),
    ]),
    "TRAINER_LEADER_GIOVANNI": dict(base=("ace", "viridian_gym"), ai=BEST_AI, draft=True, iv=255,
                                    bag=["FULL_RESTORE", "FULL_RESTORE"], party=[
        ("DUGTRIO", -2, "SOFT_SAND", ["EARTHQUAKE", "SLASH", "ROCK_SLIDE", "AERIAL_ACE"]),
        ("PERSIAN", -2, "QUICK_CLAW", ["RETURN", "SHADOW_BALL", "SLASH", "IRON_TAIL"]),
        ("KANGASKHAN", -2, None, ["DIZZY_PUNCH", "EARTHQUAKE", "BRICK_BREAK", "FAKE_OUT"]),
        ("NIDOQUEEN", -1, None, ["EARTHQUAKE", "CRUNCH", "ICE_BEAM", "THUNDERBOLT"]),
        ("NIDOKING", -1, "LUM_BERRY", ["EARTHQUAKE", "SLUDGE_BOMB", "FLAMETHROWER", "THUNDERBOLT"]),
        ("RHYDON", 0, "SITRUS_BERRY", ["EARTHQUAKE", "MEGAHORN", "ROCK_SLIDE", "TAKE_DOWN"]),
    ]),

    # ---------------------------------------------------------------- Rocket admins (Five Island)
    "TRAINER_TEAM_ROCKET_ADMIN": dict(base=("trainer_max", "sevii_4567"), ai=GOOD_AI, draft=True, iv=200,
                                      bag=["HYPER_POTION"], party=[
        ("MURKROW", -2, None, ["FAINT_ATTACK", "DRILL_PECK", "NIGHT_SHADE", "PURSUIT"]),
        ("MUK", -2, None, ["SLUDGE_BOMB", "SCREECH", "MINIMIZE", "ROCK_TOMB"]),
        ("ARBOK", -1, None, ["SLUDGE_BOMB", "BITE", "EARTHQUAKE", "IRON_TAIL"]),
        ("VILEPLUME", 0, "SITRUS_BERRY", ["SLUDGE_BOMB", "GIGA_DRAIN", "SLEEP_POWDER", "STUN_SPORE"]),
    ]),
    "TRAINER_TEAM_ROCKET_ADMIN_2": dict(base=("trainer_max", "sevii_4567"), ai=GOOD_AI, draft=True, iv=200,
                                        bag=["HYPER_POTION"], party=[
        ("SNEASEL", -2, None, ["FAINT_ATTACK", "ICE_PUNCH", "SLASH", "METAL_CLAW"]),
        ("CROBAT", -2, None, ["CONFUSE_RAY", "SLUDGE_BOMB", "AIR_CUTTER", "SHADOW_BALL"]),
        ("WEEZING", -1, None, ["SLUDGE_BOMB", "THUNDERBOLT", "EXPLOSION", "SHADOW_BALL"]),
        ("HOUNDOOM", 0, "SITRUS_BERRY", ["FLAMETHROWER", "CRUNCH", "IRON_TAIL", "SHADOW_BALL"]),
    ]),

    # ---------------------------------------------------------------- Elite Four (first drafts)
    "TRAINER_ELITE_FOUR_LORELEI": dict(base=("trainer_max", "indigo"), shift=-3, ai=BEST_AI, draft=True, iv=255,
                                       bag=["FULL_RESTORE", "FULL_RESTORE"], party=[
        ("DEWGONG", -3, None, ["ICE_BEAM", "SURF", "SAFEGUARD", "REST"]),
        ("CLOYSTER", -3, None, ["ICE_BEAM", "SURF", "SPIKES", "PROTECT"]),
        ("PILOSWINE", -2, None, ["BLIZZARD", "EARTHQUAKE", "ROCK_SLIDE", "DOUBLE_EDGE"]),
        ("SLOWBRO", -2, "LUM_BERRY", ["SURF", "PSYCHIC", "ICE_BEAM", "AMNESIA"]),
        ("JYNX", -1, None, ["ICE_BEAM", "PSYCHIC", "LOVELY_KISS", "ATTRACT"]),
        ("LAPRAS", 0, "SITRUS_BERRY", ["ICE_BEAM", "SURF", "THUNDERBOLT", "CONFUSE_RAY"]),
    ]),
    "TRAINER_ELITE_FOUR_BRUNO": dict(base=("trainer_max", "indigo"), shift=-2, ai=BEST_AI, draft=True, iv=255,
                                     bag=["FULL_RESTORE", "FULL_RESTORE"], party=[
        ("STEELIX", -3, None, ["EARTHQUAKE", "IRON_TAIL", "CRUNCH", "ROCK_TOMB"]),
        ("HITMONTOP", -2, None, ["TRIPLE_KICK", "BRICK_BREAK", "DETECT", "ROCK_SLIDE"]),
        ("HITMONCHAN", -2, None, ["SKY_UPPERCUT", "MACH_PUNCH", "ROCK_SLIDE", "COUNTER"]),
        ("HITMONLEE", -2, None, ["HI_JUMP_KICK", "MEGA_KICK", "EARTHQUAKE", "FORESIGHT"]),
        ("POLIWRATH", -1, "LUM_BERRY", ["SURF", "SUBMISSION", "HYPNOSIS", "ICE_BEAM"]),
        ("MACHAMP", 0, "SITRUS_BERRY", ["CROSS_CHOP", "EARTHQUAKE", "ROCK_SLIDE", "BULK_UP"]),
    ]),
    "TRAINER_ELITE_FOUR_AGATHA": dict(base=("trainer_max", "indigo"), shift=-1, ai=BEST_AI, draft=True, iv=255,
                                      bag=["FULL_RESTORE", "FULL_RESTORE"], party=[
        ("MISDREAVUS", -3, None, ["SHADOW_BALL", "PSYCHIC", "THUNDERBOLT", "CONFUSE_RAY"]),
        ("DUSCLOPS", -2, None, ["SHADOW_BALL", "WILL_O_WISP", "CURSE", "ICE_BEAM"]),
        ("CROBAT", -2, None, ["SLUDGE_BOMB", "AIR_CUTTER", "SHADOW_BALL", "CONFUSE_RAY"]),
        ("ARBOK", -2, None, ["SLUDGE_BOMB", "EARTHQUAKE", "GIGA_DRAIN", "GLARE"]),
        ("BANETTE", -1, "LUM_BERRY", ["SHADOW_BALL", "WILL_O_WISP", "THUNDERBOLT", "KNOCK_OFF"]),
        ("GENGAR", 0, "SITRUS_BERRY", ["SHADOW_BALL", "PSYCHIC", "THUNDERBOLT", "HYPNOSIS"]),
    ]),
    "TRAINER_ELITE_FOUR_LANCE": dict(base=("trainer_max", "indigo"), ai=BEST_AI, draft=True, iv=255,
                                     bag=["FULL_RESTORE", "FULL_RESTORE"], party=[
        ("DRAGONAIR", -3, None, ["OUTRAGE", "THUNDERBOLT", "ICE_BEAM", "THUNDER_WAVE"]),
        ("GYARADOS", -2, None, ["HYDRO_PUMP", "DRAGON_DANCE", "EARTHQUAKE", "HYPER_BEAM"]),
        ("AERODACTYL", -2, None, ["ROCK_SLIDE", "EARTHQUAKE", "AERIAL_ACE", "HYPER_BEAM"]),
        ("KINGDRA", -1, None, ["SURF", "ICE_BEAM", "DRAGON_DANCE", "HYPER_BEAM"]),
        ("SALAMENCE", -1, "LUM_BERRY", ["DRAGON_CLAW", "FLAMETHROWER", "EARTHQUAKE", "AERIAL_ACE"]),
        ("DRAGONITE", 0, "SITRUS_BERRY", ["OUTRAGE", "EARTHQUAKE", "ICE_BEAM", "THUNDERBOLT"]),
    ]),
}

# Indigo is fought once (route.md), so the rematch variants are the same draft teams.
for _name in ("LORELEI", "BRUNO", "AGATHA", "LANCE"):
    TEAMS[f"TRAINER_ELITE_FOUR_{_name}_2"] = TEAMS[f"TRAINER_ELITE_FOUR_{_name}"]


# ---------------------------------------------------------------- the rival
# Movesets by species, used by "auto" entries: the last band at or below the level is taken.
MOVESETS = {
    "PIDGEOTTO": [(18, ["WING_ATTACK", "QUICK_ATTACK", "SAND_ATTACK", "WHIRLWIND"])],
    "PIDGEOT": [(36, ["AERIAL_ACE", "QUICK_ATTACK", "FEATHER_DANCE", "WING_ATTACK"]),
                (60, ["AERIAL_ACE", "RETURN", "FEATHER_DANCE", "STEEL_WING"])],
    "RATICATE": [(20, ["HYPER_FANG", "QUICK_ATTACK", "SCARY_FACE", "FOCUS_ENERGY"])],
    "KADABRA": [(16, ["PSYBEAM", "RECOVER", "DISABLE", "REFLECT"]),
                (36, ["PSYCHIC", "RECOVER", "DISABLE", "REFLECT"])],
    "ALAKAZAM": [(40, ["PSYCHIC", "RECOVER", "CALM_MIND", "SHADOW_BALL"]),
                 (60, ["PSYCHIC", "FUTURE_SIGHT", "CALM_MIND", "SHADOW_BALL"])],
    "ARCANINE": [(36, ["FLAMETHROWER", "BITE", "TAKE_DOWN", "ROAR"]),
                 (49, ["FLAMETHROWER", "EXTREME_SPEED", "BITE", "AERIAL_ACE"]),
                 (60, ["OVERHEAT", "EXTREME_SPEED", "CRUNCH", "IRON_TAIL"])],
    "EXEGGUTOR": [(36, ["EGG_BOMB", "CONFUSION", "HYPNOSIS", "LEECH_SEED"]),
                  (45, ["GIGA_DRAIN", "PSYCHIC", "SLEEP_POWDER", "EGG_BOMB"])],
    "GYARADOS": [(20, ["BITE", "DRAGON_RAGE", "LEER", "THRASH"]),
                 (38, ["WATERFALL", "BITE", "TWISTER", "DRAGON_RAGE"]),
                 (50, ["WATERFALL", "DRAGON_DANCE", "EARTHQUAKE", "BITE"]),
                 (60, ["HYDRO_PUMP", "DRAGON_DANCE", "EARTHQUAKE", "HYPER_BEAM"])],
    "RHYDON": [(42, ["EARTHQUAKE", "ROCK_BLAST", "SCARY_FACE", "TAKE_DOWN"]),
               (60, ["EARTHQUAKE", "MEGAHORN", "ROCK_SLIDE", "TAKE_DOWN"])],
    "WARTORTLE": [(16, ["WATER_PULSE", "BITE", "RAPID_SPIN", "PROTECT"])],
    "BLASTOISE": [(36, ["WATER_PULSE", "BITE", "RAPID_SPIN", "PROTECT"]),
                  (45, ["SURF", "BITE", "RAIN_DANCE", "ICE_BEAM"]),
                  (60, ["HYDRO_PUMP", "ICE_BEAM", "EARTHQUAKE", "RAIN_DANCE"])],
    "IVYSAUR": [(16, ["RAZOR_LEAF", "SLEEP_POWDER", "LEECH_SEED", "SWEET_SCENT"])],
    "VENUSAUR": [(32, ["RAZOR_LEAF", "SLEEP_POWDER", "LEECH_SEED", "SLUDGE_BOMB"]),
                 (45, ["GIGA_DRAIN", "SLUDGE_BOMB", "SLEEP_POWDER", "LEECH_SEED"]),
                 (60, ["SOLAR_BEAM", "SUNNY_DAY", "SLUDGE_BOMB", "EARTHQUAKE"])],
    "CHARMELEON": [(16, ["FLAMETHROWER", "AERIAL_ACE", "SCARY_FACE", "SMOKESCREEN"])],
    "CHARIZARD": [(36, ["FLAMETHROWER", "WING_ATTACK", "SLASH", "DRAGON_CLAW"]),
                  (60, ["FIRE_BLAST", "DRAGON_CLAW", "AERIAL_ACE", "EARTHQUAKE"])],
    "HERACROSS": [(1, ["MEGAHORN", "EARTHQUAKE", "BRICK_BREAK", "ROCK_TOMB"])],
    "TYRANITAR": [(55, ["CRUNCH", "EARTHQUAKE", "ROCK_SLIDE", "THUNDERBOLT"])],
}

# The rival's starter and the two Pokemon that cover its weaknesses, per variant (FireRed's
# trios: a Squirtle rival has Growlithe and Exeggcute, and so on). Variant names are
# FireRed's (the rival's own starter).
RIVAL_VARIANTS = {
    "SQUIRTLE": (("WARTORTLE", "BLASTOISE"), "ARCANINE", "EXEGGUTOR"),
    "BULBASAUR": (("IVYSAUR", "VENUSAUR"), "GYARADOS", "ARCANINE"),
    "CHARMANDER": (("CHARMELEON", "CHARIZARD"), "EXEGGUTOR", "GYARADOS"),
}

# Each fight: FireRed's name part, base level (stage whose gym ace is next, shift), whether the
# starter is in its middle or last form, the members (STARTER, A and B are the variant's), bag.
# The rival's team grows from 3 to 6 over the eight fights.
RIVAL_FIGHTS = [
    ("OAKS_LAB", ("ace", "brock"), -2, 0, [("PIDGEOTTO", -2), ("RATICATE", -3), ("STARTER", 0)], []),
    ("ROUTE22_EARLY", ("ace", "brock"), -1, 0, [("PIDGEOTTO", -2), ("KADABRA", -3), ("STARTER", 0)], []),
    ("CERULEAN", ("ace", "misty"), -1, 1, [("PIDGEOTTO", -2), ("KADABRA", -3), ("RATICATE", -3), ("STARTER", 0)], []),
    ("SS_ANNE", ("ace", "surge"), -1, 1, [("PIDGEOT", -3), ("RATICATE", -4), ("KADABRA", -3), ("A", -3), ("STARTER", 0)],
     ["HYPER_POTION"]),
    ("POKEMON_TOWER", ("ace", "erika"), -1, 1, [("PIDGEOT", -2), ("KADABRA", -3), ("A", -2), ("B", -3), ("STARTER", 0)],
     ["HYPER_POTION"]),
    ("SILPH", ("ace", "sabrina"), -1, 1, [("PIDGEOT", -2), ("ALAKAZAM", -3), ("RHYDON", -3), ("A", -1), ("B", -2), ("STARTER", 0)],
     ["HYPER_POTION", "HYPER_POTION"]),
    ("ROUTE22_LATE", ("ace", "viridian_gym"), -1, 1,
     [("PIDGEOT", -3), ("ALAKAZAM", -2), ("RHYDON", -3), ("A", -2), ("B", -2), ("STARTER", 0)],
     ["FULL_RESTORE", "FULL_RESTORE"]),
]
RIVAL_IV = {"OAKS_LAB": 100, "ROUTE22_EARLY": 100, "CERULEAN": 120, "SS_ANNE": 150, "POKEMON_TOWER": 170,
            "SILPH": 200, "ROUTE22_LATE": 240}


def _rival(fight, base, shift, form, members, bag, variant):
    starter, a, b = RIVAL_VARIANTS[variant]
    party = []
    for species, off in members:
        species = {"STARTER": starter[form], "A": a, "B": b}.get(species, species)
        item = "SITRUS_BERRY" if off == 0 and fight not in ("OAKS_LAB", "ROUTE22_EARLY") else None
        party.append((species, off, item, "auto"))
    return dict(base=base, shift=shift, ai=GOOD_AI, bag=bag, iv=RIVAL_IV[fight], party=party)


for _fight in RIVAL_FIGHTS:
    for _variant in RIVAL_VARIANTS:
        TEAMS[f"TRAINER_RIVAL_{_fight[0]}_{_variant}"] = _rival(*_fight, _variant)

# The champion: the rival at Indigo (first drafts). The rematch variants use FireRed's
# rematch line-up (Heracross and Tyranitar in place of Pidgeot and Rhydon); Indigo is
# fought once here, so they matter only if rematches come back.
for _variant, (_starter, _a, _b) in RIVAL_VARIANTS.items():
    TEAMS[f"TRAINER_CHAMPION_FIRST_{_variant}"] = dict(
        base=("ace", "indigo"), ai=BEST_AI, draft=True, iv=255, bag=["FULL_RESTORE"] * 3, party=[
            ("PIDGEOT", -3, None, "auto"), ("ALAKAZAM", -3, "TWISTED_SPOON", "auto"), ("RHYDON", -3, None, "auto"),
            (_a, -2, "LUM_BERRY", "auto"), (_b, -1, None, "auto"), (_starter[1], 0, "SITRUS_BERRY", "auto")])
    TEAMS[f"TRAINER_CHAMPION_REMATCH_{_variant}"] = dict(
        base=("ace", "indigo"), ai=BEST_AI, draft=True, iv=255, bag=["FULL_RESTORE"] * 3, party=[
            ("HERACROSS", -3, None, "auto"), ("ALAKAZAM", -3, "TWISTED_SPOON", "auto"), ("TYRANITAR", -3, None, "auto"),
            (_a, -2, "LUM_BERRY", "auto"), (_b, -1, None, "auto"), (_starter[1], 0, "SITRUS_BERRY", "auto")])
