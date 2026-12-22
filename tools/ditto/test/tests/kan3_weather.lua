-- Overworld weather on six maps (decided 2026-12-21), by day and at night; screenshots kan3_weather_*.
local function see(map_, x, y, name)
    for _, t in ipairs({{12, "day"}, {22, "night"}}) do
        kclkSet(2, t[1])
        warp(C.MAP_PETALBURG_CITY, 10, 10)
        warp(map_, x, y)
        wait(400)
        shot("kan3_weather_" .. name .. "_" .. t[2])
    end
end

test(function()
    newgame()
    repel()
    see(C.MAP_LAKE_OF_RAGE, 23, 26, "lake")
    see(C.MAP_ROUTE_33, 10, 7, "route33")
    see(C.MAP_SEVEN_ISLAND_SEVAULT_CANYON, 12, 41, "sevault")
    see(C.MAP_SILVER_CAVE_OUTSIDE, 18, 18, "silver")
    see(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_ENTRANCE, 11, 22, "icefall")
    see(C.MAP_MT_EMBER_EXTERIOR, 28, 27, "ember")
end)
