-- BUGSY's real battle: Hive Badge, TM52 Fury Cutter, the gym's trainers marked beaten, and the
-- gym guide / statue / second visit.
test(function()
    ja2Start()
    ja2BeatMost("TRAINER_JOHTO_BUGSY1", "TRAINER_JOHTO_TWINS_AMYANDMAY1", "TRAINER_JOHTO_BUG_CATCHER_BENNY")
    warp(C.MAP_AZALEA_GYM, 5, 8)
    expect(not flag(C.FLAG_BADGE_JOHTO_2_GET), "no Hive Badge yet")
    face(KEY.UP); interact()
    wait(30); shot("ja2_3_bugsy_intro")
    for _ = 1, 40 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "the battle with BUGSY started")
    if not ktrInBattle() then return end
    wait(150); shot("ja2_3_bugsy_battle")
    kjtCheckParty("TRAINER_JOHTO_BUGSY1", 54, 62)
    for _ = 1, 600 do
        if not ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    expect(not ktrInBattle(), "won (" .. where() .. ")")
    for i = 1, 60 do
        if hascontrol() then break end
        if i == 4 then shot("ja2_3_bugsy_badge") end
        hold(KEY.A, 4); wait(50)
    end
    expect(hascontrol(), "control is back")
    shot("ja2_3_bugsy_after")
    expect(flag(C.FLAG_BADGE_JOHTO_2_GET), "Hive Badge")
    expect(ja2Count(C.ITEM_TM52) == 1, "TM52 Fury Cutter in the bag")
    expect(flag(C.FLAG_JOHTO_A2_GOT_FURY_CUTTER), "the TM flag is set")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_BUG_CATCHER_AL"))) and flag(ktrFlag(kjtId("TRAINER_JOHTO_BUG_CATCHER_JOSH"))) and flag(ktrFlag(kjtId("TRAINER_JOHTO_TWINS_AMYANDMAY2"))),
           "the gym's other trainers are marked beaten")
    face(KEY.UP); interact()
    local t2 = ja2Read("ja2_3_bugsy_again")
    expect(ja2Has(t2, "Bug POK"), "BUGSY's later line (got '" .. t2:gsub("\n", " / ") .. "')")
    expect(ja2Count(C.ITEM_TM52) == 1, "still one TM52")
    local g = ja2Talk(7, 13, "ja2_3_guide")
    expect(ja2Has(g, "Well done"), "the gym guide praises the player (got '" .. g:gsub("\n", " / ") .. "')")
    go(3, 14)
    face(KEY.UP); interact()
    local s = ja2Read("ja2_3_statue")
    expect(ja2Has(s, "BUGSY"), "the statue names BUGSY (got '" .. s:gsub("\n", " / ") .. "')")
end)
