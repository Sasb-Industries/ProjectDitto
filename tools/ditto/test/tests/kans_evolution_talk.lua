-- Viridian's Center: the scientist explains how trade evolutions work here.
test(function()
    kansReady()
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 8, 7)
    expect(talkto(11, 4), "reached the scientist")
    wait(100); shot("kans_evo_1")
    expect(keMessage():find("No need to trade"), "the line: " .. keMessage())
    hold(KEY.A, 4); wait(150); shot("kans_evo_2")
    expect(keMessage():find("STONE"), "stones: " .. keMessage())
    for i = 3, 9 do hold(KEY.A, 4); wait(150); shot("kans_evo_" .. i) end
    expect(keMessage():find("UMBREON"), "EEVEE: " .. keMessage())
    expect(kansPlay(), "it ends")
end)
