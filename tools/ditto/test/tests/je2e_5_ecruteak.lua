-- END TO END, part 5 (Johto): Ecruteak City: the shut gym, the Burned Tower (EUSINE, SILVER, the
-- fall, the three beasts), then MORTY and the FOGBADGE. No flag is set by hand. Ends in Ecruteak.
test(function()
    je2eLoad(4)
    expect(ke2eHere() == "EcruteakCity" and flag(C.FLAG_BADGE_JOHTO_3_GET), "part 4's end state")

    -- ---- the gym is shut before the beasts are released ----
    je2eTo("EcruteakCity", 6, 29, "to the gym door")
    expect(pushwarp(KEY.UP) or ke2eUseWarp(6, 27), "stepped into the gym")
    for _ = 1, 60 do
        if ke2eHere() == "EcruteakCity" and ke2eControl() then break end
        hold(KEY.A, 4); wait(30)
    end
    expect(ke2eHere() == "EcruteakCity" and ke2eControl(), "thrown out again (" .. where() .. ")")
    je2eShot("60_thrown_out")
    expect(not flag(C.FLAG_BADGE_JOHTO_4_GET), "no FOGBADGE")

    -- ---- the Burned Tower ----
    je2eTo("BurnedTower1F", nil, nil, "into the Burned Tower")
    ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_STORY_MET_EUSINE), "met EUSINE (" .. where() .. ")")
    je2eShot("61_eusine")
    local before = ke2eBattles or 0
    ke2eGo(11, 9)
    ke2eAdvance()
    expect((ke2eBattles or 0) > before, "SILVER's battle played")
    for _ = 1, 20 do
        if ke2eHere() == "BurnedTowerB1F" then break end
        wait(30); ke2eAdvance()
    end
    expect(ke2eHere() == "BurnedTowerB1F" and flag(C.FLAG_JOHTO_STORY_BURNED_TOWER_HOLE), "fell to B1F (" .. where() .. ")")
    je2eShot("62_b1f")
    -- (10,8) and (10,9) carry warp events that only the hole above uses, so walk up by hand
    step(KEY.UP); step(KEY.UP); step(KEY.UP)
    log("after walking up: " .. where())
    ke2eAdvance()
    wait(120); ke2eAdvance()
    expect(flag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED) and var(C.VAR_JOHTO_SUICUNE_CHASE) == 1, "the beasts are released")
    je2eShot("63_released")
    expect(keObjectAt(10, 12) ~= nil, "EUSINE is waiting")
    walk(KEY.DOWN, 5)
    face(KEY.DOWN); interact()
    expect(not ke2eControl(), "talked to EUSINE (" .. where() .. ")")
    ke2eRead()
    expect(keObjectAt(10, 12) == nil, "EUSINE left")
    je2eTo("BurnedTower1F", nil, nil, "up the ladder")
    je2eTo("EcruteakCity", 6, 29, "out to the city")

    -- ---- MORTY ----
    je2eTo("EcruteakGym", nil, nil, "into the open gym")
    wait(60)
    expect(ke2eHere() == "EcruteakGym" and ke2eControl(), "the gym is open (" .. where() .. ")")
    je2eShot("64_gym")
    -- the invisible floor, one step at a time (a wrong step drops the player back to the start)
    local path = {{4,16},{4,15},{4,14},{4,13},{5,13},{6,13},{6,12},{6,11},{6,10},{6,9},{5,9},{4,9},{3,9},{3,8},{3,7},
                  {4,7},{5,7},{6,7},{6,6},{6,5},{6,4},{6,3},{6,2},{5,2}}
    local function walkPath(from, to, dir)
        for i = from, to, dir do
            local t = path[i]
            local px, py = pos()
            if not (px == t[1] and py == t[2]) then
                step((t[1] > px and KEY.RIGHT) or (t[1] < px and KEY.LEFT) or (t[2] > py and KEY.DOWN) or KEY.UP)
                wait(4)
                if not ke2eControl() then ke2eAdvance() end
            end
        end
    end
    walkPath(1, #path, 1)
    je2eShot("64b_at_morty")
    expect(at(C.MAP_ECRUTEAK_GYM, 5, 2), "across the gym to MORTY (" .. where() .. ")")
    face(KEY.UP); interact()
    je2eBattle("65_morty_battle", "MORTY")
    expect(flag(C.FLAG_BADGE_JOHTO_4_GET), "FOGBADGE")
    expect(ja1Count(C.ITEM_TM30) == 1, "TM30")
    je2eShot("66_badge")

    -- ---- back over the floor; the Tin Tower stays shut ----
    walkPath(#path, 1, -1)
    je2eTo("EcruteakCity", nil, nil, "back out")
    je2eTo("EcruteakTinTowerEntrance", nil, nil, "into the Tin Tower's entrance hall")
    je2eShot("67_tin_entrance")
    je2eTo("WiseTriosRoom", nil, nil, "up to the Wise Trio's room")
    ke2eGo(7, 4); ke2eAdvance()
    expect(ke2eHere() == "WiseTriosRoom", "the sage turns the player back without the CLEAR BELL (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_STORY_GOT_CLEAR_BELL), "no bell")
    je2eShot("68_tin_blocked")
    je2eTo("EcruteakCity", 23, 28, "back to town")
    expect(flag(C.FLAG_BADGE_JOHTO_4_GET) and not flag(C.FLAG_BADGE_JOHTO_5_GET), "four badges")
    je2eSave(5)
end)
