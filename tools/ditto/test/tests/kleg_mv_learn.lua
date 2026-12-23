-- One of the added level-up moves is learned: GYARADOS learns WATERFALL at 35.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 34)
    cmd(17, 0)
    for i = 1, 4 do expect(emu:read16(MB + 8 + i * 2) ~= C.MOVE_WATERFALL, "not known at 34") end
    giveitem(C.ITEM_RARE_CANDY, 1)
    kevoUse(C.ITEM_RARE_CANDY)
    kevoPick(1)
    kevoFinish("kleg_mv_learn", 80)
    local m = kitmMon(0)
    cmd(17, 0)
    local knows = false
    for i = 1, 4 do if emu:read16(MB + 8 + i * 2) == C.MOVE_WATERFALL then knows = true end end
    expect(m.level == 35 and knows, "level " .. m.level .. ", learned WATERFALL")
end)
