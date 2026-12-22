-- The closed link counters: each says its line, asks nothing and gives control back.
-- Screenshots kclosed_<name>.png (look: the text must fit the box).
test(function()
    newgame()
    local cases = {
        {"contest", C.MAP_LILYCOVE_CITY_CONTEST_LOBBY, 15, 4, KEY.UP},
        {"blender", C.MAP_LILYCOVE_CITY_CONTEST_LOBBY, 23, 6, KEY.UP},
        {"minigames", C.MAP_MOSSDEEP_CITY_GAME_CORNER_1F, 6, 4, KEY.UP},
        {"multitower", C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 18, 6, KEY.UP},
        {"unionroom", C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 6, 4, KEY.UP},
        {"wireless", C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 2, 4, KEY.UP},
    }
    for _, c in ipairs(cases) do
        local name = c[1]
        warp(c[2], c[3], c[4])
        wait(60)
        face(c[5])
        interact(); wait(200)
        expect(not hascontrol(), name .. ": it speaks (" .. kincText() .. ")")
        shot("kclosed_" .. name)
        hold(KEY.A, 4); wait(100)
        expect(hascontrol(), name .. ": one box, then control is back")
        shot("kclosed_" .. name .. "_after")
        dismiss()
    end
end)
