// Project Ditto: hand-made trainer parties that no importer generates.
//
// TRAINER_DITTO_GIOVANNI_TOWER: Giovanni in the Radio Tower's top office (design.md, "Giovanni at
// the Radio Tower"). FIRST DRAFT for Sasha: the Viridian Gym team's species (Gen 1 ground types),
// five of them, re-levelled around the Pryce stage (the player has beaten Pryce).
static const struct TrainerMonItemCustomMoves sParty_DittoGiovanniTower[] = {
    {
    .iv = 200,
    .lvl = 66,
    .species = SPECIES_PERSIAN,
    .heldItem = ITEM_NONE,
    .moves = {MOVE_RETURN, MOVE_SHADOW_BALL, MOVE_SLASH, MOVE_BITE},
    },
    {
    .iv = 200,
    .lvl = 66,
    .species = SPECIES_DUGTRIO,
    .heldItem = ITEM_SOFT_SAND,
    .moves = {MOVE_EARTHQUAKE, MOVE_SLASH, MOVE_ROCK_SLIDE, MOVE_AERIAL_ACE},
    },
    {
    .iv = 200,
    .lvl = 68,
    .species = SPECIES_NIDOQUEEN,
    .heldItem = ITEM_NONE,
    .moves = {MOVE_EARTHQUAKE, MOVE_CRUNCH, MOVE_ICE_BEAM, MOVE_BODY_SLAM},
    },
    {
    .iv = 200,
    .lvl = 68,
    .species = SPECIES_NIDOKING,
    .heldItem = ITEM_NONE,
    .moves = {MOVE_EARTHQUAKE, MOVE_SLUDGE_BOMB, MOVE_THUNDERBOLT, MOVE_IRON_TAIL},
    },
    {
    .iv = 200,
    .lvl = 70,
    .species = SPECIES_RHYDON,
    .heldItem = ITEM_SITRUS_BERRY,
    .moves = {MOVE_EARTHQUAKE, MOVE_ROCK_SLIDE, MOVE_MEGAHORN, MOVE_TAKE_DOWN},
    },
};

// SILVER's rematches in the Dragon's Den. FIRST DRAFT for Sasha: the team of Crystal's later
// fights (Sneasel, Golbat, Magneton, Haunter, Kadabra and his starter), fully evolved. The
// first set is at the clair stage (johto_levels.py: its best trainer 70, the rival one above);
// the second, after the player is back in Hoenn, at the postgame stage (84, the rival 85).
static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenChikorita[] = {
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 221,
    .lvl = 69,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 221,
    .lvl = 71,
    .species = SPECIES_MEGANIUM,
    .moves = {MOVE_BODY_SLAM, MOVE_RAZOR_LEAF, MOVE_REFLECT, MOVE_SYNTHESIS},
    },
};

static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenCyndaquil[] = {
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 221,
    .lvl = 69,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 221,
    .lvl = 71,
    .species = SPECIES_TYPHLOSION,
    .moves = {MOVE_FLAMETHROWER, MOVE_SWIFT, MOVE_SMOKESCREEN, MOVE_FLAME_WHEEL},
    },
};

static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenTotodile[] = {
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 221,
    .lvl = 69,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 221,
    .lvl = 70,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 221,
    .lvl = 71,
    .species = SPECIES_FERALIGATR,
    .moves = {MOVE_SURF, MOVE_SLASH, MOVE_BITE, MOVE_SCARY_FACE},
    },
};

static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenLateChikorita[] = {
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 255,
    .lvl = 83,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 255,
    .lvl = 85,
    .species = SPECIES_MEGANIUM,
    .moves = {MOVE_BODY_SLAM, MOVE_RAZOR_LEAF, MOVE_REFLECT, MOVE_SYNTHESIS},
    },
};

static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenLateCyndaquil[] = {
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 255,
    .lvl = 83,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 255,
    .lvl = 85,
    .species = SPECIES_TYPHLOSION,
    .moves = {MOVE_FLAMETHROWER, MOVE_SWIFT, MOVE_SMOKESCREEN, MOVE_FLAME_WHEEL},
    },
};

static const struct TrainerMonNoItemCustomMoves sParty_DittoSilverDenLateTotodile[] = {
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_SNEASEL,
    .moves = {MOVE_SLASH, MOVE_FAINT_ATTACK, MOVE_ICY_WIND, MOVE_SCREECH},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_CROBAT,
    .moves = {MOVE_WING_ATTACK, MOVE_SLUDGE_BOMB, MOVE_BITE, MOVE_CONFUSE_RAY},
    },
    {
    .iv = 255,
    .lvl = 83,
    .species = SPECIES_MAGNETON,
    .moves = {MOVE_THUNDERBOLT, MOVE_TRI_ATTACK, MOVE_THUNDER_WAVE, MOVE_SUPERSONIC},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_GENGAR,
    .moves = {MOVE_SHADOW_BALL, MOVE_THUNDERBOLT, MOVE_CONFUSE_RAY, MOVE_HYPNOSIS},
    },
    {
    .iv = 255,
    .lvl = 84,
    .species = SPECIES_ALAKAZAM,
    .moves = {MOVE_PSYCHIC, MOVE_RECOVER, MOVE_CALM_MIND, MOVE_REFLECT},
    },
    {
    .iv = 255,
    .lvl = 85,
    .species = SPECIES_FERALIGATR,
    .moves = {MOVE_SURF, MOVE_SLASH, MOVE_BITE, MOVE_SCARY_FACE},
    },
};

