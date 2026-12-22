-- Shared by the release scenarios. Everything is real input and reading memory; no hooks.
function cb2() return emu:read32(SYM.gMain + 4) & ~1 end
function cbis(name) return SYM["cb_" .. name] ~= nil and cb2() == (SYM["cb_" .. name] & ~1) end
-- The player has control in the overworld.
function free()
    return cbis("CB2_Overworld") and emu:read8(SYM.sLockFieldControls) == 0
        and emu:read8(SYM.sGlobalScriptContextStatus) == 2
end
-- Presses A every few frames until the condition holds; false if it never does.
function mash(cond, limit, key)
    for i = 1, (limit or 400) do
        if cond() then return true end
        hold(key or KEY.A, 3); wait(14)
    end
    return false
end
function sb1() return emu:read32(SYM.gSaveBlock1Ptr) end
function sb2() return emu:read32(SYM.gSaveBlock2Ptr) end
function rflag(f) return (emu:read8(sb1() + OFF.SaveBlock1_flags + (f >> 3)) >> (f & 7)) & 1 == 1 end
function wflag(f)
    local a = sb1() + OFF.SaveBlock1_flags + (f >> 3)
    emu:write8(a, emu:read8(a) | (1 << (f & 7)))
end
function rvar(v) return emu:read16(sb1() + OFF.SaveBlock1_vars + 2 * (v - 0x4000)) end

function goTo(x, y)
    if not go(x, y) then error("cannot walk to " .. x .. "," .. y .. "; " .. where()) end
end
-- Steps onto a warp (from the given neighbour direction) and waits until control returns.
function enter(dir, dest, limit)
    local m0 = map()
    for _ = 1, 4 do
        if map() ~= m0 then break end
        step(dir)
    end
    if map() == m0 then error("no warp; " .. where()) end
    wait(90)
    if not mash(free, limit) then error("scene never ended; " .. where()) end
    expect(map() == dest, "arrived at " .. where())
end
function talk() hold(KEY.A, 4); wait(60) end
function settle(limit) if not mash(free, limit) then shot("stuck"); error("scene never ended; " .. where()) end; wait(30) end
function battleSaveFile() return emu:read16(SYM.gSaveFileStatus) end

-- A -> B -> SELECT -> START together.
function softReset() hold(KEY.A | KEY.B | KEY.SELECT | KEY.START, 10); wait(120) end
-- From the reset: through the intro and title to the main menu, then CONTINUE (its first entry).
function continueGame()
    mash(function() return cbis("CB2_MainMenu") end, 80)
    wait(90); shot("continue_menu")
    if not mash(free, 60) then error("never continued; " .. cb2()) end
    wait(60)
end

-- Title to the player's room: new game, naming, truck, up to the wall clock.
function toRoom(tag)
    expect(mash(function() return cbis("CB2_NamingScreen") end, 400), "reached the naming screen")
    wait(90); press(KEY.A, 1, 30); hold(KEY.START, 4); wait(30); hold(KEY.A, 4); wait(200)
    expect(mash(free, 200), "standing in the truck (" .. tag .. ")")
    walk(KEY.RIGHT, 3); wait(60); settle()
    goTo(8, 3); enter(KEY.UP, C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F)
end
function setClock()
    goTo(5, 2); face(KEY.UP); talk()
    hold(KEY.A, 4); wait(150); hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(150)
    hold(KEY.UP, 4); wait(20); hold(KEY.A, 4); wait(250); settle(300)
    expect(rflag(C.FLAG_SET_WALL_CLOCK), "the clock is set")
end
function save()
    press(KEY.START, 1, 40)
    -- With no Pokemon the menu is BAG, name, SAVE.
    press(KEY.DOWN, emu:read8(SYM.gPlayerPartyCount) == 0 and 2 or 3, 15)
    press(KEY.A, 1, 90); press(KEY.A, 1, 90); wait(400)
    mash(free, 40, KEY.B); expect(free(), "saved")
end

-- The save sectors on the flash chip that carry the game's signature, read bank by bank.
function savedSectors()
    local function cmdFlash(c) emu:write8(0x0E005555, 0xAA); emu:write8(0x0E002AAA, 0x55); emu:write8(0x0E005555, c) end
    local found = {}
    for n = 0, 31 do
        cmdFlash(0xB0); emu:write8(0x0E000000, n // 16); wait(1)
        local a, sig = 0x0E000000 + (n % 16) * 0x1000 + 0xFF8, 0
        for i = 3, 0, -1 do sig = (sig << 8) | emu:read8(a + i) end
        if sig == 0x08012025 then found[#found + 1] = n end
    end
    cmdFlash(0xB0); emu:write8(0x0E000000, 0)
    return found
end
