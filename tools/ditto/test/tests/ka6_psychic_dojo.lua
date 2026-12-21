-- Mr. Psychic gives TM29 once; the Fighting Dojo's master is a battle, and the player may take
-- HITMONLEE or HITMONCHAN (one only), at level 47.
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    -- Mr. Psychic
    clearflag(C.FLAG_KANTO_GOT_TM29_FROM_MR_PSYCHIC)
    warp(C.MAP_SAFFRON_CITY_MR_PSYCHICS_HOUSE, 4, 6)
    expect(talkto(7, 4), "reached MR. PSYCHIC (" .. where() .. ")")
    dismiss()
    expect(ka4Count(C.ITEM_TM29) == 1 and flag(C.FLAG_KANTO_GOT_TM29_FROM_MR_PSYCHIC), "got TM29 (" .. ka4Count(C.ITEM_TM29) .. ")")
    expect(talkto(7, 4), "talked again")
    dismiss()
    expect(ka4Count(C.ITEM_TM29) == 1, "no second TM29")

    -- the Dojo: the master. The only way past him is the two tiles beside him, where a trigger
    -- turns him to face the player; he sees two tiles, so he always fights.
    clearparty()
    ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    clearflag(ka4Flag("TRAINER_KANTO_BLACK_BELT_KOICHI"))
    clearflag(C.FLAG_KANTO_GOT_HITMON_FROM_DOJO)
    setvar(C.VAR_KANTO_STORY_DOJO_SCENE, 0)
    warp(C.MAP_SAFFRON_CITY_DOJO, 5, 9)
    for _ = 1, 4 do step(KEY.UP) end  -- the fourth step is onto the trigger at (5, 5)
    wait(60)
    shot("ka6_dojo_master")
    expect(ka4Fight(), "beat the KARATE MASTER (" .. where() .. ")")
    for _ = 1, 40 do
        if hascontrol() then break end
        hold(KEY.B, 4); wait(14)
    end
    expect(flag(ka4Flag("TRAINER_KANTO_BLACK_BELT_KOICHI")), "the master counts as beaten")
    face(KEY.UP)
    interact()
    shot("ka6_dojo_choose")
    dismiss()

    -- take HITMONCHAN (the ball at (7, 3)), nickname declined
    expect(go(7, 4), "walked to HITMONCHAN's ball (" .. where() .. ")")
    face(KEY.UP)
    interact()
    wait(100)
    shot("ka6_dojo_hitmonchan")
    advance()  -- answers YES, then NO to the nickname with B below
    local species, level
    for _ = 1, 20 do
        species, level = ka4PartyMon(2)
        if species then break end
        wait(10)
    end
    expect(species == C.SPECIES_HITMONCHAN and level == 47, "got HITMONCHAN Lv 47 (" .. tostring(species) .. "/" .. tostring(level) .. ")")
    dismiss()
    expect(flag(C.FLAG_KANTO_GOT_HITMON_FROM_DOJO), "the Hitmon flag is set")

    -- the other ball now refuses
    expect(go(5, 4), "walked to HITMONLEE's ball (" .. where() .. ")")
    face(KEY.UP)
    interact()
    shot("ka6_dojo_greedy")
    dismiss()
    expect(ka4PartyMon(3) == nil, "no second Hitmon")
end)
