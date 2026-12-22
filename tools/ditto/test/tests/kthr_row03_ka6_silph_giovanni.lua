-- Story thread: row03, played as tests/ka6_silph_giovanni.lua plays it, with the new pages watched.
-- Silph Co. 11F: GIOVANNI stops the player below the boardroom, is beaten, and SILPH is
-- cleared: the shared flags are set, the Rockets leave Saffron, the townspeople return, and
-- the PRESIDENT gives the MASTER BALL once.
test(function()
    kthrWatch({row03 = "build two machines"})
    newgame()
    repel()
    keBeatKantoTrainers()
    clearflag(ka4Flag("TRAINER_KANTO_BOSS_GIOVANNI_2"))
    ka6SetDoorFlags(true)
    expect(flag(C.FLAG_KANTO_STORY_SILPH_11F_DOOR), "11F door flag set (" .. tostring(C.FLAG_KANTO_STORY_SILPH_11F_DOOR) .. ")")
    clearflag(C.FLAG_KANTO_STORY_SILPH_CLEARED)
    clearflag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE)
    setvar(C.VAR_KANTO_STORY_SILPH_11F, 0)
    expect(not flag(C.FLAG_KANTO_STORY_SILPH_CLEARED), "SILPH starts uncleared")
    clearparty()
    ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    warp(C.MAP_SILPH_CO_11F, 6, 18)
    expect(go(6, 16), "walked up to the open door (" .. where() .. ")")
    step(KEY.UP)
    wait(90)
    expect(not hascontrol(), "GIOVANNI stops the player")
    shot("ka6_giovanni_intro")
    for _ = 1, 60 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(12)
    end
    expect(ktrInBattle(), "the battle started")
    expect(ktrWinBattle(500), "won (" .. where() .. ")")
    for _ = 1, 60 do
        if hascontrol() then break end
        hold(KEY.B, 4); wait(14)
    end
    wait(60)
    shot("ka6_giovanni_after")
    expect(flag(C.FLAG_KANTO_STORY_SILPH_CLEARED), "FLAG_KANTO_STORY_SILPH_CLEARED is set")
    expect(flag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE), "FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE is set")
    expect(flag(C.FLAG_KANTO_HIDE_SAFFRON_ROCKETS), "Saffron's Rockets are hidden")
    expect(not flag(C.FLAG_KANTO_HIDE_SAFFRON_CIVILIANS), "Saffron's townspeople are shown")
    expect(flag(ka4Flag("TRAINER_KANTO_BOSS_GIOVANNI_2")), "GIOVANNI counts as beaten")
    -- not repeatable
    warp(C.MAP_SILPH_CO_11F, 6, 17)
    expect(go(6, 16), "walked back to the door")
    step(KEY.UP)
    wait(60)
    expect(hascontrol() and not ktrInBattle(), "no second battle")
    -- the PRESIDENT
    expect(talkto(9, 9), "reached the PRESIDENT (" .. where() .. ")")
    shot("ka6_president")
    dismiss(); wait(30)
    expect(ka4Count(C.ITEM_MASTER_BALL) == 1, "got the MASTER BALL (" .. ka4Count(C.ITEM_MASTER_BALL) .. ")")
    expect(flag(C.FLAG_KANTO_GOT_MASTER_BALL_FROM_SILPH), "the flag is set")
    expect(talkto(9, 9), "back at the PRESIDENT")
    dismiss()
    expect(ka4Count(C.ITEM_MASTER_BALL) == 1, "no second MASTER BALL")
    expect(kthrSaw("row03") > 0, "row03: the line was shown (" .. kthrSaw("row03") .. " pages)")
end)
