-- FireRed's field obstacles as Emerald objects: the cut tree in south Viridian City falls
-- to Cut and stays gone after leaving; the boulder in the Fuchsia warden's house moves
-- with Strength.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM04)
    givemon(C.SPECIES_TROPIUS, 50, C.MOVE_CUT, C.MOVE_STRENGTH)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE_KANTO_5_GET)

    -- Cut: the tree at (11,24), from (11,25).
    warp(C.MAP_VIRIDIAN_CITY, 11, 27)
    expect(go(11, 25), "walked below the cut tree (" .. where() .. ")")
    face(KEY.UP)
    expect(keObjectAt(11, 24) ~= nil and not step(KEY.UP), "the cut tree at (11,24) blocks the way")
    shot("kanto_events_cut_before")
    expect(keCut(), "used Cut (" .. where() .. ")")
    shot("kanto_events_cut_after")
    expect(step(KEY.UP) and at(C.MAP_VIRIDIAN_CITY, 11, 24), "and walked through (" .. where() .. ")")
    warp(C.MAP_VIRIDIAN_CITY_POKEMON_CENTER_1F, 7, 6)
    warp(C.MAP_VIRIDIAN_CITY, 11, 27); wait(30)
    expect(keObjectAt(11, 24) == nil, "the cut tree stays gone after leaving the city")

    -- Strength: the boulder at (11,6), pushed west from (12,6).
    warp(C.MAP_FUCHSIA_CITY_WARDENS_HOUSE, 12, 7)
    expect(go(12, 6), "walked beside the boulder (" .. where() .. ")")
    face(KEY.LEFT); interact()
    shot("kanto_events_strength_prompt")
    hold(KEY.A, 4); wait(60) -- YES
    for _ = 1, 10 do if hascontrol() then break end hold(KEY.A, 4); wait(60) end
    expect(flag(C.FLAG_SYS_USE_STRENGTH), "Strength is in use")
    hold(KEY.LEFT, 40); wait(60)
    shot("kanto_events_strength_pushed")
    expect(keObjectAt(10, 6) ~= nil and keObjectAt(11, 6) == nil, "the boulder moved to (10,6) (" .. where() .. ")")
end)
