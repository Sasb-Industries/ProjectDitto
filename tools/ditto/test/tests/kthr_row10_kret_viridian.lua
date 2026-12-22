-- Story thread: row10, played as tests/kret_viridian.lua plays it, with the new pages watched.
-- Kanto return: Viridian Gym is shut until the eighth Johto badge; GIOVANNI is a real battle that gives
-- the EARTHBADGE and TM26, marks his trainers, arms Route 22 and leaves for good.
test(function()
    kthrWatch({row10 = "machines are in HOENN"})
    kretStart(7, true)
    warp(C.MAP_VIRIDIAN_CITY, 36, 12)
    expect(not step(KEY.UP), "no eighth Johto badge: the door guard blocks the gym (" .. where() .. ")")
    face(KEY.UP); interact(); shot("kret_viridian_1_shut")
    expect(dismiss() > 0, "the guard speaks")

    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_VIRIDIAN_CITY, 36, 11)
    expect(pushwarp(KEY.UP) and at(C.MAP_VIRIDIAN_CITY_GYM), "with the badge the door opens (" .. where() .. ")")
    keBeatKantoTrainers()
    warp(C.MAP_VIRIDIAN_CITY_GYM, 17, 21)
    expect(kspinRoute("UUUUUULLLUULUUURRUUUULLLDLLUUUULLLDDDLLLLUUUL", nil, "gym") and at(C.MAP_VIRIDIAN_CITY_GYM, 2, 3),
        "walked the spinner maze to GIOVANNI (" .. where() .. ")")
    for _, t in ipairs({"TRAINER_KANTO_BLACK_BELT_ATSUSHI", "TRAINER_KANTO_TAMER_COLE", "TRAINER_KANTO_COOLTRAINER_YUJI", "TRAINER_KANTO_LEADER_GIOVANNI"}) do
        clearflag(ktrFlag(ktrId(t)))
    end
    face(KEY.UP)
    hold(KEY.A, 4); wait(100)
    shot("kret_viridian_2_intro")
    expect(kretFight("kret_viridian_3_battle"), "GIOVANNI battles")
    expect(hascontrol(), "back in control (" .. where() .. ")")
    shot("kret_viridian_4_after")
    expect(flag(C.FLAG_BADGE_KANTO_8_GET), "EARTHBADGE")
    expect(flag(C.FLAG_KANTO_STORY_GOT_TM26) and hmcount(C.ITEM_TM26) == 1, "TM26 in the bag")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_BLACK_BELT_ATSUSHI"))) and flag(ktrFlag(ktrId("TRAINER_KANTO_TAMER_COLE"))) and flag(ktrFlag(ktrId("TRAINER_KANTO_COOLTRAINER_YUJI"))), "gym trainers marked beaten")
    expect(var(C.VAR_KANTO_ROUTE22_LATE) == 1, "the late rival is armed")
    expect(objat(2, 2) == nil, "GIOVANNI is gone")
    warp(C.MAP_VIRIDIAN_CITY_GYM, 2, 4)
    expect(objat(2, 2) == nil, "and stays gone on re-entry")
    warp(C.MAP_VIRIDIAN_CITY_GYM, 15, 21)
    face(KEY.UP); interact(); shot("kret_viridian_5_statue")
    expect(dismiss() > 0, "the statue speaks")
    expect(kthrSaw("row10") > 0, "row10: the line was shown (" .. kthrSaw("row10") .. " pages)")
end)
