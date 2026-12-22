-- END TO END, part 3 (Johto): Route 32, Union Cave, Azalea, the Slowpoke Well, BUGSY and the
-- HIVEBADGE, SILVER's second battle, the FARFETCH'D in Ilex Forest, the Charcoal Master and on to
-- Route 34. No flag is set by hand. Ends on Route 34, ready for part 4.
test(function()
    je2eLoad(2)
    expect(ke2eHere() == "Route32" and flag(C.FLAG_BADGE_JOHTO_1_GET), "part 2's end state")

    -- ---- Route 32 ----
    je2eTo("Route32", 19, 7, "to the cooltrainer")
    je2eTalk(19, 8, "33_cooltrainer", "the cooltrainer")
    expect(ja1Count(C.ITEM_MIRACLE_SEED) == 1, "MIRACLE SEED (Egg and badge are both real)")
    -- the SLOWPOKETAIL salesman's offer, then into Union Cave
    je2eTo("UnionCave1F", nil, nil, "down Route 32 into Union Cave")
    je2eShot("34_unioncave")
    je2eTo("Route33", nil, nil, "through Union Cave to Route 33")
    je2eTo("AzaleaTown", 8, 10, "into Azalea Town")
    je2eShot("35_azalea")

    -- ---- what the story should not allow yet ----
    je2eTo("AzaleaTown", 10, 17, "below the Gym")
    expect(not ke2eGo(10, 16, {tries = 2, noclear = true}) and ke2eHere() == "AzaleaTown", "the Rocket blocks the Gym (" .. where() .. ")")
    je2eShot("36_gym_blocked")
    je2eTo("AzaleaTown", 31, 10, "by the Slowpoke Well")
    expect(not ke2eGo(31, 8, {tries = 2, noclear = true}), "the guard blocks the Well (" .. where() .. ")")

    -- ---- Kurt, the Well ----
    je2eTo("KurtsHouse", 3, 3, "to Kurt")
    face(KEY.UP); interact()
    je2eScene("37_kurt", "Kurt's speech")
    expect(flag(C.FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET), "the guard at the Well left")
    local before = ke2eBattles or 0
    je2eTo("SlowpokeWellB1F", nil, nil, "down the Slowpoke Well")
    je2eShot("38_well")
    -- the grunts spot the player on the way to the head grunt at (5,2)
    for _ = 1, 4 do
        if flag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED) then break end
        ke2eTalk(5, 2)
        ke2eAdvance()
    end
    expect(flag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED), "the Well is cleared (" .. where() .. ", " .. ((ke2eBattles or 0) - before) .. " battles)")
    expect((ke2eBattles or 0) > before, "the Rockets were really fought")
    je2eShot("39_well_done")
    expect(ke2eHere() == "KurtsHouse", "woke in Kurt's house (" .. where() .. ")")

    -- ---- BUGSY ----
    je2eTo("AzaleaGym", 5, 8, "into Azalea Gym")
    face(KEY.UP); interact()
    je2eBattle("40_bugsy_battle", "BUGSY")
    expect(flag(C.FLAG_BADGE_JOHTO_2_GET), "HIVEBADGE")
    expect(ja1Count(C.ITEM_TM52) == 1, "TM52")
    je2eShot("41_badge")
    je2eTo("AzaleaTown", 8, 10, "out of the gym, west edge")

    -- ---- SILVER ----
    before = ke2eBattles or 0
    ke2eGo(5, 10)
    ke2eAdvance()
    expect(var(C.VAR_JOHTO_A2_AZALEA_SCENE) == 2 and (ke2eBattles or 0) > before, "SILVER's battle played (" .. where() .. ")")
    je2eShot("42_after_silver")

    -- ---- Ilex Forest ----
    je2eTo("IlexForest", 8, 29, "into Ilex Forest")
    je2eShot("43_ilex")
    expect(keObjectAt(8, 26) ~= nil, "the woodcutter shuts the way north")
    expect(not ke2eGo(8, 24, {tries = 2, noclear = true}), "cannot get north before the FARFETCH'D (" .. where() .. ")")
    je2eShot("44_blocked")
    je2eTo("IlexForest", 7, 29, "beside the apprentice")
    face(KEY.UP); interact()
    expect(not ke2eControl(), "the apprentice speaks")
    ke2eRead()
    local herd = {{14, 32, KEY.UP, 2}, {15, 24, KEY.DOWN, 8}, {15, 28, KEY.DOWN, 9}, {11, 35, KEY.LEFT, 10}}
    for i, h in ipairs(herd) do
        je2eTo("IlexForest", h[1], h[2], "herding, spot " .. i)
        face(h[3]); interact()
        ke2eAdvance()
        wait(120)
        expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == h[4], "FARFETCH'D moved (" .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. " want " .. h[4] .. ", " .. where() .. ")")
    end
    je2eShot("45_farfetchd_home")
    expect(flag(C.FLAG_JOHTO_A2_HERDED_FARFETCHD), "quest done")
    je2eTo("IlexForest", 5, 29, "to the Charcoal Master")
    face(KEY.UP); interact()
    ke2eRead()
    expect(ja1Count(C.ITEM_SEA_INCENSE) == 1, "SEA INCENSE")
    -- the Kiln's apprentice gives CHARCOAL
    je2eTo("CharcoalKiln", 3, 5, "into the Kiln")
    wait(30)
    for _ = 1, 8 do
        for y = 2, 4 do
            for x = 4, 6 do
                if ja1Count(C.ITEM_CHARCOAL) == 0 and keObjectAt(x, y) and talkto(x, y) then ke2eAdvance() end
            end
        end
        if ja1Count(C.ITEM_CHARCOAL) > 0 then break end
    end
    expect(ja1Count(C.ITEM_CHARCOAL) == 1, "CHARCOAL")
    je2eTo("IlexForest", 15, 15, "back to the forest, the Headbutt man")
    face(KEY.UP); interact()
    ke2eRead()
    expect(ja1Count(C.ITEM_TM56) == 1, "TM56 Headbutt")

    -- ---- north to Route 34 ----
    je2eTo("Route34", 13, 36, "out of Ilex Forest to Route 34")
    je2eShot("46_route34")
    expect(flag(C.FLAG_BADGE_JOHTO_2_GET) and not flag(C.FLAG_BADGE_JOHTO_3_GET), "two badges")
    je2eSave(3)
end)
