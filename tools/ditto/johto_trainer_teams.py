"""Johto's boss trainers, read by tools/ditto/import_crystal_trainers.py.

*** EVERY TEAM HERE IS A FIRST DRAFT FOR SASHA TO TUNE (written 2026-12-20, not play-tested). ***
The leaders and Rocket executives are authored (`party`, docs/ditto/legacy_build.md part 7).
Every other team is Crystal's own party (species, order and, where the Pokemon can
legally have them in Gen 3, moves), evolved the way the importer evolves every Johto trainer and
re-levelled so its strongest Pokemon sits at the level given here. The other Pokemon keep their
distance below it. The two numbers to question first: how many Pokemon the leaders field (Crystal's
two to four; Kanto's leaders field four to six) and which level each boss gets.

Each entry is keyed by Crystal's trainer constant (FALKNER1, RIVAL1_1_CHIKORITA...):
    base   where the strongest Pokemon's level comes from, relative to the trainer's stage in
           tools/ditto/johto_levels.py:
               "ace"          the stage's gym ace (the leaders, the Rocket executives)
               "trainer_max"  the top of the stage's ordinary-trainer range (the rival)
               ("fixed", n)   exactly n (Red, "level 100, set where he is scripted")
           A stage with no gym ace (the first stage and the postgame) falls back to
           "trainer_max".
    shift  added to that level (default 0).
    stage  overrides the stage of the map that uses the trainer (default: that map's stage).
    party  an authored team that replaces Crystal's: (SPECIES, level offset from the level
           above, held item or None, four MOVE_ names), the ace last at offset 0. Species are
           taken as written (no evolving); the importer refuses a move the species cannot
           learn in Gen 3, a one-hit KO move and a level the species cannot have.
    ai     Emerald AI flags, from Crystal's class attributes. bag: items the trainer can use.
    iv     0-255 (default: Crystal's class DVs, converted).
    verbatim  keep Crystal's species (no level evolution) and moves (no outgrown-move swaps).
The importer checks every move is legal for its species in Gen 3 (otherwise the Pokemon uses its
default level-up moves) and that each species could exist at its level.

Not here: Crystal's own Elite Four, Lance, Koga, Will, Karen, Bruno and Blue (Indigo Plateau and
the Kanto gyms are FireRed's), Crystal's Kanto leaders, and the rival's later fights (Victory Road,
Mt. Moon and the Indigo plateau, which this game does not use).
"""

GOOD_AI = "AI_SCRIPT_CHECK_BAD_MOVE | AI_SCRIPT_TRY_TO_FAINT | AI_SCRIPT_CHECK_VIABILITY"
BEST_AI = GOOD_AI + " | AI_SCRIPT_HP_AWARE"

_RIVAL_SWAP = {"SPECIES_MAGNETON": {"SPARK": "THUNDERBOLT"}, "SPECIES_FERALIGATR": {"HYDRO_PUMP": "WATERFALL"},
               "SPECIES_TYPHLOSION": {"FLAME_WHEEL": "FIRE_BLAST"}}
_RIVAL = dict(base="trainer_max", shift=1, ai=GOOD_AI, bag=[], swap=_RIVAL_SWAP)

