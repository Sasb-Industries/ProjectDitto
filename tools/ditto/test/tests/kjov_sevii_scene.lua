-- Bill's scene outside Cinnabar Gym, walked out of the real door, photographed throughout.
test(function()
    ksstStart(6)
    setflag(C.FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY)
    kantobadges(7)
    warp(C.MAP_CINNABAR_ISLAND_GYM, 25, 21)
    wait(60)
    for i = 1, 6 do step(KEY.DOWN) end
    for i = 1, 26 do hold(KEY.A, 4); wait(50) end
    for i = 1, 110 do
        wait(14)
        if i % 4 == 0 then hold(KEY.A, 4) end
        shot(string.format("kjov_sevii_%03d", i))
    end
end)
