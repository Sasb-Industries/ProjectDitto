-- The area glow on Kanto's and Johto's maps: a few moments of its cycle for Rattata.
test(function()
    newgame()
    kmenNationalDex()
    -- every region and Sevii page must have been visited to be on the screen
    for _, f in ipairs({C.FLAG_KANTO_VISITED_PALLET_TOWN, C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN, C.FLAG_KANTO_VISITED_ONE_ISLAND,
            C.FLAG_KANTO_VISITED_FOUR_ISLAND, C.FLAG_KANTO_VISITED_SIX_ISLAND}) do setflag(f) end
    givemon(C.SPECIES_RATTATA, 5)
    warp(C.MAP_PALLET_TOWN, 9, 9); wait(60)
    kmenDexArea(19, 19)
    for i = 1, 6 do shot("kmen_glow_kanto_" .. i); wait(23) end
    press(KEY.DOWN, 1, 150)
    for i = 1, 6 do shot("kmen_glow_johto_" .. i); wait(23) end
    kmenDexClose()
    expect(hascontrol(), "back in the field")
end)
