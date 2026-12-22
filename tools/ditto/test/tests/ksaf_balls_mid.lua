-- The last SAFARI BALL misses: the game ends mid-battle and the entrance says goodbye.
test(function()
    ksafReady(1000)
    expect(ksafEnter(), "entered")
    expect(ksafEncounter(), "a wild battle")
    emu:write8(sym("gNumSafariBalls"), 1)
    ksafSetStruct(KSAF_CATCH, 1); ksafSetStruct(KSAF_ESCAPE, 0)
    ksafPick(1)
    for i = 1, 60 do
        wait(60)
        if at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE) then break end
        if i == 6 or i == 9 then shot("ksaf_outmid_battle" .. i) end
        hold(KEY.B, 4)
    end
    wait(100); shot("ksaf_outmid_entrance")
    expect(ksafFinishAtEntrance(), "at the entrance with control (" .. where() .. ")")
    expect(at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4), "walked out to the middle (" .. where() .. ")")
    expect(not ksafInGame() and ksafBalls() == 0, "game over, no balls")
    expect(not flag(C.FLAG_KANTO_SAFARI_OUT_OF_BALLS) and not flag(C.FLAG_KANTO_SAFARI_GAME_OVER), "exit flags cleared")
    shot("ksaf_outmid_done")
    -- the counter asks again, and a second game starts clean
    expect(ksafEnter(), "a second game")
    expect(ksafBalls() == 30 and ksafSteps() == 600 and ksafMoney() == 0, "fresh game")
end)
