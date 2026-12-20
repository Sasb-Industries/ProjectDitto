-- Kanto Pokemon Centers and Marts work: Viridian's nurse heals the party (FireRed's
-- nurse, Emerald's healing script), and the Pewter Mart clerk opens the buy screen with
-- FireRed's stock.
-- The buy screen is open while gMain.callback2 is CB2_BuyMenu (a Thumb function, so +1).
local function keShopOpen() return emu:read32(SYM.gMain + 4) == sym("CB2_BuyMenu") + 1 end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIDGEY, 10)
    giveitem(C.ITEM_POTION, 1)

    -- Heal: drop the Pidgey to 1 HP, talk to the nurse across the counter.
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 7, 6)
    keSetHp(1, 1)
    local hp, maxhp = keHp(1)
    expect(hp == 1 and maxhp > 1, "the Pidgey is down to 1 HP (" .. hp .. "/" .. maxhp .. ")")
    expect(keCheckFrom(7, 4, KEY.UP) and not hascontrol(), "talked to the nurse across the counter (" .. where() .. ")")
    shot("kanto_events_nurse")
    -- A through the greeting and YES (the default) until healed, then B for the goodbye
    -- (another A would talk to her again).
    for _ = 1, 30 do if keHp(1) > 1 then break end hold(KEY.A, 4); wait(30) end
    dismiss()
    shot("kanto_events_nurse_done")
    hp, maxhp = keHp(1)
    expect(hp == maxhp and hascontrol(), "the nurse healed the party (" .. hp .. "/" .. maxhp .. ")")

    -- Mart: the clerk at (2,3), across the counter from (2,5).
    warp(C.MAP_PEWTER_CITY_MART, 4, 6)
    expect(keCheckFrom(2, 5, KEY.UP) and not hascontrol(), "talked to the clerk (" .. where() .. ")")
    press(KEY.A, 1, 90) -- past "Welcome!"; the BUY/SELL/QUIT menu opens
    shot("kanto_events_mart_menu")
    press(KEY.A, 1, 10) -- BUY
    for _ = 1, 20 do if keShopOpen() then break end wait(15) end
    wait(60)
    shot("kanto_events_mart_buy")
    expect(keShopOpen(), "the buy screen opened")
    press(KEY.B, 1, 120) -- leave the buy screen
    for _ = 1, 20 do if hascontrol() then break end press(KEY.B, 1, 40) end
    shot("kanto_events_mart_closed")
    expect(hascontrol() and not keShopOpen(), "and closes again (" .. where() .. ")")
end)
