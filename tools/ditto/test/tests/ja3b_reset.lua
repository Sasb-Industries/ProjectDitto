-- A reset in the middle of the contest comes back to the last save: no contest, no balls, the whole party.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
test(function()
    ja3bReady()
    warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60)
    emu:write8(sym("sStartMenuCursorPos"), 3) -- POKeMON, BAG, name, SAVE
    hold(KEY.START, 4); wait(60); shot("ja3b_reset_menu")
    hold(KEY.A, 4); wait(240); hold(KEY.A, 4); wait(300); shot("ja3b_reset_saved")
    dismiss()
    ja3bEnter()
    ja3bCatchOne()
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 1 and ja3bBalls() > 0, "mid-contest")
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset(); wait(60)
    for _ = 1, 40 do
        if cb2() == (sym("CB2_MainMenu") & ~1) then break end
        hold(KEY.START, 4); wait(40)
    end
    wait(90); hold(KEY.A, 4)
    for _ = 1, 900 do wait(1); if cb2() == (sym("CB2_Overworld") & ~1) then break end end
    for _ = 1, 120 do if hascontrol() then break end; wait(10) end
    wait(150); shot("ja3b_reset_continued")
    expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE), "back at the save (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bBalls() == 0, "no contest, no balls")
    expect(ja3bPartyCount() == 2, "full party")
    expect(not flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON) and not flag(C.FLAG_DITTO_BUG_CONTEST_DONE_TODAY), "no catch, not used up")
end)
