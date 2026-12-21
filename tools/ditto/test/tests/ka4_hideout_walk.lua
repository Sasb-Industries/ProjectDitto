-- Rocket Hideout B1F to B4F: the way from the Game Corner stairs down to B4F. B1F has no
-- spinners, so it is walked with go(); B2F and B3F have FireRed's spinner floors, so they are
-- played with the key presses from tools/ditto/check_kanto_spinners.py --route (kspin_hideout
-- checks every stop on the way; this test only needs the end of each leg).
local LEGS = {
    -- name, map, arrival x, y, tile beside the next stairs, direction into them, next map
    {"B1F", C.MAP_ROCKET_HIDEOUT_B1F, 12, 3, 16, 2, KEY.RIGHT, C.MAP_ROCKET_HIDEOUT_B2F},
    {"B2F", C.MAP_ROCKET_HIDEOUT_B2F, 27, 2, 20, 2, KEY.RIGHT, C.MAP_ROCKET_HIDEOUT_B3F,
        "DDDDLLULLULLULU"},
    {"B3F", C.MAP_ROCKET_HIDEOUT_B3F, 18, 3, 16, 18, KEY.LEFT, C.MAP_ROCKET_HIDEOUT_B4F,
        "DLLLLLLDDDLLLLLLDLDLDDLLDDDLLLDDRRLLDDDDDRRRRRUUUUURRRRRURU"},
}
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    for _, l in ipairs(LEGS) do
        local name, m, ax, ay, sx, sy, dir, nextmap, route = table.unpack(l)
        warp(m, ax, ay)
        if route then
            kspinRoute(route)
            expect(at(m, sx, sy), name .. ": played the spinner route to the next stairs (" .. where() .. ")")
        else
            expect(go(sx, sy), name .. ": walked to the next stairs (" .. where() .. ")")
        end
        pushwarp(dir)
        expect(at(nextmap), name .. ": went down the stairs (" .. where() .. ")")
    end
    shot("ka4_hideout_b4f_reached")
end)
