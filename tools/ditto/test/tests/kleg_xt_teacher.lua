-- The berry seller (SITRUS and LUM only after NORMAN) and the egg-move teacher.
test(function()
    kextStart()
    expect(kextTalk(C.MAP_ROUTE104_PRETTY_PETAL_FLOWER_SHOP, 4, 9, 3), "reached the berry seller")
    for i = 1, 3 do hold(KEY.A, 4); wait(60) end
    shot("kleg_xt_berries_1")
    for i = 1, 6 do hold(KEY.B, 4); wait(60) end; dismiss()
    setflag(C.FLAG_BADGE05_GET)
    expect(kextTalk(C.MAP_ROUTE104_PRETTY_PETAL_FLOWER_SHOP, 4, 9, 3), "reached her again")
    for i = 1, 3 do hold(KEY.A, 4); wait(60) end
    shot("kleg_xt_berries_2")
    for i = 1, 6 do hold(KEY.B, 4); wait(60) end; dismiss()

    clearparty(); givemon(C.SPECIES_KIRLIA, 25, C.MOVE_CONFUSION, C.MOVE_GROWL)
    expect(kextTalk(C.MAP_FALLARBOR_TOWN_MOVE_RELEARNERS_HOUSE, 2, 8, 4), "reached the teacher")
    shot("kleg_xt_teacher_intro"); dismiss()
    giveitem(C.ITEM_HEART_SCALE)
    expect(kextTalk(C.MAP_FALLARBOR_TOWN_MOVE_RELEARNERS_HOUSE, 2, 8, 4), "reached the teacher with a HEART SCALE")
    expect(ja1UntilPartyMenu(), "the party menu"); wait(40); shot("kleg_xt_teacher_party")
    hold(KEY.A, 4); wait(150)
    hold(KEY.A, 4); wait(200); shot("kleg_xt_teacher_list")
    for i = 1, 14 do hold(KEY.A, 4); wait(70); if hascontrol() then break end end
    shot("kleg_xt_teacher_done"); dismiss()
    local want = {[C.MOVE_DISABLE] = 1, [C.MOVE_WILL_O_WISP] = 1, [C.MOVE_MEAN_LOOK] = 1, [C.MOVE_MEMENTO] = 1, [C.MOVE_DESTINY_BOND] = 1}
    local got
    for i = 0, 3 do local m = klegData(0, 13 + i); log("move " .. i .. ": " .. m); if want[m] then got = m end end
    expect(got, "KIRLIA learned an egg move of RALTS")
    expect(emu:read8(sym("gDittoEggMoveTeacher")) == 0, "the ordinary relearner is back")
end)
