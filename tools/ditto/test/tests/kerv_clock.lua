-- The clock set back (the day count stored is ahead of today) and jumped a year forward: daily
-- flags and berry trees must start running again, without waiting for the calendar to catch up.
test(function()
    newgame()
    setflag(C.FLAG_SYS_CLOCK_SET)
    warp(C.MAP_PETALBURG_CITY, 15, 12); wait(60)
    local function sb1() return emu:read32(SYM.gSaveBlock1Ptr) end
    local function sb2() return emu:read32(SYM.gSaveBlock2Ptr) end
    local function tree() return sb1() + emu:read32(sym("gDittoTestBerryTreesOffset")) + 8 * 100 end
    local function reload()
        warp(C.MAP_LITTLEROOT_TOWN, 10, 10); wait(60)
    end
    local function shift(days) -- moves the game's local clock by whole days
        local p = sb2() + 0x98
        emu:write16(p, (emu:read16(p) - days) & 0xFFFF)
    end
    reload()
    local today = var(C.VAR_DAYS)

    -- the clock is set back 400 days
    shift(-400)
    setflag(C.DAILY_FLAGS_START + 0x15)
    emu:write8(tree(), 1); emu:write8(tree() + 1, 1); emu:write16(tree() + 2, 600); emu:write8(tree() + 5, 0)
    reload()
    expect(var(C.VAR_DAYS) == ((today - 400) & 0xFFFF), "the day count follows the clock back (" .. var(C.VAR_DAYS) .. ")")
    shift(1); reload()
    expect(not flag(C.DAILY_FLAGS_START + 0x15), "daily flags clear the next day")
    expect((emu:read8(tree() + 1) & 0x7F) > 1, "the berry tree grows again")

    -- and a year and more forward
    setflag(C.DAILY_FLAGS_START + 0x15)
    shift(800); reload()
    expect(var(C.VAR_DAYS) == ((today + 401) & 0xFFFF), "a long jump is counted (" .. var(C.VAR_DAYS) .. ")")
    expect(not flag(C.DAILY_FLAGS_START + 0x15), "daily flags clear after a long jump")
    expect(emu:read8(tree()) == 1 and (emu:read8(tree() + 1) & 0x7F) > 0, "the tree is still there")

    -- play time at its limit stays there
    local p = sb2()
    emu:write16(p + 0x0E, 999); emu:write8(p + 0x10, 59); emu:write8(p + 0x11, 59); emu:write8(p + 0x12, 50)
    wait(200)
    p = sb2()
    expect(emu:read16(p + 0x0E) == 999 and emu:read8(p + 0x10) == 59 and emu:read8(p + 0x11) == 59, "play time stops at 999:59")
    press(KEY.START); wait(30); shot("kerv_clock_menu")
end)