// The Hoenn rival's last battle (Victory Road). FIRST DRAFT for Sasha: their LILYCOVE team with
// SWELLOW and FLYGON added to make six, at the victory_road stage of hoenn_levels.py (87-89).
static const struct TrainerMonNoItemDefaultMoves sParty_DittoRivalFinalTreecko[] = {
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_SWELLOW,
    },
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_TROPIUS,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_PELIPPER,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_LUDICOLO,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_FLYGON,
    },
    {
    .iv = 200,
    .lvl = 89,
    .species = SPECIES_BLAZIKEN,
    },
};

static const struct TrainerMonNoItemDefaultMoves sParty_DittoRivalFinalTorchic[] = {
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_SWELLOW,
    },
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_TROPIUS,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_LUDICOLO,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_MAGCARGO,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_FLYGON,
    },
    {
    .iv = 200,
    .lvl = 89,
    .species = SPECIES_SWAMPERT,
    },
};

static const struct TrainerMonNoItemDefaultMoves sParty_DittoRivalFinalMudkip[] = {
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_SWELLOW,
    },
    {
    .iv = 200,
    .lvl = 87,
    .species = SPECIES_TROPIUS,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_MAGCARGO,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_PELIPPER,
    },
    {
    .iv = 200,
    .lvl = 88,
    .species = SPECIES_FLYGON,
    },
    {
    .iv = 200,
    .lvl = 89,
    .species = SPECIES_SCEPTILE,
    },
};

// The KIMONO GIRL's last dance (Jirachi's fourth wish). FIRST DRAFT: Crystal's five dancers' Pokémon
// together, a little above Ecruteak's gym ace.
static const struct TrainerMonNoItemDefaultMoves sParty_DittoKimonoWish[] = {
    {
    .iv = 200,
    .lvl = 66,
    .species = SPECIES_VAPOREON,
    },
    {
    .iv = 200,
    .lvl = 66,
    .species = SPECIES_JOLTEON,
    },
    {
    .iv = 200,
    .lvl = 66,
    .species = SPECIES_FLAREON,
    },
    {
    .iv = 200,
    .lvl = 67,
    .species = SPECIES_ESPEON,
    },
    {
    .iv = 200,
    .lvl = 68,
    .species = SPECIES_UMBREON,
    },
};

// Tidal Hollow's two trainers (Sasha, 2026-12-26): only Pokémon the player cannot have met before
// the crossing, in the wild or in a trainer's team. A sailor off a JOHTO ship, and a collector
// from KANTO. tools/ditto/check_crossing_trainers.py checks the "not met before".
static const struct TrainerMonNoItemDefaultMoves sParty_DittoTidalSailor[] = {
    {
    .iv = 60,
    .lvl = 25,
    .species = SPECIES_QWILFISH,
    },
    {
    .iv = 60,
    .lvl = 26,
    .species = SPECIES_MANTINE,
    },
    {
    .iv = 60,
    .lvl = 26,
    .species = SPECIES_QUAGSIRE,
    },
    {
    .iv = 60,
    .lvl = 27,
    .species = SPECIES_OCTILLERY,
    },
};

static const struct TrainerMonNoItemDefaultMoves sParty_DittoTidalPokemaniac[] = {
    {
    .iv = 60,
    .lvl = 26,
    .species = SPECIES_CUBONE,
    },
    {
    .iv = 60,
    .lvl = 26,
    .species = SPECIES_LICKITUNG,
    },
    {
    .iv = 60,
    .lvl = 27,
    .species = SPECIES_HAUNTER,
    },
    {
    .iv = 60,
    .lvl = 28,
    .species = SPECIES_SCYTHER,
    },
};

// Pewter Gym's two added trainers (Sasha, 2026-12-26: Brock and one CAMPER made a weak gym). Levels are
// Brock's stage in tools/ditto/kanto_levels.py: trainers 27 to 30.
static const struct TrainerMonNoItemDefaultMoves sParty_DittoPewterPicnicker[] = {
    {
    .iv = 60,
    .lvl = 28,
    .species = SPECIES_PHANPY,
    },
    {
    .iv = 60,
    .lvl = 28,
    .species = SPECIES_CORSOLA,
    },
    {
    .iv = 60,
    .lvl = 29,
    .species = SPECIES_OMANYTE,
    },
};

static const struct TrainerMonNoItemDefaultMoves sParty_DittoPewterHiker[] = {
    {
    .iv = 60,
    .lvl = 28,
    .species = SPECIES_RHYHORN,
    },
    {
    .iv = 60,
    .lvl = 29,
    .species = SPECIES_NOSEPASS,
    },
    {
    .iv = 60,
    .lvl = 30,
    .species = SPECIES_GRAVELER,
    },
};
