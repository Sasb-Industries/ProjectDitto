-- Dig and ESCAPE ROPE refused in the park; the entrant fainting from poison in the field ends the contest.
test(function()
    ja3bReady()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET,
                        C.FLAG_BADGE06_GET, C.FLAG_BADGE07_GET, C.FLAG_BADGE08_GET}) do setflag(f) end
    kantobadges(8)
    givemon(C.SPECIES_DIGLETT, 40, C.MOVE_DIG)
    giveitem(C.ITEM_ESCAPE_ROPE, 1)
    ja3bEnter()
    warp(C.MAP_NATIONAL_PARK_BUG_CONTEST, 17, 36); wait(60)

    emu:write8(sym("sStartMenuCursorPos"), 2) -- RETIRE, POKeDEX, POKeMON
    hold(KEY.START, 4); wait(50); hold(KEY.A, 4); wait(90)
    press(KEY.DOWN, 2, 20); hold(KEY.A, 4); wait(60); shot("ja3b_dig_menu")
    press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(150); shot("ja3b_dig")
    for _ = 1, 9 do hold(KEY.B, 4); wait(60) end
    expect(at(C.MAP_NATIONAL_PARK_BUG_CONTEST, 17, 36) and hascontrol(), "Dig went nowhere (" .. where() .. ")")

    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    emu:write8(sym("sStartMenuCursorPos"), 3) -- BAG
    hold(KEY.START, 4); wait(50); hold(KEY.A, 4); wait(90); shot("ja3b_rope_bag")
    hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(150); shot("ja3b_rope")
    for _ = 1, 9 do hold(KEY.B, 4); wait(60) end
    expect(at(C.MAP_NATIONAL_PARK_BUG_CONTEST, 17, 36) and hascontrol(), "Escape Rope refused (" .. where() .. ")")
    expect(keBagCount(C.ITEM_ESCAPE_ROPE) == 1, "rope kept")

    emu:write32(ja3bMon(0) + 0x50, 8) -- poisoned
    ja3bSetHP(0, 1)
    for i = 1, 12 do
        if not hascontrol() then break end
        step((i % 2 == 0) and KEY.LEFT or KEY.RIGHT)
    end
    wait(60); shot("ja3b_poison")
    for _ = 1, 6 do if hascontrol() then break end; hold(KEY.B, 4); wait(60) end
    step(KEY.DOWN) -- the next step ends the run
    local seen = ja3bFinish()
    expect(seen:find("Contest is over", 1, true) ~= nil, "announced over")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bBalls() == 0, "cleared")
    expect(ja3bPartyCount() == 3, "party whole")
end)
