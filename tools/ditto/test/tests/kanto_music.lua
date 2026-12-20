-- Battle music: Kanto trainers and Kanto maps' wild battles use FireRed's songs
-- (MUS_RG_VS_*), chosen as FireRed's GetBattleBGM does; Hoenn keeps Emerald's. The song is
-- read from the music player (helpers/kanto_music.lua).
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()

    -- trainers
    warp(C.MAP_ROUTE1, 12, 7)
    kmusTrainer("Kanto Youngster", ktrId("TRAINER_KANTO_YOUNGSTER_BEN"),
        C.MUS_RG_VS_TRAINER, "MUS_RG_VS_TRAINER", "kanto_music_trainer")
    expect(ktrWinBattle(300), "won against the Youngster")
    kmusTrainer("Kanto gym leader Brock", ktrId("TRAINER_KANTO_LEADER_BROCK"),
        C.MUS_RG_VS_GYM_LEADER, "MUS_RG_VS_GYM_LEADER", "kanto_music_leader")
    expect(ktrWinBattle(300), "won against Brock")
    warp(C.MAP_ROUTE102, 12, 11)
    kmusTrainer("Hoenn trainer Allen", C.TRAINER_ALLEN,
        C.MUS_VS_TRAINER, "MUS_VS_TRAINER", "kanto_music_hoenn_trainer")
    expect(ktrWinBattle(300), "won against Allen")

    -- wild
    warp(C.MAP_ROUTE1, 12, 7)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    expect(kwildPace(11, 20, 400), "Route 1: a wild battle started (" .. where() .. ")")
    wait(120)
    expect(kmusWaitFor(C.MUS_RG_VS_WILD, 400), "Route 1 wild plays MUS_RG_VS_WILD (playing id "
        .. tostring(kmusPlaying()) .. ")")
    shot("kanto_music_wild")
    expect(fleebattle(), "ran away from the Route 1 battle")

    warp(C.MAP_ROUTE101, 12, 11)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    expect(kwildPace(12, 15, 400), "Route 101: a wild battle started (" .. where() .. ")")
    wait(120)
    expect(kmusWaitFor(C.MUS_VS_WILD, 400), "Route 101 wild plays MUS_VS_WILD (playing id "
        .. tostring(kmusPlaying()) .. ")")
    shot("kanto_music_hoenn_wild")
    expect(fleebattle(), "ran away from the Route 101 battle")
end)
