-- The whole chain in play: GS BALL, KURT's day with it (saved and continued), AZALEA (a full bag
-- first), the restless forest and its turn-back, the shrine, the scene from the past, CELEBI
-- caught, KURT's words. KURT makes APRICORN BALLS at every stage. Each step is shut before its turn.
test(function()
    ja9bStart()
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)

    -- the shrine before its turn, and the gate open
    warp(C.MAP_ILEX_FOREST, 8, 23)
    face(KEY.UP); interact()
    local t = ja9bScene()
    expect(ja2Has(t, "protector") and not ja2Has(t, "hole"), "the shrine is only a shrine")
    warp(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 5)
    expect(go(4, 6), "down the gate, nobody stops the player")

    -- the ball
    warp(C.MAP_GOLDENROD_POKECENTER_1F, 3, 5)
    go(3, 6); step(KEY.DOWN); wait(200)
    ja9bScene(); wait(90)
    expect(ja9bChain() == 1, "got the GS BALL")

    -- KURT before the hand-over: with no BALL he only makes balls (checked in ja9b_1's chain 0 too);
    -- with it, he takes it
    warp(C.MAP_KURTS_HOUSE, 3, 5)
    expect(keObjectAt(14, 3) == nil, "nobody at the bench yet")
    expect(talkto(3, 2), "talk to KURT")
    wait(30); shot("ja9b_2_kurt_takes")
    t = ja9bScene("ja9b_2_takes")
    expect(ja2Has(t, "check it"), "he takes it to check (got '" .. t:gsub("\n", " / ") .. "')")
    expect(ja9bChain() == 2 and ja2Count(C.ITEM_GS_BALL) == 0 and flag(C.FLAG_DITTO_KURT_CHECKING_GS_BALL), "he has it")
    ja9bApricorn(3, 2, "right after taking it")

    -- next visit, same day: at the bench, and he still makes balls
    warp(C.MAP_AZALEA_TOWN, 9, 6)
    ja9bSaveContinue()
    expect(at(C.MAP_AZALEA_TOWN, 9, 6) and ja9bChain() == 2 and flag(C.FLAG_DITTO_KURT_CHECKING_GS_BALL), "saved and continued mid-check")
    kclkAdvance(5)
    warp(C.MAP_KURTS_HOUSE, 3, 6)
    wait(30); shot("ja9b_2_bench_room")
    expect(keObjectAt(3, 2) == nil and not flag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_2), "KURT has left his table for the bench")
    ja9bApricorn(14, 3, "while checking")
    shot("ja9b_2_bench")
    local g = ja2Talk(11, 4, "ja9b_2_girl")
    expect(ja2Has(g, "checking"), "the girl: he is checking (got '" .. g:gsub("\n", " / ") .. "')")
    warp(C.MAP_ILEX_FOREST, 8, 23)
    face(KEY.UP); interact()
    t = ja9bScene()
    expect(not ja2Has(t, "hole"), "the shrine stays shut while he checks")

    -- the next day: back at the table, the ball shakes and he runs out
    kclkAdvance(24)
    expect(not flag(C.FLAG_DITTO_KURT_CHECKING_GS_BALL), "midnight cleared the check")
    warp(C.MAP_KURTS_HOUSE, 3, 5)
    expect(keObjectAt(3, 2) ~= nil and keObjectAt(14, 3) == nil, "KURT is back at his table")
    expect(talkto(3, 2), "talk to KURT")
    wait(30); shot("ja9b_2_shook")
    t = ja9bScene()
    wait(120)
    expect(ja2Has(t, "shake"), "it started to shake (got '" .. t:gsub("\n", " / ") .. "')")
    expect(ja9bChain() == 3 and keObjectAt(3, 2) == nil, "he ran out")

    -- the gate already turns people back
    warp(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 5)
    ja9bSaveContinue()
    warp(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 5)
    go(4, 6); step(KEY.DOWN)
    wait(100); shot("ja9b_2_gate_turnback")
    t = ja9bScene()
    wait(60)
    expect(ja2Has(t, "wrong"), "the teacher turns the player back (got '" .. t:gsub("\n", " / ") .. "')")
    expect(map() == map() and at(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 5), "back up two (" .. where() .. ")")
    shot("ja9b_2_gate_after")

    -- out of KURT's door with a full bag: no BALL yet
    ja9bFillKeyPocket()
    warp(C.MAP_KURTS_HOUSE, 3, 6)
    step(KEY.DOWN); step(KEY.DOWN)
    wait(200); shot("ja9b_2_azalea_scene")
    t = ja9bScene()
    expect(ja2Has(t, "restless") and ja2Has(t, "room"), "KURT waits, but the bag is full (got '" .. t:gsub("\n", " / ") .. "')")
    expect(ja9bChain() == 3 and ja2Count(C.ITEM_GS_BALL) == 0, "not handed over")
    ja9bFreeKeySlot()
    ja9bSaveContinue()
    expect(ja9bChain() == 3 and keObjectAt(6, 5) ~= nil, "KURT still stands there after a continue")
    expect(talkto(6, 5), "talk to KURT")
    ja9bScene("ja9b_2_return")
    expect(ja9bChain() == 4 and ja2Count(C.ITEM_GS_BALL) == 1, "the GS BALL is back")
    ja9bApricorn(6, 5, "out in AZALEA")

    -- restless: the gate still turns back; a player out of the forest is left alone
    warp(C.MAP_KURTS_HOUSE, 3, 5)
    expect(keObjectAt(3, 2) == nil, "KURT is not at home")
    g = ja2Talk(5, 3)
    expect(ja2Has(g, "lonely"), "the girl is lonely (got '" .. g:gsub("\n", " / ") .. "')")
    warp(C.MAP_ILEX_FOREST, 4, 24)
    wait(30); shot("ja9b_2_forest_lass")
    expect(keObjectAt(3, 24) ~= nil, "the lass is in the restless forest")

    -- the shrine: NO leaves everything, then the BALL goes in
    warp(C.MAP_ILEX_FOREST, 8, 23)
    ja9bSaveContinue()
    face(KEY.UP); interact()
    for i = 1, 14 do
        wait(150)
        if hascontrol() then break end
        shot("ja9b_2_shrine_ask_" .. string.format("%02d", i))
        hold(KEY.B, 4) -- pages the text, and answers NO
    end
    wait(60)
    expect(hascontrol() and ja9bChain() == 4 and ja2Count(C.ITEM_GS_BALL) == 1, "NO keeps the BALL")
    giveitem(C.ITEM_MASTER_BALL, 1)
    face(KEY.UP); interact()
    local seen = {}
    local last = ""
    for i = 1, 60 do
        wait(70)
        if ktrInBattle() then break end
        local m = keMessage()
        if m ~= last then
            last = m; seen[#seen + 1] = m
            wait(150); shot("ja9b_2_shrine_" .. string.format("%02d", #seen))
        end
        if ja2Has(m, "GIOVANNI") then wait(60); shot("ja9b_2_past_" .. string.format("%02d", i)) end
        hold(KEY.A, 4)
    end
    t = table.concat(seen, " || ")
    expect(ja2Has(t, "GIOVANNI"), "the scene from the past (got '" .. t:gsub("\n", " / ") .. "')")
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_CELEBI and lvl == 70, "CELEBI Lv 70 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    shot("ja9b_2_celebi")
    ja9bCatch()
    wait(200); shot("ja9b_2_after_catch")
    local k = ja9bScene("ja9b_2_kurt_caught")
    wait(120)
    expect(ja9Outcome() == 7, "caught")
    expect(flag(C.FLAG_JOHTO_STORY_CAUGHT_CELEBI), "the caught flag")
    expect(ja9bChain() == 5 and ja2Count(C.ITEM_GS_BALL) == 0, "the shrine kept the BALL")
    expect(ja2Has(k, "SHRINE"), "KURT's words (got '" .. k:gsub("\n", " / ") .. "')")
    expect(hascontrol() and keObjectAt(8, 26) == nil and keObjectAt(8, 29) == nil, "he has gone")
    shot("ja9b_2_end")

    -- afterwards: shrine quiet, gate open, KURT home and making balls
    face(KEY.UP); interact()
    t = ja9bScene()
    expect(not ja2Has(t, "hole") and ja9bChain() == 5, "the shrine is quiet again")
    setflag(C.FLAG_SYS_GAME_CLEAR)
    face(KEY.UP); interact()
    t = ja9bScene()
    expect(not ja2Has(t, "stirring") and not ktrInBattle(), "caught: no second CELEBI after the league")
    clearflag(C.FLAG_SYS_GAME_CLEAR)
    ja9bSaveContinue()
    warp(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 5)
    go(4, 6); wait(60)
    expect(hascontrol() and at(C.MAP_ROUTE_34_ILEX_FOREST_GATE, 4, 6), "the gate is open again")
    warp(C.MAP_GOLDENROD_POKECENTER_1F, 3, 5)
    go(3, 6); step(KEY.DOWN); wait(90)
    expect(hascontrol() and ja2Count(C.ITEM_GS_BALL) == 0, "no second GS BALL")
    warp(C.MAP_AZALEA_TOWN, 9, 6)
    expect(keObjectAt(6, 5) == nil, "KURT has left the street")
    warp(C.MAP_KURTS_HOUSE, 3, 5)
    expect(keObjectAt(3, 2) ~= nil, "and is home")
    ja9bApricorn(3, 2, "afterwards")
end)
