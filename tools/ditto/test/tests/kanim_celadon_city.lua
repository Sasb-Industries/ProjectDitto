-- Celadon City's fountain (Kanto Celadon secondary tileset): 8 tiles at VRAM tile 744,
-- steps every 12 frames through 5 frames. The primary's flowers run on the same map.
test(function()
    newgame()
    warp(C.MAP_CELADON_CITY, 11, 22)
    shot("kanim_celadon_a")
    local fnt = kanim_load("data/tilesets/secondary/kanto_celadon_city/anim/fountain", 5, 8 * 32)
    local flw = kanim_load("data/tilesets/primary/kanto_general/anim/flower", 5, 4 * 32)
    local tfn, tfl = {}, {}
    for i = 1, 400 do
        tfn[i] = kanim_snap(744, 8); tfl[i] = kanim_snap(508, 4)
        if i == 200 then shot("kanim_celadon_b") end
        wait(1)
    end
    kanim_verify("fountain", tfn, fnt, {0,1,2,3,4}, 12)
    kanim_verify("flowers on Celadon", tfl, flw, {0,1,2,3,4}, 16)
end)
