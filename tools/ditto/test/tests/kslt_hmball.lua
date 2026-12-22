-- Icefall Cave's HM07 ball gives a Rare Candy (Waterfall is already the player's).
test(function()
    ksltReady()
    warp(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_1F, 12, 17)
    ksltSay(KEY.UP)
    for _ = 1, 8 do hold(KEY.A, 4); wait(40) end
    shot("kslt_hmball")
    expect(flag(C.FLAG_KANTO_HIDE_FOUR_ISLAND_ICEFALL_CAVE_1F_HM07), "the ball is taken")
    shot("kslt_hmball")
end)
