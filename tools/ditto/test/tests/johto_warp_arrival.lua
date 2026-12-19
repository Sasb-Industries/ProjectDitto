-- Johto warp tiles. Crystal only walks the player off doors, staircases and cave mouths
-- on arrival; pits and warp panels leave the player where they land, often with a wall
-- to the south, and the game must not walk them into it.
local function trip(name, fromMap, fx, fy, dir, toMap, tx, ty)
    warp(fromMap, fx, fy)
    local moved = pushuntilmap(dir, 120) and waitmap(toMap, 200)
    wait(120)
    shot("johto_warp_arrival_" .. name)
    expect(moved and at(toMap, tx, ty), name .. ": arrives on (" .. tx .. "," .. ty .. ") (" .. where() .. ")")
    expect(incontrol(), name .. ": and the player has control")
end

test(function()
    newgame()
    -- Warp panels, both ways.
    trip("tintower9f_to_8f", C.MAP_TIN_TOWER_9F, 12, 6, KEY.DOWN, C.MAP_TIN_TOWER_8F, 10, 3)
    trip("tintower8f_to_7f", C.MAP_TIN_TOWER_8F, 2, 4, KEY.DOWN, C.MAP_TIN_TOWER_7F, 10, 15)
    -- Pits drop to the floor below.
    trip("lighthouse2f_pit", C.MAP_OLIVINE_LIGHTHOUSE_2F, 15, 13, KEY.RIGHT, C.MAP_OLIVINE_LIGHTHOUSE_1F, 16, 13)
    trip("icepathb1f_pit", C.MAP_ICE_PATH_B1F, 4, 6, KEY.DOWN, C.MAP_ICE_PATH_B2F_MAHOGANY_SIDE, 4, 6)
    trip("blackthorngym2f_pit", C.MAP_BLACKTHORN_GYM_2F, 8, 6, KEY.DOWN, C.MAP_BLACKTHORN_GYM_1F, 7, 7)
end)
