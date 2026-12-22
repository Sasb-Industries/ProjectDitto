-- Link attendants whose service is closed say a line that promises nothing; the cable counter is open.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEDEX_GET) -- the cable counter opens with the Pokédex, as in Emerald
    warp(C.MAP_CELADON_CITY_POKEMON_CENTER_2F, 6, 6); wait(40)
    for _, t in ipairs({{6, 2, "UNION ROOM is closed"}, {2, 2, "no service"}, {10, 2, "CABLE CLUB"}}) do
        expect(go(t[1], t[2] + 2) or go(t[1], t[2] + 1), "stood before the counter at " .. t[1])
        face(KEY.UP); interact(); wait(90)
        expect(keMessage():gsub("\n", " "):find(t[3]) ~= nil, "says: " .. keMessage():gsub("\n", " "))
        shot("klft_2f_" .. t[1])
        advance(20)
    end
    warp(C.MAP_FOUR_ISLAND_HOUSE2, 4, 6); wait(40)
    expect(talkto(4, 4), "sticker man"); wait(90); shot("klft_sticker"); advance(30)
    warp(C.MAP_CELADON_CITY_CONDOMINIUMS_ROOF_ROOM, 4, 4); wait(40)
    expect(go(4, 2), "below the blackboard"); face(KEY.UP); interact(); wait(90)
    shot("klft_board")
    expect(keMessage():find("lecture") ~= nil, "board: " .. keMessage()); advance(30)
    warp(C.MAP_TWO_ISLAND_JOYFUL_GAME_CORNER, 3, 4); wait(40)
    face(KEY.UP)
    expect(go(1, 2), "below the records"); face(KEY.UP); interact(); wait(90)
    shot("klft_records")
    expect(keMessage():find("blank") ~= nil, "records board: " .. keMessage()); advance(30)
end)
