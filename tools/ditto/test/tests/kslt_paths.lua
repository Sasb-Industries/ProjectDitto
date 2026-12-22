-- Lost Cave's room order and Dotted Hole's ladders, walked to the last room.
test(function()
    ksltReady()
    setvar(C.VAR_REPEL_STEP_COUNT, 250) -- level 100 lead: no wild Pokemon
    local function follow(route, label)
        warp(route[1][1], route[1][2], route[1][3] + 1)
        for i, s in ipairs(route) do
            local m, x, y, dest = s[1], s[2], s[3], s[4]
            go(x, y)
            -- cave mouths and mats warp when pushed into from the tile; ladders warp on arrival
            local dirs = {["5,8"] = KEY.DOWN, ["2,5"] = KEY.LEFT, ["8,5"] = KEY.RIGHT, ["5,1"] = KEY.UP}
            if at(m, x, y) then
                local k = dirs[x .. "," .. y]
                if k then pushwarp(k, 60) end
            end
            if at(m, x, y) then -- a ladder under the player's feet: step off and back on
                for _, d in ipairs({{KEY.DOWN, KEY.UP}, {KEY.LEFT, KEY.RIGHT}, {KEY.RIGHT, KEY.LEFT}, {KEY.UP, KEY.DOWN}}) do
                    if step(d[1]) then step(d[2]) break end
                end
            end
            wait(100)
            expect(at(dest), label .. " step " .. i .. " (" .. where() .. ")")
            if not at(dest) then return end
        end
        shot("kslt_path_" .. label)
    end
    follow({
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ENTRANCE, 5, 5, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM1},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM1, 8, 5, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM2},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM2, 5, 1, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM3},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM3, 5, 8, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM4},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM4, 5, 8, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM5},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM5, 8, 5, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM6},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM6, 2, 5, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM7},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM7, 5, 8, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM8},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM8, 8, 5, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM9},
        {C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM9, 5, 1, C.MAP_FIVE_ISLAND_LOST_CAVE_ROOM10}
    }, "lost_cave")
    ksltPlay()
    follow({
        {C.MAP_SIX_ISLAND_DOTTED_HOLE_1F, 6, 5, C.MAP_SIX_ISLAND_DOTTED_HOLE_B1F},
        {C.MAP_SIX_ISLAND_DOTTED_HOLE_B1F, 6, 1, C.MAP_SIX_ISLAND_DOTTED_HOLE_B2F},
        {C.MAP_SIX_ISLAND_DOTTED_HOLE_B2F, 1, 5, C.MAP_SIX_ISLAND_DOTTED_HOLE_B3F},
        {C.MAP_SIX_ISLAND_DOTTED_HOLE_B3F, 11, 5, C.MAP_SIX_ISLAND_DOTTED_HOLE_B4F},
        {C.MAP_SIX_ISLAND_DOTTED_HOLE_B4F, 6, 9, C.MAP_SIX_ISLAND_DOTTED_HOLE_SAPPHIRE_ROOM}
    }, "dotted_hole")
end)
