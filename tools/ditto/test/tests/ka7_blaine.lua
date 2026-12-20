-- Area 7, Cinnabar Gym: with the six quiz doors open (they stay open across a reload, from the
-- flags) the gym can be walked from the door to BLAINE, who is a real battle: VOLCANOBADGE (Kanto
-- badge 7), TM38 once, the gym's trainers marked beaten, no second TM38.
test(function()
    ka7Start(6)
    ka5FastText()
    keBeatKantoTrainers()
    for _, f in ipairs({C.FLAG_KANTO_STORY_CINNABAR_QUIZ_1, C.FLAG_KANTO_STORY_CINNABAR_QUIZ_2,
            C.FLAG_KANTO_STORY_CINNABAR_QUIZ_3, C.FLAG_KANTO_STORY_CINNABAR_QUIZ_4,
            C.FLAG_KANTO_STORY_CINNABAR_QUIZ_5, C.FLAG_KANTO_STORY_CINNABAR_QUIZ_6}) do setflag(f) end
    -- the player has the Secret Key's flag: the city's gym door is open
    setflag(C.FLAG_KANTO_ITEM_POKEMON_MANSION_B1F_SECRET_KEY)

    warp(C.MAP_CINNABAR_ISLAND, 20, 6)
    local m = map()
    walk(KEY.UP, 2)
    leftmap(m)
    expect(map() == C.MAP_CINNABAR_ISLAND_GYM, "and into the gym " .. where())
    shot("ka7_blaine_1_door")
    expect(goany(5, 5), "walked through the opened quiz doors to BLAINE " .. where())
    shot("ka7_blaine_2_platform")
    face(KEY.UP)
    expect(not flag(C.FLAG_BADGE_KANTO_7_GET) and ka5Count(C.ITEM_TM38) == 0, "no badge or TM38 yet")
    local erik = ktrFlag(ktrId("TRAINER_KANTO_SUPER_NERD_ERIK"))
    clearflag(erik)
    clearflag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_BLAINE")))
    interact()
    shot("ka7_blaine_3_intro")
    local began = false
    for _ = 1, 150 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(25)
    end
    expect(began, "BLAINE's battle started")
    local sp, lvl = ktrEnemy(1)
    expect(sp ~= nil and lvl >= 30, "his lead is a real Pokemon (species " .. tostring(sp) .. ", Lv " .. tostring(lvl) .. ")")
    expect(ktrWinBattle(900), "won the battle")
    wait(60)
    shot("ka7_blaine_4_badge")
    ka5Advance(60)
    expect(flag(C.FLAG_BADGE_KANTO_7_GET), "the VOLCANOBADGE (Kanto badge 7) is set")
    expect(ka5Count(C.ITEM_TM38) == 1 and flag(C.FLAG_KANTO_STORY_GOT_TM38), "TM38 is given once")
    expect(flag(erik), "the gym's trainers are marked beaten (Erik)")
    shot("ka7_blaine_5_tm")
    face(KEY.UP); interact()
    ka5Advance(30)
    shot("ka7_blaine_6_after")
    expect(ka5Count(C.ITEM_TM38) == 1 and not ktrInBattle() and hascontrol(), "a second talk only repeats his advice")
end)
