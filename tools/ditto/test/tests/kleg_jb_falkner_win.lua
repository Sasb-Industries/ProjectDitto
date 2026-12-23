-- FALKNER's authored team fought to the end by a strong lead: ZEPHYRBADGE and TM51.
MAX_FRAMES = 60 * 60 * 20

test(function()
    ja1Start()
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_FALKNER1")))
    warp(C.MAP_VIOLET_GYM, 5, 14)
    wait(30)
    expect(talkto(5, 1), "reached FALKNER")
    local n = 0
    while not ktrInBattle() and n < 60 do hold(KEY.A, 4); wait(16); n = n + 1 end
    expect(ktrInBattle(), "the battle began")
    ja1Mash("kleg_jb_falkner_win", 800, 10)
    expect(flag(C.FLAG_BADGE_JOHTO_1_GET), "ZEPHYRBADGE")
    expect(ja1Count(C.ITEM_TM51) == 1, "TM51")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_FALKNER1"))), "trainer flag set")
    expect(hascontrol() and not ktrInBattle(), "control is back (" .. where() .. ")")
    shot("kleg_jb_falkner_after")
end)
