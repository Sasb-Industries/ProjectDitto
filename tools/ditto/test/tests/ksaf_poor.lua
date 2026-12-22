-- FireRed turns away a player without ¥500; here the attendant takes what they have.
test(function()
    ksafReady(120)
    expect(ksafEnter("ksaf_poor"), "¥120 gets in (" .. where() .. ")")
    expect(ksafMoney() == 0 and ksafBalls() == 30 and ksafInGame(), "took everything, 30 balls")
    ksafSetMoney(0)
    warp(C.MAP_FUCHSIA_CITY, 20, 20)
    setflag(C.FLAG_SYS_SAFARI_MODE); clearflag(C.FLAG_SYS_SAFARI_MODE)
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4)
    expect(ksafEnter() and ksafInGame() and ksafMoney() == 0, "¥0 gets in too")
end)

