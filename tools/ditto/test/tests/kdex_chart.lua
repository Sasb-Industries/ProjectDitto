-- The type chart from the START menu of the main list, its cursor in every corner, the menu's
-- other entries still in place, and the chart over a species' pages (SELECT).
local function menu(downs)
    press(KEY.START, 1, 40)
    for _ = 1, downs do press(KEY.DOWN, 1, 12) end
end

test(function()
    newgame()
    kmenNationalDex()
    for i = 1, 20 do kdexSet(i, true) end
    emu:write16(sym("sLastSelectedPokemon"), 0)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(150)
    menu(0); shot("kdex_menu_top")
    for i = 1, 3 do press(KEY.DOWN, 1, 12) end
    shot("kdex_menu_chart")
    hold(KEY.A, 4); wait(150)
    expect(kdexState() ~= nil, "START menu: the fourth entry opens the chart")
    shot("kdex_chart_first")
    press(KEY.LEFT, 1, 12); press(KEY.UP, 1, 12)
    shot("kdex_chart_last")
    press(KEY.RIGHT, 1, 12); press(KEY.DOWN, 1, 12)
    for _ = 1, 9 do press(KEY.DOWN, 1, 6) end   -- FIRE attacks ...
    for _ = 1, 11 do press(KEY.RIGHT, 1, 6) end -- ... GRASS
    shot("kdex_chart_fire_grass")
    local p = emu:read32(sym("sDexData"))
    local a, d = emu:read8(p + 427), emu:read8(p + 428)
    expect(a == 9 and d == 11, "every press moved the cursor: " .. a .. "," .. d)
    press(KEY.B, 1, 150)
    expect(kdexState() == nil, "B leaves the chart")
    shot("kdex_menu_back_to_list")
    menu(2); hold(KEY.A, 4); wait(60); shot("kdex_menu_list_bottom")
    menu(1); hold(KEY.A, 4); wait(60); shot("kdex_menu_list_top")
    -- the chart over a species
    hold(KEY.A, 4); wait(300)
    kdexData()
    press(KEY.SELECT, 1, 30); shot("kdex_chart_over_species")
    press(KEY.B, 1, 40)
    expect(kdexState() and kdexState().page == 0, "B goes back from the chart to the species' pages")
    press(KEY.B, 1, 150); press(KEY.B, 1, 150)
    menu(4); hold(KEY.A, 4); wait(150)
    press(KEY.B, 1, 80)               -- the field's START menu
    expect(hascontrol(), "the fifth entry closes the Pokedex")
end)
