-- The Hoenn rival's last battle in Victory Road's last passage: it cannot be walked past, losing
-- leaves it waiting, winning ends it. (A boy meets MAY; ksml_rival_brendan is a girl meeting BRENDAN.)
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    setvar(C.VAR_STARTER_MON, 0)
    ktrSetBattleStyle()
    givemon(C.SPECIES_MAGIKARP, 5, C.MOVE_SPLASH)
    repel()
    warp(C.MAP_VICTORY_ROAD_1F, 30, 13)
    step(KEY.UP); step(KEY.UP); wait(150)
    expect(not hascontrol(), "west column: the rival stops the player (" .. where() .. ")")
    shot("ksml_rival_arrives")
    wait(200); shot("ksml_rival_speaks")
    for _ = 1, 80 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "a battle")
    wait(400); shot("ksml_rival_battle")
    local n = 0
    for i = 1, 6 do if ktrEnemy(i) then n = n + 1 end end
    local sp1, l1 = ktrEnemy(1)
    local sp6, l6 = ktrEnemy(6)
    expect(n == 6 and l1 == 87 and l6 == 89 and sp6 == C.SPECIES_BLAZIKEN,
           "Treecko chosen: six, 87-89, BLAZIKEN (" .. tostring(sp1) .. " " .. tostring(sp6) .. ")")
    -- lose
    for _ = 1, 300 do
        if not ktrInBattle() and hascontrol() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(not at(C.MAP_VICTORY_ROAD_1F), "lost: an ordinary blackout (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_BEAT_RIVAL_VICTORY_ROAD), "the battle waits")

    cmd(7)
    for _ = 1, 6 do givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC) end
    repel()
    warp(C.MAP_VICTORY_ROAD_1F, 32, 13)
    step(KEY.UP); step(KEY.UP); wait(150)
    expect(not hascontrol(), "east column too (" .. where() .. ")")
    shot("ksml_rival_east"); wait(150)
    for _ = 1, 80 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ktrInBattle(), "again")
    for _ = 1, 3000 do
        if not ktrInBattle() then break end
        ksmlWin(1)
    end
    wait(100); shot("ksml_rival_after")
    dismiss(200)
    expect(flag(C.FLAG_DITTO_BEAT_RIVAL_VICTORY_ROAD), "beaten")
    wait(60); shot("ksml_rival_gone")
    expect(go(31, 8), "and the passage is open (" .. where() .. ")")
    warp(C.MAP_VICTORY_ROAD_1F, 31, 13)
    expect(go(31, 8) and hascontrol(), "no second scene (" .. where() .. ")")
end)
