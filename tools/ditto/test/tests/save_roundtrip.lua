-- Saving and loading through the real game: set flags at both ends of the DITTO flag
-- block, a flag from the second trainer-flag range and a DITTO var, save with the START
-- menu, reset the emulator, continue from the main menu and check everything came back.
-- The save lives in the emulated flash chip, which survives a reset within one run.

-- gMain.callback2, without the Thumb bit.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
local function fn(name) return sym(name) & ~1 end

-- Waits up to `limit` frames for gMain.callback2 to become the named function.
local function untilcb2(name, limit)
    local want = fn(name)
    for _ = 1, (limit or 600) do
        if cb2() == want then return true end
        wait(1)
    end
    return false
end

test(function()
    newgame()
    expect(at(C.MAP_LITTLEROOT_TOWN, 10, 12), "a new game starts in Littleroot Town (" .. where() .. ")")

    -- A random var value, so a save left over from another run cannot pass the test.
    math.randomseed(os.time())
    local token = math.random(1, 0xFFFE)
    local flags = {C.DITTO_FLAGS_START, C.DITTO_FLAGS_END, C.TRAINER_FLAGS_2_END}
    for _, f in ipairs(flags) do setflag(f) end
    setvar(C.DITTO_VARS_END, token)
    for _, f in ipairs(flags) do expect(flag(f), "flag " .. f .. " is set before saving") end

    -- Stand somewhere other than the new-game spot, so the position check means something.
    local tx, ty
    for _, t in ipairs({{12, 14}, {8, 14}, {10, 14}, {12, 12}, {8, 12}}) do
        if go(t[1], t[2]) then tx, ty = t[1], t[2]; break end
    end
    expect(tx ~= nil, "the player walks away from the start tile (" .. where() .. ")")

    -- START menu with no Pokedex, Pokemon or PokeNav: BAG, player, SAVE, OPTION, EXIT.
    hold(KEY.START, 4); wait(40)
    press(KEY.DOWN, 2)
    shot("save_roundtrip_1_start_menu")
    hold(KEY.A, 4); wait(240)         -- SAVE: "Would you like to save the game?" and YES/NO
    shot("save_roundtrip_2_save_prompt")
    hold(KEY.A, 4)                    -- YES
    wait(300)                         -- writes the flash and prints "saved the game"
    shot("save_roundtrip_3_saved")
    dismiss()
    expect(at(C.MAP_LITTLEROOT_TOWN, tx, ty), "the player still stands at the save spot (" .. where() .. ")")

    -- Clear the test mailbox so nothing stale reaches the rebooted game, then reset.
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset()
    wait(60)

    -- Copyright screen, intro and title screen: press START until the main menu is up.
    local reached = false
    for _ = 1, 40 do
        if cb2() == fn("CB2_MainMenu") then reached = true; break end
        hold(KEY.START, 4); wait(40)
    end
    expect(reached, "the main menu opens after the reset")
    wait(90)
    shot("save_roundtrip_4_main_menu")

    -- With a save, the menu is CONTINUE / NEW GAME / OPTION and CONTINUE is selected.
    hold(KEY.A, 4)
    expect(untilcb2("CB2_Overworld", 900), "CONTINUE loads into the overworld")
    local n = 0
    while not hascontrol() do
        wait(10); n = n + 1
        if n > 120 then break end
    end
    wait(30)
    shot("save_roundtrip_5_continued")

    expect(at(C.MAP_LITTLEROOT_TOWN, tx, ty), "the saved position came back (" .. where() .. ")")
    for _, f in ipairs(flags) do expect(flag(f), "flag " .. f .. " survived the save") end
    expect(var(C.DITTO_VARS_END) == token, "the DITTO var survived the save (" .. var(C.DITTO_VARS_END) .. " vs " .. token .. ")")
    expect(not flag(C.DITTO_FLAGS_START + 1), "a neighbouring DITTO flag is still clear")
end)
