-- Area 4: Ecruteak Gym. The gym throws the player out until the beasts are released; MORTY's real battle
-- gives the FOGBADGE and TM30 once and marks the gym's four trainers beaten; guide and statue.
test(function()
    ja4Ready()
    -- before the Burned Tower scene: the old man sends the player out
    warp(C.MAP_ECRUTEAK_GYM, 4, 17); wait(20)  -- where the city door arrives
    shot("ja4_gym_closed_1")
    for i = 1, 40 do
        if map() == C.MAP_ECRUTEAK_CITY then break end
        hold(KEY.A, 4); wait(30)
        if i == 2 then shot("ja4_gym_closed_2") end
    end
    wait(40)
    shot("ja4_gym_closed_out")
    expect(map() == C.MAP_ECRUTEAK_CITY, "the closed gym sent the player out to the city (" .. where() .. ")")
    local x, y = pos()
    expect(x == 6 and y == 28, "outside the gym door (the door step walks the player south of (6,27)) (" .. where() .. ")")
    expect(hascontrol(), "control is back outside")

    -- after the release the gym is open and the old man is gone
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    warp(C.MAP_ECRUTEAK_GYM, 4, 16); wait(60)
    expect(map() == C.MAP_ECRUTEAK_GYM and hascontrol(), "the gym is open after the release (" .. where() .. ")")
    expect(not ja4Here(4, 14), "the old man is not blocking")
    shot("ja4_gym_open")

    -- the gym guide and the statue
    for _, id in ipairs({"TRAINER_JOHTO_SAGE_JEFFREY", "TRAINER_JOHTO_SAGE_PING", "TRAINER_JOHTO_MEDIUM_MARTHA", "TRAINER_JOHTO_MEDIUM_GRACE"}) do
        clearflag(ktrFlag(kjtId(id)))
    end
    warp(C.MAP_ECRUTEAK_GYM, 7, 14); face(KEY.DOWN)
    face(KEY.DOWN); interact(); wait(20); shot("ja4_gym_guide_before")
    expect(keMessage():find("secret motives", 1, true) ~= nil, "gym guide before the badge (" .. ja4Msg() .. ")")
    advance(20)
    warp(C.MAP_ECRUTEAK_GYM, 3, 14); face(KEY.DOWN); interact(); wait(20)
    expect(keMessage():find("ECRUTEAK CITY", 1, true) ~= nil, "statue before the badge (" .. ja4Msg() .. ")")
    advance(20)

    -- MORTY
    warp(C.MAP_ECRUTEAK_GYM, 5, 2); wait(30)
    face(KEY.UP); interact(); wait(30); shot("ja4_gym_morty_intro")
    expect(keMessage():find("Good of you", 1, true) ~= nil, "MORTY speaks first (" .. ja4Msg() .. ")")
    expect(ka2ToBattle(300), "MORTY's battle started")
    shot("ja4_gym_morty_battle")
    local sp, lv = ktrEnemy(1)
    expect(sp ~= nil and lv >= 55, "MORTY's lead is level " .. tostring(lv))
    local won, n = false, 0
    for i = 1, 900 do
        if not ktrInBattle() then n = n + 1 end
        if not ktrInBattle() and hascontrol() then won = true; break end
        hold(KEY.A, 4); wait(16)
        if n == 10 then shot("ja4_gym_morty_won") end
        if n == 40 then shot("ja4_gym_morty_badge") end
    end
    expect(won and flag(C.FLAG_BADGE_JOHTO_4_GET) and hmcount(C.ITEM_TM30) == 1, "won MORTY's battle (badge and TM30 given)")
    shot("ja4_gym_morty_after")
    expect(hmcount(C.ITEM_TM30) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_TM30_SHADOW_BALL), "TM30 given once")
    for _, id in ipairs({"TRAINER_JOHTO_SAGE_JEFFREY", "TRAINER_JOHTO_SAGE_PING", "TRAINER_JOHTO_MEDIUM_MARTHA", "TRAINER_JOHTO_MEDIUM_GRACE"}) do
        expect(flag(ktrFlag(kjtId(id))), id .. " is marked defeated")
    end
    expect(var(C.VAR_JOHTO_TIN_TOWER_SAGE_SCENE) == 1, "the Tin Tower sage scene is open")
    face(KEY.UP); interact(); advance(30)
    expect(hmcount(C.ITEM_TM30) == 1, "talking again gives no second TM30")
    -- guide and statue after
    warp(C.MAP_ECRUTEAK_GYM, 7, 14); face(KEY.DOWN); interact(); wait(20)
    expect(keMessage():find("You did great", 1, true) ~= nil, "gym guide after the badge (" .. ja4Msg() .. ")")
    advance(20)
    warp(C.MAP_ECRUTEAK_GYM, 3, 14); face(KEY.DOWN); interact(); wait(20); shot("ja4_gym_statue_after")
    expect(keMessage():find("MORTY", 1, true) ~= nil, "statue names MORTY after the badge (" .. ja4Msg() .. ")")
    advance(20)
end)
