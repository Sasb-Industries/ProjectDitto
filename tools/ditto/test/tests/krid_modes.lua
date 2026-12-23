-- The Safari Games keep balls and steps in memory only, and the contest holds the party there too:
-- none of the three offers SAVE, so none can be reset into.
local function noSave(tag)
    wait(60)
    emu:write8(sym("sStartMenuCursorPos"), 0)
    hold(KEY.START, 4); wait(60)
    local list, n = sym("sCurrentStartMenuActions"), emu:read8(sym("sNumStartMenuActions"))
    local saw = false
    for i = 0, n - 1 do if emu:read8(list + i) == 5 then saw = true end end
    shot(tag)
    expect(n > 0 and not saw, "no SAVE: " .. tag)
    hold(KEY.B, 4); wait(60)
end

test(function()
    ksafReady(2000)
    expect(ksafEnter(), "in Kanto's Safari Zone")
    noSave("krid_modes_kanto_safari")
    warp(C.MAP_SAFARI_ZONE_SOUTH, 32, 34)
    noSave("krid_modes_hoenn_safari")
    -- newgame() cannot run twice in one test: leave the Safari Game by hand, then enter the contest.
    clearflag(C.FLAG_SYS_SAFARI_MODE)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF)
    kclkSet(1, 12)
    ja3bEnter()
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 1, "the contest is running")
    noSave("krid_modes_contest")
    kclkRelease()
end)
