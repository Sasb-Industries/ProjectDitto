-- An object just across a map border is there before the player crosses it, and crossing keeps
-- it instead of making it pop in (src/data/ditto_border_objects.h, tools/ditto/gen_border_objects.py).
-- Screenshots kborder_<n>_{before,after}.png: the same people and trees in both, one step apart.
-- host map, player's border tile, direction, target map, then each object: x, y on host, x, y on target
local BORDERS = {
    {"cerulean", C.MAP_CERULEAN_CITY, 47, 18, KEY.RIGHT, C.MAP_ROUTE9, {{50, 18, 2, 8}, {51, 18, 3, 8}}},
    {"five_island", C.MAP_FIVE_ISLAND, 23, 12, KEY.RIGHT, C.MAP_FIVE_ISLAND_MEADOW, {{32, 9, 8, 9}}},
    {"celadon", C.MAP_CELADON_CITY, 0, 22, KEY.LEFT, C.MAP_ROUTE16, {{-7, 21, 41, 11}}},
    {"route2", C.MAP_ROUTE2, 7, 79, KEY.DOWN, C.MAP_VIRIDIAN_CITY, {{6, 85, 18, 5}, {7, 85, 19, 5}}},
    {"route4", C.MAP_ROUTE4, 107, 3, KEY.RIGHT, C.MAP_CERULEAN_CITY, {{109, 3, 1, 13}}},
    {"sevault", C.MAP_SEVEN_ISLAND_SEVAULT_CANYON_ENTRANCE, 8, 0, KEY.UP, C.MAP_SEVEN_ISLAND, {{7, -2, 7, 18}}},
    {"route15", C.MAP_ROUTE15, 71, 8, KEY.RIGHT, C.MAP_ROUTE14, {{73, 7, 1, 47}}},
    {"route7", C.MAP_ROUTE7, 0, 3, KEY.LEFT, C.MAP_CELADON_CITY, {{-8, 12, 52, 22}}},
}
-- every active object at a tile (map coordinates): its graphics id, and how many stand there
local function look(x, y)
    local base, n, gfx = sym("gObjectEvents"), 0, nil
    for i = 0, 15 do
        local o = base + i * 0x24
        if emu:read8(o) & 1 == 1 then
            local ox, oy = emu:read16(o + 0x10), emu:read16(o + 0x12)
            if ox == (x + 7) & 0xFFFF and oy == (y + 7) & 0xFFFF then n = n + 1; gfx = emu:read16(o + 4) end
        end
    end
    return n, gfx
end

test(function()
    newgame()
    for _, b in ipairs(BORDERS) do
        local name, host, x, y, dir, target, objs = table.unpack(b)
        warp(host, x, y); wait(60)
        local seen = {}
        for i, o in ipairs(objs) do
            local n, gfx = look(o[1], o[2]); seen[i] = gfx
            expect(n == 1, name .. ": object " .. i .. " stands across the border (" .. n .. ")")
        end
        shot("kborder_" .. name .. "_before")
        for _ = 1, 4 do if at(target) then break end; step(dir) end
        wait(20)
        expect(at(target), name .. ": crossed; " .. where())
        for i, o in ipairs(objs) do
            local n, gfx = look(o[3], o[4])
            expect(n == 1 and gfx == seen[i], name .. ": object " .. i .. " is still there, once (" .. n .. ")")
        end
        shot("kborder_" .. name .. "_after")
    end
    -- hidden people and cleared trees stay away
    setflag(C.FLAG_BADGE_KANTO_3_GET)
    setflag(0x4C1) -- the saved flag of Route 9's tree (ditto_cleared_obstacles.h)
    warp(C.MAP_PALLET_TOWN, 12, 12)
    warp(C.MAP_CERULEAN_CITY, 47, 18); wait(60)
    expect(look(51, 18) == 0, "the camper is gone with the Thunder Badge")
    expect(look(50, 18) == 0, "a tree cut before does not come back at the border")
    shot("kborder_cerulean_cleared")
    -- the fat man wanders, so only his presence counts
    warp(C.MAP_ROUTE21_NORTH, 9, 1); wait(30)
    local fat = false
    for dx = -3, 3 do for dy = -3, 3 do if look(13 + dx, -3 + dy) > 0 then fat = true end end end
    expect(fat, "Pallet's fat man is seen from Route 21")
    shot("kborder_route21")
end)
