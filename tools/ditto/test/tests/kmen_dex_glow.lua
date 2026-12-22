-- The area glow on Kanto's and Johto's maps: a few moments of its cycle for Rattata.
test(function()
    newgame()
    kmenNationalDex()
    givemon(C.SPECIES_RATTATA, 5)
    warp(C.MAP_PALLET_TOWN, 9, 9); wait(60)
    kmenDexArea(19, 19)
    for i = 1, 6 do shot("kmen_glow_kanto_" .. i); wait(23) end
    press(KEY.DOWN, 1, 150)
    for i = 1, 6 do shot("kmen_glow_johto_" .. i); wait(23) end
    kmenDexClose()
    expect(hascontrol(), "back in the field")
end)
