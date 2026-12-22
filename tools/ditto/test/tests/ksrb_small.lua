-- Small FireRed pieces: Pewter's JIGGLYPUFF sings, and the sailor at Birth Island's and Navel Rock's harbors
-- takes the player back to Vermilion (nothing sails there yet, but no one may be stuck).
test(function()
    ksstStart(1)
    for i, m in ipairs({C.MAP_KANTO_BIRTH_ISLAND_HARBOR, C.MAP_KANTO_NAVEL_ROCK_HARBOR}) do
        warp(m, 8, 5)
        face(KEY.DOWN); hold(KEY.A, 4); wait(200)
        shot("ksrb_harbor" .. i)
        hold(KEY.A, 4); wait(60)
        ksstRun("ksrb_home" .. i, 100)
        expect(at(C.MAP_VERMILION_CITY), "back to Vermilion (" .. where() .. ")")
    end

    warp(C.MAP_PEWTER_CITY_POKEMON_CENTER_1F, 5, 5)
    expect(talkto(2, 2), "reached JIGGLYPUFF")
    shot("ksrb_jigglypuff")
    wait(500)
    press(KEY.A, 1, 30); dismiss()
    expect(hascontrol(), "the song ends")
end)
