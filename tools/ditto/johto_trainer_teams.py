"""Johto's boss trainers, read by tools/ditto/import_crystal_trainers.py.

*** EVERY TEAM HERE IS A FIRST DRAFT FOR SASHA TO TUNE (written 2026-12-20, not play-tested). ***
Nothing is invented: each team is Crystal's own party (species, order and, where the Pokemon can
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
    "FALKNER1": dict(base="ace", ai=GOOD_AI, bag=[]),
    "BUGSY1": dict(base="ace", ai=GOOD_AI, bag=[]),
    "WHITNEY1": dict(base="ace", ai=GOOD_AI, bag=[]),
    # swap: {species: {Crystal's move: ours}}, applied to whichever of the boss's Pokemon have it.
    # These moves sit on the weak attack stat since the physical/special split.
    "MORTY1": dict(base="ace", ai=GOOD_AI, bag=[], swap={"SPECIES_GENGAR": {"SHADOW_PUNCH": "SHADOW_BALL"}}),
    "CHUCK1": dict(base="ace", ai=GOOD_AI, bag=["FULL_HEAL"]),
    "JASMINE1": dict(base="ace", ai=GOOD_AI, bag=["HYPER_POTION"]),
    "PRYCE1": dict(base="ace", ai=GOOD_AI, bag=["HYPER_POTION"], swap={"SPECIES_PILOSWINE": {"BLIZZARD": "EARTHQUAKE"}}),
    "CLAIR1": dict(base="ace", ai=BEST_AI, bag=["FULL_HEAL", "HYPER_POTION"], swap={"SPECIES_DRAGONITE": {"SURF": "DRAGON_CLAW"}}),
    # ---------------------------------------------------------------- Team Rocket executives
    "EXECUTIVEM_1": dict(base=("fixed", 70), ai=GOOD_AI, bag=[]),  # Radio Tower takeover
    "EXECUTIVEM_2": dict(base=("fixed", 68), ai=GOOD_AI, bag=[]),  # Radio Tower takeover
    "EXECUTIVEM_3": dict(base=("fixed", 68), ai=GOOD_AI, bag=[]),  # Radio Tower takeover
    "EXECUTIVEM_4": dict(base="ace", ai=GOOD_AI, bag=[]),
    "EXECUTIVEF_1": dict(base=("fixed", 69), ai=GOOD_AI, bag=[], swap={"SPECIES_ARBOK": {"SPIT_UP": "BODY_SLAM"}}),  # Radio Tower takeover
    "EXECUTIVEF_2": dict(base="ace", ai=GOOD_AI, bag=[], swap={"SPECIES_ARBOK": {"SPIT_UP": "BODY_SLAM"}}),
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
