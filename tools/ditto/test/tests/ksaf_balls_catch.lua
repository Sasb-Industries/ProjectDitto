-- The last SAFARI BALL catches: the announcer ends the game and the player is shown out.
test(function()
    ksafReady(1000)
    expect(ksafEnter(), "entered")
    expect(ksafEncounter(), "a wild battle")
    emu:write8(sym("gNumSafariBalls"), 1)
    emu:write16(ksafFoe() + 0x28, 1); emu:write32(ksafFoe() + 0x4C, 7)
    ksafPick(1)
    for _ = 1, 60 do
        if at(C.MAP_SAFARI_ZONE_CENTER) and emu:read8(sym("gPlayerPartyCount")) == 2 then break end
        wait(60); hold(KEY.B, 4)
    end
    wait(100); shot("ksaf_lastcatch_announce")
    expect(ksafFinishAtEntrance("ksaf_lastcatch"), "at the entrance (" .. where() .. ")")
    expect(at(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4), "walked two steps down (" .. where() .. ")")
    expect(not ksafInGame() and ksafBalls() == 0 and emu:read8(sym("gPlayerPartyCount")) == 2, "kept the catch, game over")
end)
