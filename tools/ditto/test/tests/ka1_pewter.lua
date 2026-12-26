-- Area 1, Pewter City: the gym guide walks a player without the BOULDERBADGE to the gym; the
-- museum's ¥50 fee and Old Amber; Brock as a real battle (BOULDERBADGE, TM39); the gym guide
-- inside; Oak's aide by the east exit with the substitute gift (two Rare Candies).
test(function()
    ka1Start()
    setvar(C.VAR_KANTO_STARTER, C.KANTO_STARTER_SQUIRTLE)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 7)

    -- leaving east without the badge: the guide takes the player to the gym
    warp(C.MAP_PEWTER_CITY, 41, 22)
    expect(ka1StepIntoScene(KEY.RIGHT), "the gym guide stops the player")
    shot("ka1_pewter_1_guide")
    ka1Advance(300)
    shot("ka1_pewter_2_at_gym")
    local x, y = pos()
    expect(map() == C.MAP_PEWTER_CITY and x < 40, "led back west to the gym " .. where())
    expect(var(C.VAR_KANTO_PEWTER_SCENE) == 0, "scene still 0")

    -- museum fee: NO turns the player back, YES takes ¥50 once
    warp(C.MAP_PEWTER_CITY_MUSEUM_1F, 14, 7)
    go(14, 6)
    local money = ktrMoney()
    expect(ka1StepIntoScene(KEY.UP), "the museum desk asks for the fee")
    expect(untilmenu(20), "fee yes/no")
    shot("ka1_pewter_3_fee")
    hold(KEY.B, 4); wait(30)
    ka1Advance()
    expect(at(C.MAP_PEWTER_CITY_MUSEUM_1F, 14, 6), "NO walks the player back " .. where())
    expect(ka1StepIntoScene(KEY.UP), "asked again")
    expect(untilmenu(20), "fee yes/no again")
    hold(KEY.A, 4); wait(30)
    ka1Advance()
    expect(ktrMoney() == money - 50, "paid ¥50 (" .. money .. " -> " .. ktrMoney() .. ")")
    expect(var(C.VAR_KANTO_PEWTER_MUSEUM_SCENE) == 1, "museum fee paid")
    go(14, 3)
    expect(at(C.MAP_PEWTER_CITY_MUSEUM_1F, 14, 3), "walked into the museum " .. where())

    -- Old Amber from the scientist by the side door
    warp(C.MAP_PEWTER_CITY_MUSEUM_1F, 21, 8)
    go(21, 4); face(KEY.UP)
    interact(); ka1Advance()
    expect(ka1BagCount(C.ITEM_OLD_AMBER) == 1, "got the OLD AMBER")
    expect(flag(C.FLAG_KANTO_GOT_OLD_AMBER), "FLAG_KANTO_GOT_OLD_AMBER set")
    expect(objat(22, 3) == nil, "the amber left its case")
    shot("ka1_pewter_4_amber")

    -- Brock
    -- Brock: in through the gym door, past Camper Liam's gaze, to the leader
    expect(enterdoor(C.MAP_PEWTER_CITY, 15, 16, C.MAP_PEWTER_CITY_GYM), "walked in the gym door " .. where())
    local liam = ktrFlag(ktrId("TRAINER_KANTO_CAMPER_LIAM"))
    for _ = 1, 3 do
        go(6, 6)
        if ktrInBattle() or not hascontrol() then expect(ktrWinBattle(400), "won a battle on the way") end
    end
    expect(flag(liam) and flag(ktrFlag(1761 + 16)) and flag(ktrFlag(1761 + 17)), "Liam, Tess and Grant beaten")
    expect(go(6, 6), "walked up to Brock " .. where())
    face(KEY.UP)
    clearflag(liam) -- so the next check sees Brock's win mark the gym trainer beaten
    interact()
    local fought = false
    for _ = 1, 200 do
        if ktrInBattle() then fought = true; break end
        hold(KEY.A, 4); wait(16)
    end
    expect(fought, "Brock's battle started")
    wait(200); shot("ka1_pewter_5_brock_battle")
    ka1Advance(500)
    shot("ka1_pewter_6_after_brock")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_BROCK"))), "beat Brock")
    expect(flag(C.FLAG_BADGE_KANTO_1_GET), "BOULDERBADGE")
    expect(ka1BagCount(C.ITEM_TM39) == 1, "got TM39")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_CAMPER_LIAM"))), "the gym trainer counts as beaten")
    expect(var(C.VAR_KANTO_PEWTER_SCENE) == 1, "scene 1: the aide waits")
    expect(flag(C.FLAG_KANTO_HIDE_PEWTER_CITY_GYM_GUIDE), "gym guide outside goes home")
    expect(not flag(C.FLAG_KANTO_HIDE_PEWTER_CITY_RUNNING_SHOES_GUY), "the aide is out")
    interact(); ka1Advance()
    expect(ka1BagCount(C.ITEM_TM39) == 1 and not ktrInBattle(), "talking again: no second TM or battle")

    -- the gym guide inside
    go(7, 13); face(KEY.UP)
    interact(); ka1Advance()
    expect(hascontrol(), "gym guide talks")

    -- Oak's aide by the east exit
    warp(C.MAP_PEWTER_CITY, 45, 22)
    expect(ka1StepIntoScene(KEY.RIGHT), "the aide notices the player")
    shot("ka1_pewter_7_aide")
    ka1Advance(300)
    expect(ka1BagCount(C.ITEM_RARE_CANDY) == 2, "got two RARE CANDIES (" .. ka1BagCount(C.ITEM_RARE_CANDY) .. ")")
    expect(var(C.VAR_KANTO_PEWTER_SCENE) == 2, "scene 2")
    expect(objat(46, 20) == nil, "the aide left")
    walk(KEY.RIGHT, 6)
    expect(map() == C.MAP_ROUTE3, "the east exit is open: on to Route 3 " .. where())
end)
