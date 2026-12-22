-- Red on Mt. Silver: a loss (whiteout to the mountain's Pokemon Center, Red waits), a win (he
-- leaves, the credits roll, Continue wakes the player at the Center, saved), the walk back to
-- the League gate, then a second Hall of Fame that brings him back and leaves the save whole.
test(function()
    ke2eActive = true
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE05_GET, C.FLAG_DITTO_JOHTO_GATE_OPEN}) do setflag(f) end
    kjtBeatAll()
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_RED1")))
    giveitem(C.ITEM_HM03)
    givemon(C.SPECIES_CATERPIE, 3, C.MOVE_TACKLE)
    ktrSetBattleStyle()
    expect(kredHallOfFame(), "the first Hall of Fame (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_HIDE_RED_IN_MT_SILVER), "Red is on the mountain")

    -- A loss. The Center sets the respawn, as on the way up.
    warp(C.MAP_SILVER_CAVE_POKECENTER_1F, 3, 6)
    wait(30)
    expect(kredChallenge(), "Red fights")
    wait(400)
    kredShot("battle_start")
    kjtCheckParty("TRAINER_JOHTO_RED1", 100, 100)
    for _ = 1, 1500 do
        if map() == C.MAP_SILVER_CAVE_OUTSIDE and hascontrol() then break end
        hold(KEY.A, 4); wait(24)
    end
    expect(at(C.MAP_SILVER_CAVE_OUTSIDE, 23, 20) and hascontrol(), "a loss wakes the player at the mountain's Center (" .. where() .. ")")
    kredShot("lost")
    expect(not flag(C.FLAG_JOHTO_HIDE_RED_IN_MT_SILVER), "and Red waits")

    -- A win.
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_FLASH)
    expect(kredChallenge(), "Red fights again")
    expect(kredWinBattle(), "beaten")
    local credits, n = false, 0
    local overworld = sym("CB2_Overworld") & ~1
    for i = 1, 3000 do
        local cb = emu:read32(SYM.gMain + 4) & ~1
        if cb == (sym("CB2_Credits") & ~1) then credits = true; break end
        if cb == overworld and i % 4 == 1 and n < 24 then n = n + 1; shot("kred_scene_" .. n) end
        hold(KEY.A, 4); wait(16)
    end
    expect(credits, "the credits roll")
    wait(900)
    shot("kred_credits")
    expect(kredUntil(C.MAP_SILVER_CAVE_OUTSIDE, 23, 20), "after the credits, Continue wakes the player at Mt. Silver (" .. where() .. ")")
    kredShot("after_credits")
    expect(flag(C.FLAG_JOHTO_HIDE_RED_IN_MT_SILVER), "the save kept that Red has left")
    expect(flag(C.FLAG_SYS_GAME_CLEAR), "still champion")
    expect(flag(C.FLAG_JOHTO_VISITED_SILVER_CAVE), "Silver Cave is a Fly spot")
    expect(kredRespawnMap() == C.MAP_SILVER_CAVE_OUTSIDE, "the respawn point is Mt. Silver's Center")
    local hp = sym("gPlayerParty") + 86
    expect(emu:read16(hp) == emu:read16(hp + 2), "the party is healed")
    warp(C.MAP_SILVER_CAVE_ROOM_3, 9, 11)
    wait(60)
    face(KEY.UP); interact()
    kredShot("empty")
    expect(hascontrol() and not ktrInBattle(), "nobody is there")

    -- Out again: from the mountain back to the League gate on foot.
    warp(C.MAP_SILVER_CAVE_OUTSIDE, 23, 21)
    expect(ke2eGo(39, 31), "to the east edge (" .. where() .. ")")
    step(KEY.RIGHT); wait(60)
    expect(map() == C.MAP_ROUTE_28, "onto Route 28 (" .. where() .. ")")
    repel()
    expect(go(17, 9), "to the pond (" .. where() .. ")")
    face(KEY.RIGHT); interact(); ke2eRead(); wait(60)
    walk(KEY.RIGHT, 6)
    expect(go(33, 6), "to the gate's door (" .. where() .. ")")
    step(KEY.UP); wait(90)
    expect(map() == C.MAP_VICTORY_ROAD_GATE, "back at the League gate (" .. where() .. ")")
    kredShot("back_at_gate")

    -- A second Hall of Fame: the save is whole, and Red is back.
    expect(kredHallOfFame(), "a second Hall of Fame and credits (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_HIDE_RED_IN_MT_SILVER), "Red is back")
    expect(kredChallenge(), "and fights again")
end)
