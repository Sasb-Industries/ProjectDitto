-- Battle music for Johto (src/pokemon.c GetBattleBGM): Johto trainers and Johto maps' wild
-- battles use Crystal's songs, chosen as Crystal does by class: leaders, the rival, Team Rocket,
-- Red; everyone else the plain trainer song. Hoenn is unaffected (kanto_music covers that).
-- Encounter songs are checked in kjt_route_trainer.
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()
    warp(C.MAP_ROUTE_30, 8, 28)

    kmusTrainer("Johto youngster", kjtId("TRAINER_JOHTO_YOUNGSTER_JOEY1"),
        C.MUS_GSC_JOHTO_TRAINER_BATTLE, "MUS_GSC_JOHTO_TRAINER_BATTLE", "kjt_music_trainer")
    expect(ktrWinBattle(300), "won against the Youngster")
    kjtFreshLead()
    kmusTrainer("Johto gym leader Falkner", kjtId("TRAINER_JOHTO_FALKNER1"),
        C.MUS_GSC_JOHTO_GYM_LEADER_BATTLE, "MUS_GSC_JOHTO_GYM_LEADER_BATTLE", "kjt_music_leader")
    expect(ktrWinBattle(300), "won against Falkner")
    kjtFreshLead()
    kmusTrainer("Johto rival", kjtId("TRAINER_JOHTO_RIVAL1_1_CHIKORITA"),
        C.MUS_GSC_RIVAL_BATTLE, "MUS_GSC_RIVAL_BATTLE", "kjt_music_rival")
    expect(ktrWinBattle(300), "won against the rival")
    kjtFreshLead()
    kmusTrainer("Rocket grunt", kjtId("TRAINER_JOHTO_GRUNTM_20"),
        C.MUS_GSC_ROCKET_BATTLE, "MUS_GSC_ROCKET_BATTLE", "kjt_music_rocket")
    expect(ktrWinBattle(300), "won against the Rocket grunt")
    kjtFreshLead()
    warp(C.MAP_ROUTE102, 12, 11)
    kmusTrainer("Hoenn trainer Allen", C.TRAINER_ALLEN,
        C.MUS_VS_TRAINER, "MUS_VS_TRAINER", "kjt_music_hoenn_trainer")
    expect(ktrWinBattle(300), "won against Allen")
    kjtFreshLead()
    warp(C.MAP_ROUTE1, 12, 7)
    kmusTrainer("Kanto trainer Ben", ktrId("TRAINER_KANTO_YOUNGSTER_BEN"),
        C.MUS_RG_VS_TRAINER, "MUS_RG_VS_TRAINER", "kjt_music_kanto_trainer")
    expect(ktrWinBattle(300), "won against the Kanto Youngster")

    -- wild, on a Johto map and on a Hoenn one
    warp(C.MAP_ROUTE_29, 12, 6)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    expect(kwildPace(11, 16, 600), "Route 29: a wild battle started (" .. where() .. ")")
    wait(120)
    -- Crystal plays its night wild song from 18:00 to 3:59; the emulator's clock is the host's
    local hour = tonumber(os.date("%H"))
    local night = hour >= 18 or hour < 4
    local song, songName = C.MUS_GSC_JOHTO_WILD_BATTLE, "MUS_GSC_JOHTO_WILD_BATTLE"
    if night then song, songName = C.MUS_GSC_JOHTO_WILD_BATTLE_NIGHT, "MUS_GSC_JOHTO_WILD_BATTLE_NIGHT" end
    expect(kmusWaitFor(song, 400), "Route 29 wild plays " .. songName .. " at hour " .. hour .. " (playing id "
        .. tostring(kmusPlaying()) .. ")")
    shot("kjt_music_wild")
    expect(fleebattle(), "ran away from the Route 29 battle")

    warp(C.MAP_ROUTE101, 12, 11)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    expect(kwildPace(12, 15, 400), "Route 101: a wild battle started (" .. where() .. ")")
    wait(120)
    expect(kmusWaitFor(C.MUS_VS_WILD, 400), "Route 101 wild still plays MUS_VS_WILD (playing id "
        .. tostring(kmusPlaying()) .. ")")
    expect(fleebattle(), "ran away from the Route 101 battle")

    -- Red: Crystal's champion song (the battle itself is not fought out)
    warp(C.MAP_ROUTE_30, 8, 28)
    kmusTrainer("Red", kjtId("TRAINER_JOHTO_RED1"),
        C.MUS_GSC_CHAMPION_BATTLE, "MUS_GSC_CHAMPION_BATTLE", "kjt_music_red")
end)
