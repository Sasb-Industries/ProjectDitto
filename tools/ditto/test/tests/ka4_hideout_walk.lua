-- Rocket Hideout without spinner tiles: FireRed's spinner floors are plain floor here
-- (the engine has no spinners), so the way from the Game Corner stairs down to B4F must
-- still be walkable. Each floor: walk from the arrival tile to the next stairs.
local LEGS = {
    -- name, map, arrival x, y, tile beside the next stairs, direction into them, next map
    {"B1F", C.MAP_ROCKET_HIDEOUT_B1F, 12, 3, 16, 2, KEY.RIGHT, C.MAP_ROCKET_HIDEOUT_B2F},
    {"B2F", C.MAP_ROCKET_HIDEOUT_B2F, 27, 2, 20, 2, KEY.RIGHT, C.MAP_ROCKET_HIDEOUT_B3F},
    {"B3F", C.MAP_ROCKET_HIDEOUT_B3F, 18, 3, 16, 18, KEY.LEFT, C.MAP_ROCKET_HIDEOUT_B4F},
}
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    for _, l in ipairs(LEGS) do
        local name, m, ax, ay, sx, sy, dir, nextmap = table.unpack(l)
        warp(m, ax, ay)
        expect(go(sx, sy), name .. ": walked to the next stairs (" .. where() .. ")")
        pushwarp(dir)
        expect(at(nextmap), name .. ": went down the stairs (" .. where() .. ")")
    end
    shot("ka4_hideout_b4f_reached")
end)
