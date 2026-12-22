-- Mt. Ember's steam (Kanto Mt. Ember secondary tileset): 8 tiles at VRAM tile 896, one of
-- 4 frames every 16 frames.
test(function()
    newgame()
    warp(C.MAP_MT_EMBER_SUMMIT_PATH_2F, 8, 38)
    shot("ksev_steam")
    local f = kanim_load("data/tilesets/secondary/kanto_mt_ember/anim/steam", 4, 8 * 32)
    local t = kanim_trace(896, 8, 300)
    kanim_verify("Mt. Ember steam", t, f, {0, 1, 2, 3}, 16)
end)
