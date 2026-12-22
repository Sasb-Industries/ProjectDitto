-- A girl meets BRENDAN, whose team follows her starter (Mudkip: SCEPTILE).
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    ksmlSetGender(1)
    setvar(C.VAR_STARTER_MON, 2)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    repel()
    warp(C.MAP_VICTORY_ROAD_1F, 31, 13)
    step(KEY.UP); step(KEY.UP); wait(300)
    shot("ksml_rival_brendan")
    for _ = 1, 80 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    wait(400); shot("ksml_rival_brendan_battle")
    local sp6 = ktrEnemy(6)
    expect(ktrInBattle() and sp6 == C.SPECIES_SCEPTILE, "BRENDAN with SCEPTILE (" .. tostring(sp6) .. ")")
end)
