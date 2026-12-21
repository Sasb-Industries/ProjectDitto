-- Stepping onto a Kanto spinner (arrow) tile slides the player along the arrows and plain
-- floor to the stop tile or wall the tool predicts, and the player has control afterwards.
-- Cases are (map, start, key, expected stop) from tools/ditto/check_kanto_spinners.py's model:
-- an arrow turns the slide; a stop tile or a wall ends it.
local CASES = {
    {"B3F straight",  C.MAP_ROCKET_HIDEOUT_B3F, 1, 11, KEY.RIGHT, 6, 11},
    {"B3F turning",   C.MAP_ROCKET_HIDEOUT_B3F, 3, 9,  KEY.RIGHT, 2, 9},
    {"B2F straight",  C.MAP_ROCKET_HIDEOUT_B2F, 2, 6,  KEY.RIGHT, 7, 6},
    {"Gym north",     C.MAP_VIRIDIAN_CITY_GYM,  0, 21, KEY.UP,    0, 11},
    {"Gym long",      C.MAP_VIRIDIAN_CITY_GYM,  3, 10, KEY.RIGHT, 4, 17},
}
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    for _, c in ipairs(CASES) do
        local name, m, sx, sy, key, ex, ey = table.unpack(c)
        warp(m, sx, sy)
        local x, y = kspinPress(key)
        shot("kspin_slide_" .. name:gsub(" ", "_"))
        expect(x == ex and y == ey, name .. ": slid to (" .. ex .. "," .. ey .. ") (got " .. tostring(x) .. "," .. tostring(y) .. ")")
        expect(hascontrol(), name .. ": the player has control after the slide")
    end
end)
