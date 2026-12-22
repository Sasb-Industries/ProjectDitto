-- The new Johto items survive a real save, a reset and CONTINUE: one of every new item (TM51-56,
-- key items, Apricorns, Kurt's balls) plus the last TM/HM, with a quantity of 3 for the
-- Apricorns, so the grown pockets and their offsets round-trip through the flash.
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

    local all = {}
    for _, t in ipairs({KITM_TMS, KITM_KEYS, KITM_APRICORNS, KITM_BALLS}) do
        for _, n in ipairs(t) do all[#all + 1] = n end
    end
    for _, n in ipairs(all) do giveitem(n[2], 3) end
    giveitem(C.ITEM_HM11, 1)
    local function check(when)
        for _, n in ipairs(all) do
            local pocket = ((n[2] >= C.ITEM_TM51 and n[2] <= C.ITEM_TM56) or (n[2] >= C.ITEM_TM57 and n[2] <= C.ITEM_TM63)) and "tmhm" or nil
            for _, p in ipairs({"tmhm", "key", "items", "balls"}) do
                if kitmCount(p, n[2]) > 0 then pocket = p end
            end
            expect(pocket ~= nil and kitmCount(pocket, n[2]) == 3, n[1] .. " is in the bag " .. when .. " (" .. tostring(pocket) .. ")")
        end
        expect(kitmCount("tmhm", C.ITEM_HM11) == 1, "HM11 is in the bag " .. when)
    end
    check("before saving")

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
    check("after continuing")
    kitmOpenBag(false)
    kitmGoPocket(2)
    kitmDown(51)
    shot("kitm_save_tmhm_after_continue")
    kitmCloseBag()
end)
