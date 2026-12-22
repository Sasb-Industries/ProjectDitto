-- Kanto return: the Indigo League, part 2 of 3: AGATHA then LANCE, starting at AGATHA's door as
-- BRUNO's room leaves the player (VAR_KANTO_LEAGUE_ROOM 2).
MAX_FRAMES = 60 * 60 * 600
test(function()
    kretStart(8)
    setvar(C.VAR_KANTO_LEAGUE_ROOM, 2)
    warp(C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, 6, 12)
    wait(100)
    kretLeagueFight("a", C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_LANCES_ROOM, "agatha")
    -- Lance's corridor walks the player to him
    wait(100); kretAdvance(100)
    shot("kret_league_lance_entered")
    expect(at(C.MAP_POKEMON_LEAGUE_LANCES_ROOM, 6, 12) or at(C.MAP_POKEMON_LEAGUE_LANCES_ROOM), "walked in (" .. where() .. ")")
    expect(go(6, 9), "up to Lance (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    expect(kretFight("kret_league_lance_battle"), "Lance battles")
    kretAdvance(200)
    shot("kret_league_lance_after")
    go(6, 6)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM), "to the champion (" .. where() .. ")")
end)