BOSSES = {
    # ---------------------------------------------------------------- gym leaders
    "FALKNER1": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("NOCTOWL", -2, None, ["PSYCHIC", "SHADOW_BALL", "AERIAL_ACE", "HYPNOSIS"]),
        ("DODRIO", -2, None, ["DRILL_PECK", "BODY_SLAM", "STEEL_WING", "FAINT_ATTACK"]),
        ("SKARMORY", -1, "SITRUS_BERRY", ["DRILL_PECK", "STEEL_WING", "ROCK_SLIDE", "SPIKES"]),
        ("PIDGEOT", 0, "SHARP_BEAK", ["AERIAL_ACE", "DOUBLE_EDGE", "STEEL_WING", "MUD_SLAP"]),
    ]),
    "BUGSY1": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("LEDIAN", -2, None, ["SILVER_WIND", "THUNDER_PUNCH", "GIGA_DRAIN", "REFLECT"]),
        ("FORRETRESS", -2, None, ["EARTHQUAKE", "ROCK_SLIDE", "PIN_MISSILE", "SPIKES"]),
        ("HERACROSS", -1, "SITRUS_BERRY", ["MEGAHORN", "BRICK_BREAK", "ROCK_SLIDE", "EARTHQUAKE"]),
        ("SCYTHER", 0, "SILVER_POWDER", ["FURY_CUTTER", "AERIAL_ACE", "STEEL_WING", "QUICK_ATTACK"]),
    ]),
    "WHITNEY1": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("CLEFABLE", -2, None, ["MOONBLAST", "FLAMETHROWER", "SHADOW_BALL", "ENCORE"]),
        ("URSARING", -2, "SITRUS_BERRY", ["BODY_SLAM", "EARTHQUAKE", "CRUNCH", "AERIAL_ACE"]),
        ("TAUROS", -1, None, ["BODY_SLAM", "EARTHQUAKE", "IRON_TAIL", "ROCK_TOMB"]),
        ("MILTANK", 0, "LUM_BERRY", ["ROLLOUT", "ATTRACT", "BODY_SLAM", "MILK_DRINK"]),
    ]),
    # swap: {species: {Crystal's move: ours}}, applied to whichever of the boss's Pokemon have it
    # (the rival: these moves sit on the weak attack stat since the physical/special split).
    "MORTY1": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("MISDREAVUS", -4, None, ["SHADOW_BALL", "PSYBEAM", "THUNDERBOLT", "CONFUSE_RAY"]),
        ("BANETTE", -3, None, ["SHADOW_PUNCH", "FAINT_ATTACK", "THUNDERBOLT", "WILL_O_WISP"]),
        ("DUSCLOPS", -3, "LEFTOVERS", ["SHADOW_PUNCH", "ICE_PUNCH", "EARTHQUAKE", "WILL_O_WISP"]),
        ("HAUNTER", -2, None, ["SHADOW_BALL", "SLUDGE_BOMB", "THUNDERBOLT", "CONFUSE_RAY"]),
        ("GENGAR", 0, "SPELL_TAG", ["SHADOW_BALL", "THUNDERBOLT", "HYPNOSIS", "DREAM_EATER"]),
    ]),
    "CHUCK1": dict(base="ace", ai=GOOD_AI, bag=["FULL_HEAL"], party=[
        ("HITMONTOP", -3, None, ["BRICK_BREAK", "ROCK_SLIDE", "EARTHQUAKE", "MACH_PUNCH"]),
        ("PRIMEAPE", -3, None, ["CROSS_CHOP", "ROCK_SLIDE", "ICE_PUNCH", "EARTHQUAKE"]),
        ("SUDOWOODO", -2, None, ["ROCK_SLIDE", "BRICK_BREAK", "THUNDER_PUNCH", "EARTHQUAKE"]),
        ("HERACROSS", -1, "SITRUS_BERRY", ["MEGAHORN", "BRICK_BREAK", "ROCK_SLIDE", "SWORDS_DANCE"]),
        ("POLIWRATH", 0, "BLACK_BELT", ["DYNAMIC_PUNCH", "WATERFALL", "ICE_PUNCH", "HYPNOSIS"]),
    ]),
    "JASMINE1": dict(base="ace", ai=GOOD_AI, bag=["HYPER_POTION"], party=[
        ("SKARMORY", -3, None, ["DRILL_PECK", "STEEL_WING", "ROCK_SLIDE", "TAUNT"]),
        ("MAGNETON", -3, None, ["THUNDERBOLT", "TRI_ATTACK", "SHOCK_WAVE", "THUNDER_WAVE"]),
        ("FORRETRESS", -2, None, ["EARTHQUAKE", "ROCK_SLIDE", "PIN_MISSILE", "SPIKES"]),
        ("SCIZOR", -1, "SITRUS_BERRY", ["STEEL_WING", "AERIAL_ACE", "SLASH", "SWORDS_DANCE"]),
        ("STEELIX", 0, "METAL_COAT", ["IRON_TAIL", "EARTHQUAKE", "ROCK_SLIDE", "CRUNCH"]),
    ]),
    "PRYCE1": dict(base="ace", ai=GOOD_AI, bag=["HYPER_POTION"], party=[
        ("CLOYSTER", -3, None, ["SURF", "ICE_BEAM", "ICICLE_SPEAR", "SPIKES"]),
        ("SNEASEL", -2, None, ["ICE_PUNCH", "FAINT_ATTACK", "BRICK_BREAK", "AERIAL_ACE"]),
        ("JYNX", -2, None, ["ICE_BEAM", "PSYCHIC", "SHADOW_BALL", "LOVELY_KISS"]),
        ("DEWGONG", -1, "SITRUS_BERRY", ["SURF", "ICE_BEAM", "BODY_SLAM", "ENCORE"]),
        ("PILOSWINE", 0, "NEVER_MELT_ICE", ["EARTHQUAKE", "ICICLE_SPEAR", "ROCK_SLIDE", "BODY_SLAM"]),
    ]),
    "CLAIR1": dict(base="ace", ai=BEST_AI, bag=["FULL_HEAL", "HYPER_POTION"], party=[
        ("DRAGONAIR", -3, None, ["DRAGON_BREATH", "SURF", "ICE_BEAM", "THUNDER_WAVE"]),
        ("GYARADOS", -2, None, ["WATERFALL", "EARTHQUAKE", "BODY_SLAM", "DRAGON_DANCE"]),
        ("LAPRAS", -2, None, ["SURF", "ICE_BEAM", "THUNDERBOLT", "BODY_SLAM"]),
        ("DRAGONITE", -1, "SITRUS_BERRY", ["DRAGON_CLAW", "EARTHQUAKE", "FIRE_PUNCH", "THUNDER_WAVE"]),
        ("KINGDRA", 0, "LUM_BERRY", ["DRAGON_BREATH", "SURF", "ICE_BEAM", "HYPER_BEAM"]),
    ]),
    # ---------------------------------------------------------------- Team Rocket executives
    "EXECUTIVEM_1": dict(base=("fixed", 70), ai=GOOD_AI, bag=[], party=[
        ("WEEZING", -2, None, ["SLUDGE_BOMB", "THUNDERBOLT", "FLAMETHROWER", "WILL_O_WISP"]),
        ("MUK", -2, None, ["SLUDGE_BOMB", "BRICK_BREAK", "SHADOW_PUNCH", "THUNDER_PUNCH"]),
        ("TAUROS", -1, None, ["BODY_SLAM", "EARTHQUAKE", "ROCK_TOMB", "IRON_TAIL"]),
        ("HOUNDOOM", 0, "SITRUS_BERRY", ["FLAMETHROWER", "CRUNCH", "SLUDGE_BOMB", "TAUNT"]),
    ]),  # Radio Tower takeover
    "EXECUTIVEM_2": dict(base=("fixed", 68), ai=GOOD_AI, bag=[], party=[
        ("FORRETRESS", -2, None, ["EARTHQUAKE", "ROCK_SLIDE", "EXPLOSION", "SPIKES"]),
        ("MAGCARGO", -1, None, ["FLAMETHROWER", "ROCK_SLIDE", "EARTHQUAKE", "YAWN"]),
        ("CROBAT", 0, "SITRUS_BERRY", ["SLUDGE_BOMB", "AERIAL_ACE", "BITE", "CONFUSE_RAY"]),
    ]),  # Radio Tower takeover
    "EXECUTIVEM_3": dict(base=("fixed", 68), ai=GOOD_AI, bag=[], party=[
        ("MUK", -2, None, ["SLUDGE_BOMB", "BRICK_BREAK", "SHADOW_PUNCH", "ROCK_TOMB"]),
        ("NIDOQUEEN", -1, None, ["EARTHQUAKE", "SLUDGE_BOMB", "ICE_BEAM", "BODY_SLAM"]),
        ("NIDOKING", -1, None, ["EARTHQUAKE", "THUNDERBOLT", "SLUDGE_BOMB", "BRICK_BREAK"]),
        ("WEEZING", 0, "SITRUS_BERRY", ["SLUDGE_BOMB", "FLAMETHROWER", "THUNDERBOLT", "EXPLOSION"]),
    ]),  # Radio Tower takeover
    "EXECUTIVEM_4": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("CROBAT", -2, None, ["SLUDGE_BOMB", "AERIAL_ACE", "BITE", "CONFUSE_RAY"]),
        ("WEEZING", -2, None, ["SLUDGE_BOMB", "FLAMETHROWER", "THUNDERBOLT", "HAZE"]),
        ("HOUNDOOM", -1, None, ["FLAMETHROWER", "CRUNCH", "SHADOW_BALL", "TAUNT"]),
        ("RATICATE", 0, "SITRUS_BERRY", ["HYPER_FANG", "BITE", "DIG", "FLAME_WHEEL"]),
    ]),
    "EXECUTIVEF_1": dict(base=("fixed", 69), ai=GOOD_AI, bag=[], party=[
        ("ARBOK", -1, None, ["POISON_FANG", "EARTHQUAKE", "ROCK_SLIDE", "GLARE"]),
        ("PERSIAN", -1, None, ["FAKE_OUT", "BODY_SLAM", "SHADOW_BALL", "BITE"]),
        ("VILEPLUME", 0, None, ["SLUDGE_BOMB", "GIGA_DRAIN", "DAZZLING_GLEAM", "SLEEP_POWDER"]),
        ("MURKROW", 0, "LUM_BERRY", ["DRILL_PECK", "FAINT_ATTACK", "STEEL_WING", "HAZE"]),
    ]),  # Radio Tower takeover
    "EXECUTIVEF_2": dict(base="ace", ai=GOOD_AI, bag=[], party=[
        ("ARBOK", -2, None, ["POISON_FANG", "EARTHQUAKE", "ROCK_SLIDE", "GLARE"]),
        ("PERSIAN", -2, None, ["FAKE_OUT", "BODY_SLAM", "SHADOW_BALL", "BITE"]),
        ("VILEPLUME", -2, None, ["SLUDGE_BOMB", "GIGA_DRAIN", "DAZZLING_GLEAM", "SLEEP_POWDER"]),
        ("MURKROW", 0, "LUM_BERRY", ["DRILL_PECK", "FAINT_ATTACK", "STEEL_WING", "HAZE"]),
    ]),
    # ---------------------------------------------------------------- the rival, first four fights
    # (three starter variants each; one under the stage's best ordinary trainer plus one)
    **{f"RIVAL1_{n}_{s}": dict(_RIVAL) for n in (1, 2, 3, 4) for s in ("CHIKORITA", "CYNDAQUIL", "TOTODILE")},
    # The Goldenrod Underground fight comes during the takeover, so it sits in that band.
    **{f"RIVAL1_3_{s}": dict(_RIVAL, swap=dict(_RIVAL_SWAP, SPECIES_GENGAR={"SHADOW_PUNCH": "SHADOW_BALL"})) for s in ("CHIKORITA", "CYNDAQUIL", "TOTODILE")},
    **{f"RIVAL1_4_{s}": dict(_RIVAL, base=("fixed", 69), shift=0) for s in ("CHIKORITA", "CYNDAQUIL", "TOTODILE")},
    # ---------------------------------------------------------------- Mt. Silver
    # verbatim: no evolution (his PIKACHU stays one) and no move swaps. all_level: every Pokemon
    # at that level. sets: species -> (held item, moves), replacing Crystal's (Sasha, 2026-12-21);
    # chosen for the Gen 4 physical/special categories.
    "RED1": dict(base=("fixed", 100), ai=BEST_AI, bag=["FULL_RESTORE", "FULL_RESTORE"], verbatim=True,
                 all_level=True, sets={
        "SPECIES_PIKACHU": ("ITEM_LIGHT_BALL", ["THUNDERBOLT", "VOLT_TACKLE", "IRON_TAIL", "BRICK_BREAK"]),
        "SPECIES_ESPEON": ("ITEM_LUM_BERRY", ["PSYCHIC", "SHADOW_BALL", "CALM_MIND", "MORNING_SUN"]),
        "SPECIES_SNORLAX": ("ITEM_LEFTOVERS", ["BODY_SLAM", "EARTHQUAKE", "CURSE", "REST"]),
        "SPECIES_VENUSAUR": ("ITEM_MIRACLE_SEED", ["SLUDGE_BOMB", "GIGA_DRAIN", "EARTHQUAKE", "SLEEP_POWDER"]),
        "SPECIES_CHARIZARD": ("ITEM_CHARCOAL", ["FLAMETHROWER", "DRAGON_CLAW", "EARTHQUAKE", "AERIAL_ACE"]),
        "SPECIES_BLASTOISE": ("ITEM_MYSTIC_WATER", ["SURF", "ICE_BEAM", "EARTHQUAKE", "RAIN_DANCE"]),
    }),
}
