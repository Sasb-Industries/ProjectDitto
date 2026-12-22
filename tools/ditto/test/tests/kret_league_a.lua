-- Kanto return: the Indigo League, part 1 of 3: from the door, LORELEI then BRUNO, no way back and
-- no skipping. kret_league_b (AGATHA, LANCE) and kret_league_c (the champion, the Hall of Fame,
-- home) start in their own rooms, so the three run independently.
MAX_FRAMES = 60 * 60 * 600
test(function()
    kretStart(8)
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 8)
    expect(go(4, 3), "walked to the door (" .. where() .. ")")
    expect(objat(5, 2) ~= nil and objat(4, 2) == nil, "all badges: the guard has stepped aside")
    shot("kret_league_door")
    go(4, 2)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM), "into Lorelei's room (" .. where() .. ")")
    kretLeagueFight("l", C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, "lorelei")
    kretLeagueFight("b", C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, "bruno")
end)
