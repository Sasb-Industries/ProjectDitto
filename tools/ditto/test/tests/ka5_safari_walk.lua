-- The Safari Zone stays walkable with no Safari game: from the entrance counter through
-- the Center, East, North and West areas (FireRed's ledges only let you go from one area
-- to the next by those doors) to the Secret House door, and into the house.
local function hop(tx, ty, dir, dest, name)
    local ok = go(tx, ty, {replans = 80})
    expect(ok, name .. ": walked to the door at (" .. tx .. "," .. ty .. ") (" .. where() .. ")")
    expect(ok and pushwarp(dir) and at(dest), name .. ": through the door (" .. where() .. ")")
    return ok and at(dest)
end

test(function()
    newgame()
    repel()
    keBeatKantoTrainers()
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4)
    setvar(C.VAR_TEMP_1, 1) -- skip the welcome stub here (ka5_fuchsia covers it)
    expect(pushwarp(KEY.UP) and at(C.MAP_SAFARI_ZONE_CENTER), "entrance: through the north door into the Center (" .. where() .. ")")
    shot("ka5_safari_walk_center")
    if not hop(42, 16, KEY.RIGHT, C.MAP_SAFARI_ZONE_EAST, "center to east") then return end
    shot("ka5_safari_walk_east")
    if not hop(9, 10, KEY.LEFT, C.MAP_KANTO_SAFARI_ZONE_NORTH, "east to north") then return end
    if not hop(11, 33, KEY.DOWN, C.MAP_SAFARI_ZONE_WEST, "north to west") then return end
    shot("ka5_safari_walk_west")
    if not hop(12, 8, KEY.UP, C.MAP_SAFARI_ZONE_SECRET_HOUSE, "west to the secret house") then return end
    shot("ka5_safari_walk_secret_house")
end)
