-- Vermilion Gym's motorized door: 7 tiles at VRAM tile 880, alternating two frames
-- every 2 frames.
test(function()
    newgame()
    warp(C.MAP_VERMILION_CITY_GYM, 5, 20)
    shot("kanim_vermilion_gym_a")
    local fr = kanim_load("data/tilesets/secondary/kanto_vermilion_gym/anim/motorizeddoor", 2, 7 * 32)
    local t = kanim_trace(880, 7, 120)
    shot("kanim_vermilion_gym_b")
    kanim_verify("vermilion gym door", t, fr, {0,1}, 2)
end)
