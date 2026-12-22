-- Area 4: the sages in the Tin Tower entrance and the Wise Trio block until FLAG_JOHTO_STORY_GOT_CLEAR_BELL
-- (set by hand here; area 7 sets it) and let the player through after.
test(function()
    ja4Ready()
    setflag(C.FLAG_BADGE_JOHTO_4_GET)

    -- Phase 1: Fog Badge in hand, Radio Tower not cleared: the entrance sage lets the player past.
    setvar(C.VAR_JOHTO_TIN_TOWER_SAGE_SCENE, 1)
    clearflag(C.FLAG_JOHTO_HIDE_RANG_CLEAR_BELL_2)
    warp(C.MAP_ECRUTEAK_TIN_TOWER_ENTRANCE, 5, 8); wait(30)
    face(KEY.UP); step(KEY.UP); step(KEY.UP)
    local x, y = pos()
    expect(map() == C.MAP_ECRUTEAK_TIN_TOWER_ENTRANCE and hascontrol(), "no block with the badge before the Radio Tower (" .. where() .. ")")

    -- The Wise Trio's room without the bell: the sage at (7,5) pushes the player back from (7,4).
    warp(C.MAP_WISE_TRIOS_ROOM, 6, 4); wait(30)
    expect(ja4Here(7, 5) and ja4Here(6, 2) and not ja4Here(4, 2), "three talkers, no trainers, before the bell")
    shot("ja4_trio_talkers")
    step(KEY.RIGHT)
    wait(40); shot("ja4_trio_block_1")
    for i = 1, 20 do if hascontrol() then break end; hold(KEY.A, 4); wait(30) end
    wait(20); shot("ja4_trio_block_2")
    x, y = pos()
    expect(map() == C.MAP_WISE_TRIOS_ROOM and x == 5 and y == 4, "pushed back two steps, still in the room (" .. where() .. ")")

    -- Radio Tower cleared, no bell: the entrance sages step in front of the player.
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    warp(C.MAP_ECRUTEAK_TIN_TOWER_ENTRANCE, 4, 9); wait(30)
    expect(ja4Here(4, 6) and not ja4Here(5, 6), "Crystal's BlockTower shows the left-hand sage")
    shot("ja4_sage_before")
    step(KEY.UP); step(KEY.UP)   -- onto (4,7): the left trigger
    wait(60); shot("ja4_sage_blocks_left")
    expect(ja4Here(4, 6) and not ja4Here(5, 6), "the sage stepped in front of the player (" .. where() .. ")")
    local px, py = pos()
    face(KEY.UP); step(KEY.UP)
    px, py = pos()
    expect(py >= 7, "the sage blocks the way north (" .. where() .. ")")
    interact(); wait(20); shot("ja4_sage_talk")
    expect(keMessage():find("momentous", 1, true) ~= nil, "the sage asks the player to leave (" .. ja4Msg() .. ")")
    advance(20)

    -- With the bell the sage hears it and opens the way.
    setflag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL)
    face(KEY.UP); interact(); wait(20)
    expect(keMessage():find("sound of that CLEAR BELL", 1, true) ~= nil or keMessage():find("Ah", 1, true) ~= nil, "the sage hears the CLEAR BELL (" .. ja4Msg() .. ")")
    advance(30)
    expect(var(C.VAR_JOHTO_TIN_TOWER_SAGE_SCENE) == 1, "the scene is off")
    shot("ja4_sage_opens")

    -- Wise Trio with the bell: three trainers, Koji opens the way.
    warp(C.MAP_WISE_TRIOS_ROOM, 7, 5); wait(30)
    expect(ja4Here(4, 2) and ja4Here(4, 6) and ja4Here(6, 4) and not ja4Here(6, 2), "three trainers, no talkers, with the bell")
    shot("ja4_trio_trainers")
    expect(not flag(C.FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE), "Koji has not yet let the player through")
    for _, id in ipairs({"TRAINER_JOHTO_SAGE_GAKU", "TRAINER_JOHTO_SAGE_MASA"}) do setflag(ktrFlag(kjtId(id))) end
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_SAGE_KOJI")))
    warp(C.MAP_WISE_TRIOS_ROOM, 7, 4); face(KEY.LEFT); wait(10)
    face(KEY.LEFT); interact()
    expect(ka2ToBattle(300), "Koji's battle started")
    expect(ktrWinBattle(900), "won against Koji")
    for i = 1, 40 do
        if i > 3 and not ktrInBattle() and hascontrol() then break end
        hold(KEY.A, 4); wait(30)
        if i == 6 then shot("ja4_trio_koji_speech") end
    end
    wait(30); shot("ja4_trio_koji_after")
    expect(flag(C.FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE) and var(C.VAR_JOHTO_WISE_TRIO_SCENE) == 1, "Koji lets the player through")
    expect(hascontrol(), "control back (" .. where() .. ")")
    -- the trigger is off now: walk onto (7,4) from the left
    warp(C.MAP_WISE_TRIOS_ROOM, 6, 5); wait(30)
    step(KEY.UP); step(KEY.RIGHT)
    expect(map() ~= C.MAP_WISE_TRIOS_ROOM or hascontrol(), "no push-back after Koji (" .. where() .. ")")
end)
