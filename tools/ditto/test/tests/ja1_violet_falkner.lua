-- AREA 1: FALKNER is a real battle. With his trainer unbeaten, talking to him starts the fight
-- (TRAINER_JOHTO_FALKNER1); winning gives the ZEPHYRBADGE, TM51 and marks the gym's two trainers
-- beaten; the gym statue then lists the player. The aide with the Togepi egg then waits at the Center.
test(function()
    ja1Start()
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_FALKNER1")))
    expect(not flag(C.FLAG_BADGE_JOHTO_1_GET), "no badge yet")
    warp(C.MAP_VIOLET_GYM, 5, 14)
    wait(30)
    expect(talkto(5, 1), "reached FALKNER")
    local n = 0
    while not ktrInBattle() and n < 60 do hold(KEY.A, 4); wait(16); n = n + 1 end
    expect(ktrInBattle(), "the battle began")
    local sp, lv = ktrEnemy(1)
    log("FALKNER lead: species " .. tostring(sp) .. " lv " .. tostring(lv))
    shot("ja1_falkner_1_battle")
    klegjbWin()
    ja1Mash("ja1_falkner_2_win", 500, 10)
    expect(flag(C.FLAG_BADGE_JOHTO_1_GET), "ZEPHYRBADGE")
    expect(ja1Count(C.ITEM_TM51) == 1, "TM51 (Mud-Slap)")
    expect(flag(C.FLAG_JOHTO_A1_GOT_TM51), "TM flag")
    shot("ja1_falkner_3_after")
    -- the gym's guide and statue read the badge
    expect(talkto(7, 13), "reached the gym guide")
    wait(30)
    log("guide: " .. keMessage():gsub("\n", " / "))
    expect(keMessage():find("Nice battle", 1, true) ~= nil, "the guide praises the win")
    ja1Mash(nil, 20)
    -- the aide appears in the Pokémon Center
    warp(C.MAP_VIOLET_POKECENTER_1F, 3, 6)
    wait(40)
    expect(not flag(C.FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER), "the aide is out")
    expect(talkto(4, 3), "reached the aide")
    ja1Mash("ja1_falkner_4_aide", 60, 4)
    expect(flag(C.FLAG_JOHTO_A1_GOT_TOGEPI_EGG), "got the Togepi egg")
    expect(ja1PartyCount() == 3, "the egg is in the party (count " .. ja1PartyCount() .. ")")
    expect(flag(C.FLAG_JOHTO_HIDE_ELMS_AIDE_IN_VIOLET_POKEMON_CENTER), "the aide has left")
    shot("ja1_falkner_5_egg")
end)
