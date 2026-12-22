-- Story thread: row02, played as tests/ka1_oaks_lab.lua plays it, with the new pages watched.
-- Area 1: Oak's lab. Walking in plays the arrival scene (Oak greets NORMAN's child, his
-- grandson bursts in and is named); a starter ball gives its middle form at level 30, the
-- rival takes the one strong against it, the third stays; leaving the room starts the rival
-- battle; the party is healed after. Then the VIRIDIAN MART parcel, the old man getting up,
-- and the POKéDEX scene: National Dex, five POKé BALLS.
-- Lab local ids (FireRed's order): 4 Oak, 5-7 the Bulbasaur, Squirtle, Charmander balls, 8 rival.
local OAK, BULBA_BALL, SQUIRTLE_BALL, CHARM_BALL, RIVAL = 4, 5, 6, 7, 8

test(function()
    kthrWatch({row02 = "buyer of stolen research"})
    ka1Start()
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 0, "lab scene starts at 0")

    -- talking to the balls is not possible before the scene: walk in
    warp(C.MAP_PALLET_TOWN, 16, 14)
    expect(pushwarp(KEY.UP), "entered the lab (" .. where() .. ")")
    expect(at(C.MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB), "in Oak's lab")
    wait(40); shot("ka1_oaks_lab_1_arrive")
    expect(not hascontrol(), "the arrival scene took control")
    -- through Oak's welcome to the rival's arrival
    local sawRivalIn = false
    for i = 1, 200 do
        if ka1InNaming() then break end
        if i % 10 == 0 then shot("ka1_oaks_lab_2_scene_" .. i) end
        if ka1Object(RIVAL) then sawRivalIn = true end
        hold(KEY.A, 4); wait(16)
    end
    expect(sawRivalIn, "the rival walked in before the naming screen")
    -- name him AAB
    local named = false
    ka1OnNamed = function() named = true; shot("ka1_oaks_lab_3_naming") end
    ka1Advance(200, {{KEY.A, 2}, {KEY.RIGHT, 1}, {KEY.A, 1}})
    ka1OnNamed = nil
    expect(named, "the rival naming screen opened")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 2, "scene 2: choose a starter")
    local rx, ry = ka1Object(RIVAL)
    expect(rx == 5 and ry == 4, "rival stands at (5,4) (" .. tostring(rx) .. "," .. tostring(ry) .. ")")
    local px, py = pos()
    expect(px == 6 and py == 4, "player at (6,4) facing Oak (" .. where() .. ")")
    shot("ka1_oaks_lab_4_choose")

    -- leaving now is stopped
    go(6, 7)
    expect(ka1StepIntoScene(KEY.DOWN), "Oak stops the player leaving without a POKéMON")
    ka1Advance()
    local _, y = pos()
    expect(y == 7, "walked back up (" .. where() .. ")")

    -- choose the Squirtle ball (from below it, at (9,5)? the table is in the way: talk from the left side
    go(9, 6); go(9, 5)
    face(KEY.UP)
    interact()
    -- Oak's question: say NO first
    expect(untilmenu(40), "Oak asks to confirm the choice")
    shot("ka1_oaks_lab_5_confirm")
    hold(KEY.B, 4); wait(30)
    ka1Advance()
    expect(ka1Object(SQUIRTLE_BALL), "saying NO leaves the ball")
    expect(ka1PartyCount() == 1, "no POKéMON given on NO")
    -- now YES, keep the default nickname
    interact()
    ka1Advance(200, {})
    expect(ka1PartyCount() == 2, "the party has 2 POKéMON")
    local sp, lv = ka1PartySpecies(2)
    expect(sp == C.SPECIES_WARTORTLE and lv == 30, "got WARTORTLE at level 30 (" .. tostring(sp) .. " L" .. tostring(lv) .. ")")
    expect(var(C.VAR_KANTO_STARTER) == C.KANTO_STARTER_SQUIRTLE, "VAR_KANTO_STARTER is SQUIRTLE (" .. var(C.VAR_KANTO_STARTER) .. ")")
    expect(flag(C.FLAG_KANTO_STORY_GOT_STARTER), "FLAG_KANTO_STORY_GOT_STARTER set")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 3, "scene 3")
    expect(not ka1Object(SQUIRTLE_BALL), "the Squirtle ball is gone")
    expect(not ka1Object(BULBA_BALL), "the rival took the Bulbasaur ball")
    expect(ka1Object(CHARM_BALL), "the Charmander ball stays on the table")
    shot("ka1_oaks_lab_6_chosen")

    -- the third ball cannot be taken
    go(10, 6); go(10, 5); face(KEY.UP)
    interact(); shot("ka1_oaks_lab_7_last_ball"); ka1Advance()
    expect(ka1PartyCount() == 2 and ka1Object(CHARM_BALL), "the last ball cannot be taken")

    -- damage the lead, then the battle on the way out; healed after
    keSetHp(1, 10)
    go(6, 7)
    expect(ka1StepIntoScene(KEY.DOWN), "the rival battle trigger fired")
    local fought = false
    for _ = 1, 300 do
        if ktrInBattle() then fought = true; shot("ka1_oaks_lab_8_battle"); break end
        hold(KEY.A, 4); wait(16)
    end
    expect(fought, "the rival battle started")
    ka1Advance()
    local trainer = ktrId("TRAINER_KANTO_RIVAL_OAKS_LAB_BULBASAUR")
    expect(flag(ktrFlag(trainer)), "beat TRAINER_KANTO_RIVAL_OAKS_LAB_BULBASAUR (rival holds Bulbasaur's line)")
    expect(flag(C.FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB), "FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB set")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 4, "scene 4")
    expect(not ka1Object(RIVAL), "the rival left")
    expect(keHp(1) > 10, "the party was healed after the battle (hp " .. keHp(1) .. ")")
    shot("ka1_oaks_lab_9_after_battle")

    -- the trigger does not fire again
    walk(KEY.DOWN, 2)
    expect(hascontrol(), "no second battle")

    -- the old man blocks Viridian's north road; the Mart gives the parcel
    warp(C.MAP_VIRIDIAN_CITY, 21, 13)
    shot("ka1_oaks_lab_10_old_man_lying")
    expect(objat(21, 11) == keGfx("KANTO_OLD_MAN_LYING_DOWN"), "the old man lies across the road at (21,11)")
    go(22, 12)
    expect(ka1StepIntoScene(KEY.UP), "the private-property trigger fires at (22,11)")
    ka1Advance()
    local _, oy = pos()
    expect(oy == 12, "pushed back down (" .. where() .. ")")

    warp(C.MAP_VIRIDIAN_CITY_MART, 3, 7)
    wait(30)
    expect(not hascontrol(), "the parcel scene starts in the Mart")
    ka1Advance()
    expect(ka1BagCount(C.ITEM_OAKS_PARCEL) == 1, "got OAK'S PARCEL")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 5, "scene 5")
    shot("ka1_oaks_lab_11_parcel")

    -- deliver it
    warp(C.MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 6, 4)
    face(KEY.UP)
    interact()
    local sawRival = false
    for _ = 1, 400 do
        if hascontrol() then break end
        if ka1Object(RIVAL) and not sawRival then sawRival = true; wait(60); shot("ka1_oaks_lab_12_dex_scene") end
        hold(KEY.A, 4); wait(16)
    end
    expect(sawRival, "the rival came back for the POKéDEX scene")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 6, "scene 6")
    expect(ka1BagCount(C.ITEM_OAKS_PARCEL) == 0, "the parcel was handed over")
    expect(ka1BagCount(C.ITEM_POKE_BALL) == 5, "got five POKé BALLS (" .. ka1BagCount(C.ITEM_POKE_BALL) .. ")")
    expect(flag(C.FLAG_SYS_NATIONAL_DEX), "the National POKéDEX is on")
    expect(not ka1Object(RIVAL), "the rival left again")
    shot("ka1_oaks_lab_13_done")
    interact(); ka1Advance()
    expect(ka1BagCount(C.ITEM_POKE_BALL) == 5, "talking again gives nothing more")

    -- the old man is up and out of the way
    warp(C.MAP_VIRIDIAN_CITY, 21, 13)
    shot("ka1_oaks_lab_14_old_man_up")
    expect(objat(21, 11) == nil, "nobody lies on (21,11) any more")
    expect(go(22, 8), "the north road is open (" .. where() .. ")")
    expect(kthrSaw("row02") > 0, "row02: the line was shown (" .. kthrSaw("row02") .. " pages)")
end)
