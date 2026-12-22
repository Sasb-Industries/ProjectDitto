-- FireRed's General-tileset animations on Pallet Town: the pond's shoreline (sand water's
-- edge, 18 tiles at VRAM tile 464, steps every 8 frames, 8 frames), the water current and
-- land water's edge (48 tiles at 416, every 16 frames, 8 frames) and the flower patch
-- (4 tiles at 508, every 16 frames, 5 frames). See helpers/kanim.lua for how it checks.
test(function()
    newgame()
    warp(C.MAP_PALLET_TOWN, 8, 15)
    shot("kanim_pallet_a")
    local sand = kanim_load("data/tilesets/primary/kanto_general/anim/sandwatersedge", 8, 18 * 32)
    local cur = kanim_load("data/tilesets/primary/kanto_general/anim/water_current_landwatersedge", 8, 48 * 32)
    local flw = kanim_load("data/tilesets/primary/kanto_general/anim/flower", 5, 4 * 32)
    -- read all three ranges in the same 400 frames
    local ts, tc, tf = {}, {}, {}
    for i = 1, 400 do
        ts[i] = kanim_snap(464, 18); tc[i] = kanim_snap(416, 48); tf[i] = kanim_snap(508, 4)
        if i == 200 then shot("kanim_pallet_b") end
        wait(1)
    end
    kanim_verify("sand water's edge", ts, sand, {0,1,2,3,4,5,6,7}, 8)
    kanim_verify("water current", tc, cur, {0,1,2,3,4,5,6,7}, 16)
    kanim_verify("flowers", tf, flw, {0,1,2,3,4}, 16)
end)
