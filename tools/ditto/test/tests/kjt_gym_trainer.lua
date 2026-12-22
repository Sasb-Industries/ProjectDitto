-- A Johto gym trainer: Violet Gym's two Bird Keepers stand between the door and FALKNER. Abe
-- (2,10) faces right and spots the player in column 4 or 5; the battle has his generated party
-- in Falkner's stage band; beaten, he stays put and the walk goes on to Rod at (7,6) and then
-- below the leader. FALKNER's real battle follows (area 1).
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()
    warp(C.MAP_VIOLET_GYM, 4, 14)
    wait(30)
    -- up column 4: Abe (2,10), sight 3, sees (3,10)-(5,10)
    expect(go(4, 11), "walked to (4,11) (" .. where() .. ")")
    step(KEY.UP)
    expect(kjtToBattle(900), "Abe spotted the player at (4,10) and the battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    wait(150); shot("kjt_gym_1_abe_intro")
    wait(130)
    -- Violet's stage ("falkner") has trainers at 53-56: party offsets stay within 5 below
    local data = kjtCheckParty("TRAINER_JOHTO_BIRD_KEEPER_ABE", 48, 56)
    expect(data.class == "TRAINER_CLASS_BIRD_KEEPER", "Abe is a BIRD KEEPER")
    wait(60); hold(KEY.A, 4); wait(100); shot("kjt_gym_2_abe_sent_out")
    expect(ktrWinBattle(400), "won against Abe (" .. where() .. ")")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_BIRD_KEEPER_ABE"))), "Abe's trainer flag is set")
    shot("kjt_gym_3_after_abe")

    -- Rod at (7,6) faces left, sight 3: row 6, x = 4-6. A ledge band shuts row 7 from x = 4, so the
    -- way up is the gap at x = 2-3; stepping right along row 6 from (3,6) enters his view at (4,6).
    expect(go(3, 6), "walked on to (3,6) (" .. where() .. ")")
    expect(not ktrInBattle(), "not spotted yet")
    step(KEY.RIGHT)
    expect(kjtToBattle(900), "Rod spotted the player at (4,6) and the battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    kjtCheckParty("TRAINER_JOHTO_BIRD_KEEPER_ROD", 48, 56)
    expect(ktrWinBattle(400), "won against Rod (" .. where() .. ")")
    shot("kjt_gym_4_after_rod")
    -- the way to the leader is open: below FALKNER at (5,1)
    expect(go(5, 2), "walked to below FALKNER (" .. where() .. ")")
    face(KEY.UP)
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_FALKNER1")))
    interact()
    expect(kjtToBattle(600), "FALKNER's battle started (" .. where() .. ")")
    shot("kjt_gym_5_leader")
    ja1Mash("kjt_gym_6_won", 600, 15)
    expect(flag(C.FLAG_BADGE_JOHTO_1_GET), "the win gives the ZEPHYRBADGE")
end)
