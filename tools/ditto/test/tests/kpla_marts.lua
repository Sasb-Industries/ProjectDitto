-- The marts of Kanto and Johto sell what fits the levels around them (design.md, "Marts"), read
-- from the shop the clerk opens.
local function stock(name, m, x, y, dir, has, hasnt)
    warp(m, x, y); wait(30); face(dir); wait(20); interact(); wait(60)
    press(KEY.A, 1, 90)
    local list = emu:read32(sym("sMartInfo") + 8)
    local sells, n = {}, 0
    while n < 40 do
        local id = emu:read16(list + n * 2)
        if id == 0 then break end
        sells[id] = true; n = n + 1
    end
    for _, i in ipairs(has) do expect(sells[C["ITEM_" .. i]], name .. " sells " .. i) end
    for _, i in ipairs(hasnt) do expect(not sells[C["ITEM_" .. i]], name .. " has no " .. i) end
    press(KEY.A, 1, 10); wait(200); shot("kpla_mart_" .. name)
    for _ = 1, 12 do if hascontrol() then break end; press(KEY.B, 1, 60) end
    expect(hascontrol(), name .. ": out of the shop")
end
-- The names above, spelled out for the runner, which looks up every C.<NAME> in a test.
local _ = {C.ITEM_GREAT_BALL, C.ITEM_ULTRA_BALL, C.ITEM_POTION, C.ITEM_SUPER_POTION, C.ITEM_HYPER_POTION,
    C.ITEM_REVIVE, C.ITEM_POKE_BALL, C.ITEM_FULL_HEAL, C.ITEM_MAX_REPEL, C.ITEM_REPEL, C.ITEM_TINY_MUSHROOM}

test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 50, C.MOVE_SURF)
    stock("pewter", C.MAP_PEWTER_CITY_MART, 2, 5, KEY.UP, {"GREAT_BALL", "POKE_BALL", "SUPER_POTION", "REVIVE"}, {"POTION"})
    stock("cherrygrove", C.MAP_CHERRYGROVE_MART, 3, 3, KEY.LEFT, {"ULTRA_BALL", "HYPER_POTION"}, {"POTION"})
    stock("celadon", C.MAP_CELADON_CITY_DEPARTMENT_STORE_2F, 3, 8, KEY.LEFT, {"ULTRA_BALL", "HYPER_POTION", "FULL_HEAL"}, {"POTION"})
    stock("goldenrod_potions", C.MAP_GOLDENROD_DEPT_STORE_2F, 11, 5, KEY.RIGHT, {"HYPER_POTION", "REVIVE"}, {"POTION"})
    stock("goldenrod_balls", C.MAP_GOLDENROD_DEPT_STORE_2F, 11, 6, KEY.RIGHT, {"ULTRA_BALL", "MAX_REPEL"}, {"REPEL"})
    stock("mahogany", C.MAP_MAHOGANY_MART_1F, 4, 4, KEY.UP, {"ULTRA_BALL", "HYPER_POTION", "TINY_MUSHROOM"}, {"POTION", "POKE_BALL"})
    stock("violet", C.MAP_VIOLET_MART, 3, 3, KEY.LEFT, {"ULTRA_BALL", "HYPER_POTION", "REVIVE"}, {"POTION", "POKE_BALL"})
end)
