-- The authored teams of FALKNER, MORTY and CLAIR, read from the enemy party in real battles.
MAX_FRAMES = 60 * 60 * 20

test(function()
    newgame()
    klegjbParty("FALKNER1", {
        {"NOCTOWL", 56, nil, {"PSYCHIC", "SHADOW_BALL", "AERIAL_ACE", "HYPNOSIS"}},
        {"DODRIO", 56, nil, {"DRILL_PECK", "BODY_SLAM", "STEEL_WING", "FAINT_ATTACK"}},
        {"SKARMORY", 57, "SITRUS_BERRY", {"DRILL_PECK", "STEEL_WING", "ROCK_SLIDE", "SPIKES"}},
        {"PIDGEOT", 58, "SHARP_BEAK", {"AERIAL_ACE", "DOUBLE_EDGE", "STEEL_WING", "MUD_SLAP"}},
    })
    klegjbParty("MORTY1", {
        {"MISDREAVUS", 60, nil, {"SHADOW_BALL", "PSYBEAM", "THUNDERBOLT", "CONFUSE_RAY"}},
        {"BANETTE", 61, nil, {"SHADOW_PUNCH", "FAINT_ATTACK", "THUNDERBOLT", "WILL_O_WISP"}},
        {"DUSCLOPS", 61, "LEFTOVERS", {"SHADOW_PUNCH", "ICE_PUNCH", "EARTHQUAKE", "WILL_O_WISP"}},
        {"HAUNTER", 62, nil, {"SHADOW_BALL", "SLUDGE_BOMB", "THUNDERBOLT", "CONFUSE_RAY"}},
        {"GENGAR", 64, "SPELL_TAG", {"SHADOW_BALL", "THUNDERBOLT", "HYPNOSIS", "DREAM_EATER"}},
    })
    klegjbParty("CLAIR1", {
        {"DRAGONAIR", 69, nil, {"DRAGON_BREATH", "SURF", "ICE_BEAM", "THUNDER_WAVE"}},
        {"GYARADOS", 70, nil, {"WATERFALL", "EARTHQUAKE", "BODY_SLAM", "DRAGON_DANCE"}},
        {"LAPRAS", 70, nil, {"SURF", "ICE_BEAM", "THUNDERBOLT", "BODY_SLAM"}},
        {"DRAGONITE", 71, "SITRUS_BERRY", {"DRAGON_CLAW", "EARTHQUAKE", "FIRE_PUNCH", "THUNDER_WAVE"}},
        {"KINGDRA", 72, "LUM_BERRY", {"DRAGON_BREATH", "SURF", "ICE_BEAM", "HYPER_BEAM"}},
    })
end)
