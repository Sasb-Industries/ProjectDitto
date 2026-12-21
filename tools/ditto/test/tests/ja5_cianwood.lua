-- Area 5, Cianwood: Chuck's real battle (STORMBADGE, TM53), the Suicune and Eusine scene, Chuck's
-- wife's substitute gift, the Silver Wing from the Lugia house's lass, the gym guide.
test(function()
    ja5Ready()

    -- ---- the Suicune and Eusine scene: not before it is armed, once armed it plays once
    warp(C.MAP_CIANWOOD_CITY, 11, 18); wait(30)
    expect(var(C.VAR_JOHTO_CIANWOOD_SCENE) == 0, "the Cianwood scene starts idle")
    step(KEY.UP); step(KEY.UP)
    expect(hascontrol() and select(2, pos()) == 16, "walking over (11,16) before the scene is armed does nothing (" .. where() .. ")")
    expect(not ja5Here(10, 14), "Suicune is not standing at (10,14) before the scene is armed")
    -- arming by the beasts being released (the Burned Tower sets this flag)
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    warp(C.MAP_CIANWOOD_CITY, 11, 18); wait(30)
    expect(var(C.VAR_JOHTO_CIANWOOD_SCENE) == 1, "arriving after the beasts were released arms the scene")
    expect(ja5Here(10, 14), "Suicune stands at (10,14) now")
    shot("ja5_cianwood_armed")
    emu:setKeys(KEY.UP)
    for _ = 1, 60 do wait(1); if not hascontrol() then break end end
    emu:setKeys(0)
    wait(20); shot("ja5_cianwood_suicune_1")
    local battled = false
    for i = 1, 400 do
        if ktrInBattle() then battled = true; shot("ja5_cianwood_eusine_battle"); break end
        hold(KEY.A, 4); wait(16)
        if i == 10 then shot("ja5_cianwood_suicune_2") end
        if i == 25 then shot("ja5_cianwood_suicune_3") end
    end
    expect(battled, "Eusine's battle started")
    local sp, lv = ktrEnemy(1)
    expect(sp ~= nil, "Eusine has a team (first level " .. tostring(lv) .. ")")
    expect(ktrWinBattle(500), "won Eusine's battle")
    shot("ja5_cianwood_after_battle")
    advance(120)
    shot("ja5_cianwood_scene_over")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_EUSINE) and var(C.VAR_JOHTO_CIANWOOD_SCENE) == 2, "scene done: Eusine fought, scene var 2")
    expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 2, "the Suicune chase is at step 2")
    expect(not flag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_42), "Suicune is out on Route 42 now (its hide flag is clear)")
    expect(flag(C.FLAG_JOHTO_HIDE_CIANWOOD_CITY_EUSINE) and not ja5Here(11, 17) and not ja5Here(10, 14), "Eusine and Suicune are gone")
    expect(hascontrol(), "control is back (" .. where() .. ")")
    -- it cannot be repeated
    step(KEY.DOWN); step(KEY.UP)
    expect(hascontrol() and select(2, pos()) == 16, "stepping on (11,16) again plays nothing")

    -- ---- Chuck's wife: nothing before the badge, a substitute after, once
    local gid = keGfx("POKEFAN_F")
    warp(C.MAP_CIANWOOD_CITY, 12, 45); wait(30)
    expect(keTalkToGfx(gid), "talked to Chuck's wife")
    wait(30); shot("ja5_cianwood_wife_1")
    advance(40)
    expect(ja5Count(C.ITEM_SCOPE_LENS) == 0, "no gift before CHUCK is beaten")
    setflag(C.FLAG_BADGE_JOHTO_5_GET)
    expect(keTalkToGfx(gid), "talked to Chuck's wife again")
    advance(60)
    shot("ja5_cianwood_wife_2")
    expect(ja5Count(C.ITEM_SCOPE_LENS) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_FLY_SUBSTITUTE), "the SCOPE LENS (Fly substitute) was given")
    expect(keTalkToGfx(gid), "talked to Chuck's wife a third time")
    advance(60)
    expect(ja5Count(C.ITEM_SCOPE_LENS) == 1, "she gives only one")
    clearflag(C.FLAG_BADGE_JOHTO_5_GET)

    -- ---- the gym guide in the Pokemon Center
    warp(C.MAP_CIANWOOD_POKECENTER_1F, 5, 4); face(KEY.UP); interact(); wait(30)
    shot("ja5_cianwood_guide_before")
    expect(keMessage():find("macho bullies", 1, true) ~= nil, "gym guide advice before the badge (" .. ja5Msg() .. ")")
    advance(40)
    setflag(C.FLAG_BADGE_JOHTO_5_GET)
    face(KEY.UP); interact(); wait(30)
    expect(keMessage():find("You won", 1, true) ~= nil, "gym guide after the badge (" .. ja5Msg() .. ")")
    advance(20)
    clearflag(C.FLAG_BADGE_JOHTO_5_GET)

    -- ---- the Silver Wing: only with JASMINE's badge, once
    warp(C.MAP_CIANWOOD_LUGIA_SPEECH_HOUSE, 5, 4); wait(30)
    local lgid = keGfx("LASS")
    expect(keTalkToGfx(lgid), "talked to the lass in the Lugia house")
    wait(30); shot("ja5_cianwood_lass_before")
    expect(keMessage():find("SILVER", 1, true) ~= nil, "her old line is back (" .. ja5Msg() .. ")")
    advance(30)
    expect(ja5Count(C.ITEM_SILVER_WING) == 0, "no SILVER WING without the MINERALBADGE")
    setflag(C.FLAG_BADGE_JOHTO_6_GET)
    expect(keTalkToGfx(lgid), "talked to her again")
    advance(60)
    shot("ja5_cianwood_lass_after")
    expect(ja5Count(C.ITEM_SILVER_WING) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_SILVER_WING), "the SILVER WING was given")
    expect(keTalkToGfx(lgid), "talked to her a third time")
    advance(60)
    expect(ja5Count(C.ITEM_SILVER_WING) == 1, "only one SILVER WING")
    clearflag(C.FLAG_BADGE_JOHTO_6_GET)

    -- ---- Chuck
    warp(C.MAP_CIANWOOD_GYM, 4, 2); wait(30)
    expect(ja5Here(5, 1), "the boulder is at (5,1) before the scene")
    shot("ja5_cianwood_chuck_before")
    face(KEY.UP); interact(); wait(60)
    shot("ja5_cianwood_chuck_intro")
    local seenGone = false
    for i = 1, 60 do
        if ktrInBattle() then break end
        hold(KEY.A, 2); wait(20)
        if not ja5Here(5, 1) then seenGone = true end
        if i == 6 then shot("ja5_cianwood_chuck_boulder") end
    end
    expect(seenGone, "the boulder at (5,1) was smashed during the scene")
    expect(ktrInBattle(), "CHUCK's battle started")
    shot("ja5_cianwood_chuck_battle")
    expect(ktrWinBattle(500), "won CHUCK's battle")
    advance(100)
    shot("ja5_cianwood_chuck_after")
    expect(flag(C.FLAG_BADGE_JOHTO_5_GET), "the STORMBADGE is in")
    expect(hmcount(C.ITEM_TM53) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_TM53_DYNAMICPUNCH), "TM53 given once")
    for _, n in ipairs({"YOSHI", "LAO", "NOB", "LUNG"}) do
        expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_BLACKBELT_T_" .. n))), "black belt " .. n .. " is marked beaten")
    end
    face(KEY.UP); interact(); advance(40)
    expect(hmcount(C.ITEM_TM53) == 1, "talking again gives no second TM53")
    warp(C.MAP_CIANWOOD_GYM, 4, 15); face(KEY.UP)
    keCheckFrom(3, 16, KEY.UP)
end)
