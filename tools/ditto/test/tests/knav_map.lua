-- NAVEL ROCK on the maps: the wall map on the island shows the Sevii page with the player's head, and
-- the Pokedex area page marks RAIKOU and ENTEI there (screenshots knav_wallmap, knav_area_*).
test(function()
    newgame()
    kmenNationalDex()
    for _, f in ipairs({C.FLAG_KANTO_VISITED_PALLET_TOWN, C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN,
            C.FLAG_KANTO_VISITED_ONE_ISLAND, C.FLAG_DITTO_HEARD_NAVEL_RUMOUR}) do setflag(f) end
    givemon(C.SPECIES_RAIKOU, 5)
    givemon(C.SPECIES_ENTEI, 5)
    warp(C.MAP_KANTO_NAVEL_ROCK_EXTERIOR, 9, 12); wait(60)
    kmapOpenWallMap()
    shot("knav_wallmap")
    local px, py = kmapPlayerIcon()
    expect(px ~= nil, "the head icon is on the Sevii map (" .. tostring(px) .. "," .. tostring(py) .. ")")
    kmapCloseWallMap()
    for _, s in ipairs({{"raikou", 243}, {"entei", 244}}) do
        kmenDexArea(s[2], 243)
        shot("knav_area_" .. s[1] .. "_from_island")
        kmenDexClose()
        expect(hascontrol(), s[1] .. ": back")
    end
    -- from Vermilion the page can be turned to
    warp(C.MAP_VERMILION_CITY, 23, 30); wait(60)
    kmenDexArea(243, 243)
    for i = 1, 5 do
        shot("knav_area_raikou_turn" .. i)
        if i == 4 then for f = 1, 8 do wait(9); shot("knav_area_blink" .. f) end end
        press(KEY.DOWN, 1, 150)
    end
    kmenDexClose()
end)
