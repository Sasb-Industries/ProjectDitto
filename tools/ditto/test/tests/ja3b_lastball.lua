-- The last PARK BALL thrown ends the run.
test(function()
    ja3bReady()
    ja3bEnter()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local found = false
    for i = 0, 18 do
        if emu:read16(sb1 + 0x6AC + i * 4) == C.ITEM_SAFARI_BALL then emu:write16(sb1 + 0x6AE + i * 4, 1 ~ key); found = true end
    end
    expect(found and ja3bBalls() == 1, "one ball left")
    expect(ja3bGrass(), "battle")
    expect(kitmWaitBattleMenu(), "menu")
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20); hold(KEY.A, 4); wait(90); press(KEY.RIGHT, 1, 24)
    hold(KEY.A, 4); wait(40); hold(KEY.A, 4); wait(500); shot("ja3b_lastball")
    -- whether the ball holds depends on the RNG; after a miss, running ends the battle
    if kitmWaitBattleMenu() then ja9Run() end
    local seen = ja3bFinish()
    expect(seen:find("Contest is over", 1, true) ~= nil, "announced over")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bBalls() == 0 and ja3bPartyCount() >= 2, "cleared")
end)
