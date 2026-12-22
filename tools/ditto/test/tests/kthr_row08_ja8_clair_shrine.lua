-- Story thread: row08den, played as tests/ja8_clair_shrine.lua plays it, with the new pages watched.
-- Blackthorn end to end: Clair's real battle (no badge, no TM yet), the grandfather steps aside, the
-- shrine quiz (one wrong answer first), the RISINGBADGE, Clair's TM outside the door, HM10 and the
-- Dratini from the elder, and the Dratini's quiz moveset.
test(function()
    kthrWatch({row08den = "all eight of KANTO"})
    ja8Ready()
    local CITY, GYM, DEN, SHRINE = C.MAP_BLACKTHORN_CITY, C.MAP_BLACKTHORN_GYM_1F, C.MAP_DRAGONS_DEN_B1F, C.MAP_DRAGON_SHRINE
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)

    warp(CITY, 20, 3); wait(30)
    expect(keObjectAt(20, 2) ~= nil, "the grandfather blocks the Den before Clair")

    ja3Unbeat("TRAINER_JOHTO_COOLTRAINERM_PAUL", "TRAINER_JOHTO_COOLTRAINERF_LOLA")
    warp(GYM, 5, 4); face(KEY.UP); shot("ja8_clair_before"); interact()
    expect(ka2ToBattle(200), "Clair's battle starts")
    shot("ja8_clair_battle")
    expect(ktrEnemy(1) ~= nil, "she has a party")
    ka2Fight(10)
    shot("ja8_clair_after_fight")
    ktrWinBattle(1500)
    ja8Mash(300)
    expect(flag(C.FLAG_JOHTO_A8_BEAT_CLAIR), "Clair beaten")
    expect(flag(ktrFlag(kjtId("TRAINER_JOHTO_CLAIR1"))), "trainer flag set")
    expect(not flag(C.FLAG_BADGE_JOHTO_8_GET) and hmcount(C.ITEM_TM55) == 0, "no badge and no TM yet")
    expect(ja3Beaten("TRAINER_JOHTO_COOLTRAINERM_PAUL") and ja3Beaten("TRAINER_JOHTO_COOLTRAINERF_LOLA"), "the gym's trainers are done")
    -- talking again does not refight
    warp(GYM, 5, 4); face(KEY.UP); interact(); wait(60); shot("ja8_clair_again"); advance(20)
    expect(not ktrInBattle() and not flag(C.FLAG_BADGE_JOHTO_8_GET), "no second battle, still no badge")

    warp(CITY, 20, 3); wait(30)
    expect(keObjectAt(20, 2) == nil and keObjectAt(21, 2) ~= nil, "the grandfather stands aside")
    shot("ja8_den_open")

    -- the real door from the Den into the shrine starts the test
    warp(DEN, 19, 31); walk(KEY.UP, 2); wait(200)
    expect(at(SHRINE), "walked into the shrine (" .. where() .. ")")
    wait(300)
    shot("ja8_shrine_entry")
    -- one A press at a time; at each question pick from its menu. UNDERLING first (wrong), then every
    -- question's first right entry: PAL, STRATEGY, TOUGH PERSON, LOVE, BOTH
    local picks = {{"to you?", 1}, {"to you?", 0}, {"win battles", 0}, {"wish to", 1}, {"raising", 0}, {"important?", 1}}
    local q, corrected, n = 1, false, 0
    while n < 400 and not (q == 7 and hascontrol()) do
        n = n + 1
        local t = ja3Text():gsub("\n", " ")
        if t:find("didn't quite catch", 1, true) or t:find("What was it", 1, true) then corrected = true end
        if ja8MenuOpen() then
            local p = picks[q]
            if not p or not t:find(p[1], 1, true) then
                log("unexpected menu at question " .. q .. ": " .. t)
                break
            end
            wait(30); shot("ja8_quiz_" .. q)
            for _ = 1, p[2] do hold(KEY.DOWN, 4); wait(20) end
            hold(KEY.A, 4); wait(60)
            q = q + 1
        else
            hold(KEY.A, 4); wait(50)
        end
    end
    expect(corrected, "a wrong answer gets the elder's correction")
    expect(q == 7, "all five questions were asked (" .. q .. ")")
    n = 0
    while not hascontrol() and n < 200 do hold(KEY.A, 4); wait(30); n = n + 1; if n % 8 == 0 then shot("ja8_shrine_b" .. n) end end
    expect(hascontrol() and flag(C.FLAG_BADGE_JOHTO_8_GET), "RISINGBADGE (" .. where() .. ")")
    expect(flag(C.FLAG_JOHTO_A8_QUIZ_WRONG), "the wrong answer is remembered")
    expect(var(C.VAR_JOHTO_A8_DEN_SCENE) == 1, "the scene ended and Clair waits outside")
    shot("ja8_shrine_done")
    -- the elder now gives HM10, but not the Dratini until the next visit
    warp(SHRINE, 5, 3); face(KEY.UP); wait(30)
    expect(var(C.VAR_JOHTO_A8_DEN_SCENE) == 1, "warping inside does not start Clair's scene")

    -- out of the shrine door: Clair gives the TM
    warp(SHRINE, 4, 8); walk(KEY.DOWN, 2); wait(300)
    expect(at(DEN), "left the shrine (" .. where() .. ")")
    n = 0
    while not hascontrol() and n < 90 do hold(KEY.A, 4); wait(30); n = n + 1; if n % 6 == 0 then shot("ja8_den_tm_" .. n) end end
    expect(flag(C.FLAG_JOHTO_A8_GOT_TM55) and hmcount(C.ITEM_TM55) == 1, "TM55 DragonBreath")
    wait(40); shot("ja8_den_after")
    expect(hascontrol() and var(C.VAR_JOHTO_A8_DEN_SCENE) == 2, "Clair left; scene done")

    warp(SHRINE, 5, 2); face(KEY.UP); interact()
    n = 0
    while not hascontrol() and n < 60 do hold(KEY.A, 4); wait(30); n = n + 1; if n == 3 or n == 8 then shot("ja8_elder_" .. n) end end
    expect(hmcount(C.ITEM_HM10) == 1 and flag(C.FLAG_DITTO_RECEIVED_HM10), "HM10 Rock Climb")
    expect(flag(C.FLAG_JOHTO_A8_GOT_DRATINI) and ka2PartyCount() == 3, "and the Dratini (a fresh visit)")
    local sp, lv = ja1Mon(3)
    expect(sp == C.SPECIES_DRATINI and lv == 65, "level 65 Dratini (" .. tostring(sp) .. " " .. tostring(lv) .. ")")
    cmd(17, 2)
    local m = {}
    for i = 0, 3 do m[#m + 1] = emu:read16(MB + 10 + i * 2) end
    log("dratini moves " .. table.concat(m, " "))
    expect(m[1] == C.MOVE_WRAP and m[2] == C.MOVE_LEER and m[3] == C.MOVE_THUNDER_WAVE and m[4] == C.MOVE_TWISTER,
           "a wrong answer means no ExtremeSpeed")
    -- nothing twice
    interact(); advance(40)
    expect(ka2PartyCount() == 3 and hmcount(C.ITEM_HM10) == 1, "no second gift")
    expect(kthrSaw("row08den") > 0, "row08den: the line was shown (" .. kthrSaw("row08den") .. " pages)")
end)
