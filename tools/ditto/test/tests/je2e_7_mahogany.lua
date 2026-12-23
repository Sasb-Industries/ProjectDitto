-- END TO END, part 7 (Johto): Route 42 to Mahogany, the gym and the east road shut, the Lake of
-- Rage (the red GYARADOS, LANCE), the Mart's hidden stairs, the Rocket base (cameras, traps,
-- passwords, both executives, the three ELECTRODE, HM09 Whirlpool), then PRYCE. No flag is set
-- by hand. Ends in Mahogany with seven badges.
test(function()
    je2eLoad(6)
    expect(ke2eHere() == "OlivineCity" and flag(C.FLAG_BADGE_JOHTO_6_GET), "part 6's end state")
    -- keep the walker on the roads: left to itself it detours through the caves
    ke2eAvoid = {DarkCaveVioletEntrance = true, DarkCaveBlackthornEntrance = true, MountMortar1FOutside = true}
    je2eTo("EcruteakCity", nil, nil, "back to Ecruteak")
    je2eTo("Route42", 59, 7, "along Route 42")
    -- over the edge and clear of it (the walker would otherwise path back out over it)
    for _ = 1, 8 do
        local x = pos()
        if ke2eHere() == "MahoganyTown" and x >= 4 then break end
        step(KEY.RIGHT); wait(10)
        if not ke2eControl() then ke2eAdvance() end
    end
    ke2eAvoid = nil
    expect(ke2eHere() == "MahoganyTown" and ke2eGo(6, 15), "to the gym door (" .. where() .. ")")
    je2eShot("80_mahogany")

    -- ---- what is shut ----
    expect(keObjectAt(6, 14) ~= nil, "a fisherman stands before the gym")
    expect(not ke2eGo(6, 14, {tries = 2, noclear = true}), "the gym is shut (" .. where() .. ")")
    je2eShot("81_gym_blocked")
    ke2eGo(19, 9); ke2eAdvance()
    ke2eAvoid = nil
    expect(ke2eHere() == "MahoganyTown" and select(1, pos()) <= 19, "the RAGE CANDY BAR man stops the way east (" .. where() .. ")")
    je2eShot("82_candy")

    -- ---- the Lake of Rage ----
    je2eTo("LakeOfRage", 19, 28, "north to the Lake of Rage's shore")
    face(KEY.UP); interact(); ke2eAdvance()
    expect(surfing(), "surfing (" .. where() .. ")")
    expect(ke2eGo(18, 23), "out to the red GYARADOS (" .. where() .. ")")
    face(KEY.UP); interact()
    je2eBattle("83_gyarados", "the red Gyarados")
    expect(ja1Count(C.ITEM_RED_SCALE) == 1, "RED SCALE")
    expect(keObjectAt(21, 28) ~= nil, "LANCE has appeared")
    expect(ke2eTalk(21, 28), "talked to LANCE (" .. where() .. ")")
    je2eShot("84_lance")
    ke2eRead()
    expect(flag(C.FLAG_JOHTO_A6_LANCE_AGREED), "agreed to help LANCE")

    -- ---- the Mart and the base ----
    je2eTo("MahoganyMart1F", 3, 6, "into the Mart")
    ke2eAdvance()
    je2eShot("85_mart")
    expect(var(C.VAR_JOHTO_A6_MART_SCENE) == 0, "LANCE opened the stairs")
    je2eTo("TeamRocketBaseB1F", nil, nil, "down into the base")
    je2eShot("86_b1f")
    je2eTo("TeamRocketBaseB2F", nil, nil, "across B1F, cameras and traps and all")
    ke2eAdvance()
    je2eShot("87_b2f")
    je2eTo("TeamRocketBaseB3F", nil, nil, "down to B3F")
    ke2eAdvance()
    expect(var(C.VAR_JOHTO_A6_B3F_SCENE) >= 1, "LANCE asked for the passwords")
    je2eShot("88_b3f")
    -- the office door is shut without them
    je2eTo("TeamRocketBaseB3F", 10, 10, "to the office door")
    face(KEY.UP); interact(); ke2eRead()
    expect(not flag(C.FLAG_JOHTO_A6_OFFICE_DOOR_OPEN), "locked without the passwords")
    for _, p in ipairs({{21, 7}, {5, 14}}) do
        expect(je2eVisit("TeamRocketBaseB3F", p[1], p[2]), "talked to the grunt at " .. p[1] .. "," .. p[2])
        ke2eRead()
        expect(je2eVisit("TeamRocketBaseB3F", p[1], p[2]), "and again after the fight")
        ke2eRead()
    end
    expect(flag(C.FLAG_JOHTO_A6_LEARNED_SLOWPOKETAIL) and flag(C.FLAG_JOHTO_A6_LEARNED_RATICATE_TAIL), "both passwords")
    je2eTo("TeamRocketBaseB3F", 10, 10, "back to the office door")
    face(KEY.UP); interact(); ke2eRead()
    expect(flag(C.FLAG_JOHTO_A6_OFFICE_DOOR_OPEN), "the door opens")
    ke2eGo(10, 8); ke2eAdvance()
    expect(var(C.VAR_JOHTO_A6_B3F_SCENE) == 3, "the executive is beaten (scene " .. var(C.VAR_JOHTO_A6_B3F_SCENE) .. ")")
    je2eShot("89_executive1")
    expect(je2eVisit("TeamRocketBaseB3F", 7, 2), "to the MURKROW (" .. where() .. ")")
    ke2eRead()
    expect(flag(C.FLAG_JOHTO_A6_LEARNED_HAIL_GIOVANNI), "HAIL GIOVANNI")

    -- ---- the transmitter ----
    -- the base's two floors are one maze: B3F's west stairs, B2F's east stairs, B3F's, B2F's
    for _, h in ipairs({{3, 2, "B2F"}, {27, 2, "B3F"}, {27, 14, "B2F"}}) do
        expect(ke2eUseWarp(h[1], h[2]) and ke2eHere() == "TeamRocketBase" .. h[3], "stairs to " .. h[3] .. " (" .. where() .. ")")
        if not ke2eControl() then ke2eAdvance() end
    end
    expect(ke2eGo(14, 13), "up to the transmitter room's door (" .. where() .. ")")
    face(KEY.UP); interact(); ke2eRead()
    expect(flag(C.FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN), "the transmitter door opens")
    ke2eGo(14, 11); ke2eAdvance()
    expect(var(C.VAR_JOHTO_A6_B2F_SCENE) >= 2, "the second executive is beaten")
    je2eShot("90_executive2")
    for i, y in ipairs({5, 7, 9}) do
        expect(ke2eGo(8, y), "to ELECTRODE " .. i .. " (" .. where() .. ")")
        face(KEY.LEFT); interact()
        ke2eAdvance()
    end
    expect(flag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED), "the base is cleared")
    expect(ja1Count(C.ITEM_HM09) == 1, "HM09 from LANCE")
    je2eShot("91_cleared")

    -- ---- PRYCE ----
    expect(ke2eUseWarp(3, 14) and ke2eHere() == "TeamRocketBaseB1F", "up to B1F (" .. where() .. ")")
    for _ = 1, 8 do
        if ke2eHere() == "MahoganyMart1F" then break end
        ke2eUseWarp(27, 2)
        if not ke2eControl() then ke2eAdvance() end
    end
    expect(ke2eHere() == "MahoganyMart1F", "up into the Mart (" .. where() .. ")")
    je2eTo("MahoganyTown", 6, 15, "out of the base to the gym")
    expect(keObjectAt(6, 14) == nil, "the fisherman is gone")
    je2eTo("MahoganyTown", 6, 15, "to the gym door again")
    walk(KEY.UP, 3); wait(80)
    expect(ke2eHere() == "MahoganyGym", "into Mahogany Gym (" .. where() .. ")")
    expect(je2eSlide(5, 4), "over the ice to PRYCE (" .. where() .. ")")
    face(KEY.UP); interact()
    je2eBattle("92_pryce", "PRYCE") -- ICE BEAM: resisted, but PSYCHIC cannot touch SNEASEL
    expect(flag(C.FLAG_BADGE_JOHTO_7_GET), "GLACIERBADGE")
    expect(ja1Count(C.ITEM_TM54) == 1, "TM54")
    je2eShot("93_badge")
    expect(je2eSlide(4, 17), "back over the ice (" .. where() .. ")")
    walk(KEY.DOWN, 2); wait(80)
    expect(ke2eHere() == "MahoganyTown", "out of the gym (" .. where() .. ")")
    je2eTo("MahoganyTown", 6, 15, "outside")
    je2eSave(7)
end)
