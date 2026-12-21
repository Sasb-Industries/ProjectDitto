-- A picked tree stays picked through a real save, a reset and CONTINUE; the next day it bears again.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
local function fn(name) return sym(name) & ~1 end
local function untilcb2(name, limit)
    local want = fn(name)
    for _ = 1, (limit or 600) do
        if cb2() == want then return true end
        wait(1)
    end
    return false
end

test(function()
    kfruitStart(KFRUIT_ROUTE29)
    local t = KFRUIT_ROUTE29
    kfruitTalk("kfruit_save_pick")
    expect(kfruitCount(t) == 1 and flag(t.flag), "picked: one Oran Berry and the flag set")

    -- START menu with no Pokedex, Pokemon or PokeNav: BAG, player, SAVE, OPTION, EXIT.
    hold(KEY.START, 4); wait(40)
    press(KEY.DOWN, 2)
    hold(KEY.A, 4); wait(240)
    hold(KEY.A, 4)
    wait(300)
    shot("kfruit_save_saved")
    dismiss()
    expect(at(C.MAP_ROUTE_29, t.x, t.y), "the player still stands under the tree (" .. where() .. ")")

    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset()
    wait(60)
    local reached = false
    for _ = 1, 40 do
        if cb2() == fn("CB2_MainMenu") then reached = true; break end
        hold(KEY.START, 4); wait(40)
    end
    expect(reached, "the main menu opens after the reset")
    wait(90)
    hold(KEY.A, 4)
    expect(untilcb2("CB2_Overworld", 900), "CONTINUE loads into the overworld")
    local n = 0
    while not hascontrol() do
        wait(10); n = n + 1
        if n > 120 then break end
    end
    wait(30)
    kclkSet(3, 15)   -- the reset dropped the pinned clock; pin it again, same day
    expect(at(C.MAP_ROUTE_29, t.x, t.y), "the saved position came back (" .. where() .. ")")
    expect(flag(t.flag), "the picked flag survived the save")
    expect(kfruitCount(t) == 1, "the berry survived the save")
    face(KEY.UP)
    kfruitTalk("kfruit_save_after_continue")
    expect(kfruitCount(t) == 1, "the picked tree is still empty after continuing")

    kclkAdvance(10)  -- 01:00 next day
    kfruitTalk("kfruit_save_nextday")
    expect(kfruitCount(t) == 2, "the next day it bears again")
end)
