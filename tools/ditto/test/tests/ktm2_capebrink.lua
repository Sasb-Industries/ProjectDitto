-- Cape Brink's starter move: three lessons, then no more.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    ktrSetBattleStyle(); repel()
    local M = C.MAP_TWO_ISLAND_CAPE_BRINK_HOUSE
    for n = 1, 3 do
        cmd(7); givemon(C.SPECIES_VENUSAUR, 60, C.MOVE_TACKLE)
        ksltFriend()
        warp(M, 4, 6) -- a fresh visit: he teaches once per visit
        expect(talkto(4, 4), "reached")
        expect(kansUntil("worthy", 14), "offer " .. n .. ": " .. keMessage())
        expect(kansTeach(1, "ktm2_cape" .. n), "lesson " .. n)
        expect(kitmHasMove(0, C.MOVE_FRENZY_PLANT), "knows FRENZY PLANT " .. n)
        dismiss()
    end
    cmd(7); givemon(C.SPECIES_VENUSAUR, 60, C.MOVE_TACKLE)
    ksltFriend()
    warp(M, 4, 6)
    talkto(4, 4); wait(150); shot("ktm2_cape_spent")
    expect(kansPlay(20), "he has no more to teach: control back")
    expect(not kitmHasMove(0, C.MOVE_FRENZY_PLANT), "not taught")
end)
