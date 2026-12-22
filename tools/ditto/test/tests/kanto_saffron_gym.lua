-- Saffron Gym: from the door, over five teleport pads to SABRINA's platform. (Her battle,
-- badge and TM04 are in ka6_sabrina.)
-- Each leg: walk to the tile beside a pad, step on, expect to land on the far pad.
local LEGS = {
    {18, 21, KEY.UP, 28, 23},
    {28, 21, KEY.UP, 28, 12},
    {28, 14, KEY.DOWN, 0, 12},
    {0, 14, KEY.DOWN, 8, 7},
    {1, 7, KEY.LEFT, 18, 15},
}

test(function()
    newgame()
    keBeatKantoTrainers()
    expect(enterdoor(C.MAP_SAFFRON_CITY, 46, 12, C.MAP_SAFFRON_CITY_GYM), "entered Saffron Gym (" .. where() .. ")")
    for i, l in ipairs(LEGS) do
        local ax, ay, dir, tx, ty = table.unpack(l)
        expect(go(ax, ay), "pad " .. i .. ": reached the tile beside it (" .. where() .. ")")
        step(dir)
        for _ = 1, 150 do if at(C.MAP_SAFFRON_CITY_GYM, tx, ty) then break end wait(1) end
        wait(60)
        expect(at(C.MAP_SAFFRON_CITY_GYM, tx, ty) and hascontrol(), "pad " .. i .. ": teleported to (" .. tx .. "," .. ty .. ") (" .. where() .. ")")
        if i == 1 then shot("kanto_saffron_gym_after_pad1") end
    end
    expect(go(14, 12), "walked to below SABRINA (" .. where() .. ")")
end)
