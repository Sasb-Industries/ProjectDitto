-- Area 7, Cinnabar's fossil lab: hand the scientist the Helix Fossil and the Old Amber; each is revived
-- only after the player has walked out and back into the lab entrance, as a Lv 50 gift (the top of this
-- area's wild band). One fossil at a time; with the Old Amber and a Mt. Moon fossil done he is finished.
test(function()
    ka7Start(6)
    ka5FastText()
    giveitem(C.ITEM_HELIX_FOSSIL, 1)
    giveitem(C.ITEM_OLD_AMBER, 1)
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM, 12, 5)
    face(KEY.UP); step(KEY.UP)
    interact()
    shot("ka7_fossil_1_intro")
    -- intro (2 pages + question), then the Helix offer: YES
    for _ = 1, 12 do hold(KEY.A, 4); wait(60) end
    wait(100)
    shot("ka7_fossil_2_after")
    expect(ka7Count(C.ITEM_HELIX_FOSSIL) == 0 and ka7Count(C.ITEM_OLD_AMBER) == 1,
        "the Helix Fossil was handed over (one at a time), the Old Amber kept")
    expect(var(C.VAR_KANTO_STORY_FOSSIL_STATE) == 1 and var(C.VAR_KANTO_STORY_FOSSIL_WHICH) == 1,
        "state is 'reviving', which fossil is Helix")
    -- talking again: still reviving
    dismiss(40)
    face(KEY.UP); interact()
    for _ = 1, 6 do hold(KEY.A, 4); wait(40) end
    dismiss(40)
    expect(ka4PartyMon(2) == nil, "no Pokemon yet")
    -- walk out and back in
    local m = map()
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_LAB_ENTRANCE, 5, 5)
    expect(var(C.VAR_KANTO_STORY_FOSSIL_STATE) == 2, "entering the lab entrance makes it ready")
    warp(C.MAP_CINNABAR_ISLAND_POKEMON_LAB_EXPERIMENT_ROOM, 12, 5)
    face(KEY.UP); step(KEY.UP)
    interact()
    for _ = 1, 3 do hold(KEY.A, 4); wait(60) end
    wait(120)
    shot("ka7_fossil_3_nickname")
    hold(KEY.B, 4); wait(60) -- NO to the nickname
    dismiss(40)
    local sp, lv = ka4PartyMon(2)
    expect(sp == C.SPECIES_OMANYTE and lv == 50, "Omanyte, Lv 50, is in the party (species " .. tostring(sp) .. ", Lv " .. tostring(lv) .. ")")
    expect(flag(C.FLAG_KANTO_STORY_REVIVED_HELIX) and var(C.VAR_KANTO_STORY_FOSSIL_STATE) == 0, "revived flag set, machine free")
    shot("ka7_fossil_4_done")
end)
