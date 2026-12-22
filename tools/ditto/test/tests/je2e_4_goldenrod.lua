-- END TO END, part 4 (Johto): from Route 34 into Goldenrod: Floria on Route 36 and in the flower
-- shop, WHITNEY and the PLAINBADGE, the SQUIRTBOTTLE, Sudowoodo, and Route 37 to Ecruteak City.
-- No flag is set by hand. Ends in Ecruteak, ready for part 5.
test(function()
    je2eLoad(3)
    expect(ke2eHere() == "Route34" and flag(C.FLAG_BADGE_JOHTO_2_GET), "part 3's end state")
    je2eTo("GoldenrodCity", 20, 20, "up Route 34 into Goldenrod")
    je2eShot("50_goldenrod")

    -- ---- the story should not hand out the SquirtBottle yet ----
    je2eTo("GoldenrodFlowerShop", 3, 6, "into the flower shop")
    expect(talkto(2, 4) or not hascontrol(), "talked to the teacher")
    ke2eRead()
    expect(ka2KeyItemCount(C.ITEM_SQUIRT_BOTTLE) == 0, "no bottle before meeting Floria")

    -- ---- Sudowoodo without the bottle ----
    je2eTo("Route36", 35, 10, "out to Route 36 below the weird tree")
    expect(keObjectAt(35, 9) ~= nil, "Sudowoodo stands there")
    face(KEY.UP); interact()
    je2eShot("51_weird_tree")
    ke2eAdvance()
    expect(keObjectAt(35, 9) ~= nil and not flag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO), "still there")
    expect(not ke2eGo(28, 1, {tries = 2, noclear = true}), "no way to Route 37 past it (" .. where() .. ")")

    -- ---- Floria ----
    expect(keObjectAt(33, 12) ~= nil, "Floria stands on Route 36")
    expect(ke2eTalk(33, 12), "reached Floria (" .. where() .. ")")
    je2eShot("52_floria")
    ke2eRead()
    expect(flag(C.FLAG_JOHTO_STORY_MET_FLORIA), "met Floria")
    je2eTo("GoldenrodFlowerShop", 3, 6, "back to the shop")
    local talked = false
    for _ = 1, 6 do
        local fl = keFindGfx(keGfx("LASS"))
        if fl and ke2eTalk(fl.x, fl.y) then ke2eRead(); talked = true end
        if flag(C.FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP) then break end
    end
    expect(talked and flag(C.FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP), "talked to Floria in the shop")
    talkto(2, 4); ke2eRead()
    expect(ka2KeyItemCount(C.ITEM_SQUIRT_BOTTLE) == 0, "no bottle without the PLAINBADGE")

    -- ---- WHITNEY ----
    je2eTo("GoldenrodGym", nil, nil, "into Goldenrod Gym")
    walk(KEY.UP, 3); log("in gym at " .. where()); je2eShot("53a_gym")
    je2eTo("GoldenrodGym", 8, 4, "through Goldenrod Gym to Whitney")
    face(KEY.UP); interact()
    je2eBattle("53_whitney_battle", "WHITNEY")
    expect(not flag(C.FLAG_BADGE_JOHTO_3_GET), "no badge while she cries")
    face(KEY.UP); interact(); ke2eRead()
    expect(not flag(C.FLAG_BADGE_JOHTO_3_GET), "still crying, no badge")
    je2eShot("54_crying")
    ke2eGo(8, 5); ke2eAdvance()
    expect(var(C.VAR_JOHTO_WHITNEY_SCENE) == 0, "the lass calmed her (" .. where() .. ")")
    je2eTo("GoldenrodGym", 8, 4, "back to Whitney")
    face(KEY.UP); interact(); ke2eRead()
    expect(flag(C.FLAG_BADGE_JOHTO_3_GET), "PLAINBADGE")
    expect(ja1Count(C.ITEM_TM45) == 1, "TM45")
    je2eShot("55_badge")

    -- ---- the SquirtBottle ----
    je2eTo("GoldenrodFlowerShop", 3, 6, "to the shop with the badge")
    talkto(2, 4); ke2eRead()
    expect(ka2KeyItemCount(C.ITEM_SQUIRT_BOTTLE) == 1, "SQUIRTBOTTLE")

    -- ---- Sudowoodo ----
    je2eTo("Route36", 35, 10, "back to the tree")
    local before = ke2eBattles or 0
    face(KEY.UP); interact()
    je2eBattle("56_sudowoodo_battle", "Sudowoodo")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO) and keObjectAt(35, 9) == nil, "Sudowoodo is gone")

    -- ---- on to Ecruteak ----
    je2eTo("Route37", nil, nil, "up Route 37")
    je2eShot("57_route37")
    je2eTo("EcruteakCity", nil, nil, "into Ecruteak City")
    je2eShot("58_ecruteak")
    expect(flag(C.FLAG_BADGE_JOHTO_3_GET) and not flag(C.FLAG_BADGE_JOHTO_4_GET), "three badges")
    je2eSave(4)
end)
