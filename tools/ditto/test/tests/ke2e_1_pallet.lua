-- End-to-end playthrough, part 1: arrive in Pallet Town from Route 21 with Hoenn's five badges,
-- Oak's lab (rival naming, starter, lab battle), the Viridian Mart parcel, the Pokedex, the
-- Route 22 rival. No flag is set between beats; only the arrival state below is set up.
-- Ends with ke2eSave(1).
local OAK, RIVAL = 4, 8

test(function()
    newgame()
    ke2eTeam()
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM06)
    setflag(C.FLAG_SYS_POKEMON_GET); setflag(C.FLAG_SYS_POKEDEX_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do setflag(f) end
    ktrSetBattleStyle(); repel()

    -- Beat: arrive in Pallet Town by sea (Route 21 North, connected to Pallet's south edge)
    warp(C.MAP_ROUTE21_TIDAL_ISLE, 10, 13)
    expect(ke2eTo("PalletTown"), "surfed from the Tidal Isle to Pallet Town (" .. where() .. ")")
    ke2eShot("1_01_pallet_arrival")
    expect(at(C.MAP_PALLET_TOWN), "in Pallet Town")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 0 and not flag(C.FLAG_KANTO_STORY_GOT_STARTER), "story state is fresh")

    -- Beat: Oak's lab. Walking in plays the arrival scene and the rival naming screen.
    expect(ke2eTo("PalletTown_ProfessorOaksLab"), "walked into Oak's lab (" .. where() .. ")")
    wait(40); ke2eShot("1_02_lab_scene")
    local named = false
    ka1OnNamed = function() named = true; ke2eShot("1_03_naming") end
    ka1Advance(300, {{KEY.A, 2}, {KEY.RIGHT, 1}, {KEY.A, 1}})
    ka1OnNamed = nil
    expect(named, "the rival naming screen opened")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 2, "scene 2: choose a starter")
    expect(hascontrol(), "control after the naming scene")

    -- the starter: the Squirtle ball from below it
    go(9, 6); go(9, 5); face(KEY.UP); interact()
    expect(untilmenu(40), "Oak asks to confirm the choice")
    hold(KEY.A, 4); wait(30)
    ka1Advance(200, {})
    expect(ka1PartyCount() == 3, "the party has 3 Pokemon")
    local sp, lv = ka1PartySpecies(3)
    expect(sp == C.SPECIES_WARTORTLE and lv == 30, "got WARTORTLE at level 30 (" .. tostring(sp) .. " L" .. tostring(lv) .. ")")
    expect(var(C.VAR_KANTO_STARTER) == C.KANTO_STARTER_SQUIRTLE and flag(C.FLAG_KANTO_STORY_GOT_STARTER), "starter recorded")
    ke2eShot("1_04_starter")

    -- the rival battle on the way out; the lab's door
    expect(ke2eTo("PalletTown"), "left the lab (" .. where() .. ")")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 4, "scene 4 after the lab battle (" .. var(C.VAR_KANTO_OAKS_LAB_SCENE) .. ")")
    expect(flag(C.FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB), "beat the rival in the lab")
    ke2eShot("1_05_after_lab_battle")

    -- Beat: Viridian. Route 1 on foot (the free Potion from the Mart clerk), then the Mart's parcel scene
    expect(ke2eTo("Route1", 6, 29), "walked up Route 1 (" .. where() .. ")")
    local clerk
    for _, o in ipairs(keObjects()) do if o.x == 6 and o.y >= 26 and o.y <= 30 and o.localId ~= 0xFF then clerk = o end end
    expect(clerk ~= nil, "the clerk is on Route 1")
    ke2eTalk(clerk.x, clerk.y); ke2eAdvance()
    expect(ka1BagCount(C.ITEM_POTION) >= 1 and flag(C.FLAG_KANTO_STORY_GOT_ROUTE1_POTION), "Route 1 clerk's free POTION")
    expect(ke2eTo("ViridianCity_Mart"), "walked into Viridian's Mart (" .. where() .. ")")
    ke2eAdvance()
    expect(ka1BagCount(C.ITEM_OAKS_PARCEL) == 1, "got OAK'S PARCEL")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 5, "scene 5 (parcel in hand)")
    ke2eShot("1_06_parcel")
    -- the old man still lies across the north road (the parcel is not delivered): the way north is stopped
    expect(ke2eTo("ViridianCity", 22, 12), "walked to the north road (" .. where() .. ")")
    expect(objat(21, 11) == keGfx("KANTO_OLD_MAN_LYING_DOWN"), "the old man lies across the road until the Pokedex is delivered")
    ke2eShot("1_06b_old_man")
    expect(ka1StepIntoScene(KEY.UP), "the private-property trigger fires at (22,11)")
    ka1Advance()
    local _, oy = pos()
    expect(oy == 12, "pushed back down (" .. where() .. ")")

    -- Beat: the Pokedex. Back to Oak with the parcel.
    expect(ke2eTo("PalletTown_ProfessorOaksLab"), "back to Oak's lab (" .. where() .. ")")
    wait(30)
    ke2eTalk(6, 3)
    ke2eAdvance(500)
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 6, "scene 6 after the Pokedex scene")
    expect(ka1BagCount(C.ITEM_POKE_BALL) == 5, "five POKe BALLS")
    expect(flag(C.FLAG_SYS_NATIONAL_DEX), "the National POKeDEX")
    expect(ka1BagCount(C.ITEM_OAKS_PARCEL) == 0, "the parcel was handed over")
    ke2eShot("1_07_pokedex")

    -- Beat: the old man is up; the Route 22 rival ambushes the player on the way west
    expect(ke2eTo("ViridianCity", 22, 8), "Viridian's north road is open (" .. where() .. ")")
    expect(objat(21, 11) == nil, "nobody lies on (21,11) any more")
    ke2eShot("1_08_road_open")
    expect(ke2eTo("Route22", 35, 5), "west into Route 22 (" .. where() .. ")")
    ke2eGo(32, 5)
    ke2eAdvance(600) -- the rival's trigger, battle and walk-off
    ke2eShot("1_09_route22_after")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 7, "scene 7 after the Route 22 rival (" .. var(C.VAR_KANTO_OAKS_LAB_SCENE) .. ")")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_ROUTE22_EARLY_BULBASAUR"))), "beat the early Route 22 rival (he takes Bulbasaur's line against a Squirtle)")

    -- Beat: the Route 22 north gate guard stops a player without the Boulder Badge (a gate that must hold)
    expect(ke2eTo("Route22_NorthEntrance", 7, 3), "walked up to the Route 23 gatehouse guard (" .. where() .. ")")
    expect(ka1StepIntoScene(KEY.UP), "the guard stops the player")
    ka1Advance()
    expect(not flag(C.FLAG_KANTO_STORY_BOULDER_GUARD_OK), "the guard has not seen a badge")
    ke2eShot("1_10_route22_guard")

    -- Beat: Viridian Forest, all five bug catchers fought for real (Lv 100 lead)
    ke2eAvoid = {Route2_ViridianForest_NorthEntrance = true, PewterCity = true} -- the east strip of Route 2 is not the way
    expect(ke2eTo("ViridianForest"), "into Viridian Forest (" .. where() .. ")")
    ke2eShot("1_11_forest")
    ke2eAvoid = nil
    expect(ke2eTo("Route2_ViridianForest_NorthEntrance"), "through Viridian Forest to the north gatehouse (" .. where() .. ")")
    local bugs = 0
    for _, t in ipairs({"RICK", "DOUG", "SAMMY", "ANTHONY", "CHARLIE"}) do
        if flag(ktrFlag(ktrId("TRAINER_KANTO_BUG_CATCHER_" .. t))) then bugs = bugs + 1 end
    end
    log("bug catchers beaten on the way through: " .. bugs .. " of 5")
    expect(ke2eTo("PewterCity"), "walked up Route 2 to Pewter City (" .. where() .. ")")
    ke2eShot("1_12_pewter")

    -- Beat: Pewter's museum (the fee, then Old Amber)
    local money = ktrMoney()
    expect(ke2eUseWarp(17, 6), "walked into the museum by the front door (" .. where() .. ")")
    ke2eGo(14, 6)
    expect(ka1StepIntoScene(KEY.UP), "the museum desk asks for the fee")
    expect(untilmenu(20), "fee yes/no")
    ke2eShot("1_13_museum_fee")
    hold(KEY.A, 4); wait(30)
    ka1Advance()
    expect(ktrMoney() == money - 50, "paid 50 (" .. money .. " -> " .. ktrMoney() .. ")")
    -- the Old Amber wing is behind the museum's east door, past a cut tree at (30,5)
    expect(ke2eTo("PewterCity"), "back outside (" .. where() .. ")")
    expect(ke2eCut(30, 5), "cut the tree beside the museum's east door (" .. where() .. ")")
    expect(ke2eUseWarp(25, 4), "into the Old Amber wing (" .. where() .. ")")
    expect(ke2eGo(21, 4), "to the Old Amber scientist (" .. where() .. ")")
    ke2eTalk(21, 3); ke2eAdvance()
    expect(ka1BagCount(C.ITEM_OLD_AMBER) == 1 and flag(C.FLAG_KANTO_GOT_OLD_AMBER), "got the OLD AMBER")
    ke2eShot("1_14_amber")

    -- (Cut trees grow back whenever the map reloads, as in Emerald, so the garden outside the east door
    -- shuts again behind the player: cut the tree once more to get out.)
    expect(ke2eTo("PewterCity"), "back out of the wing (" .. where() .. ")")
    expect(keObjectAt(30, 5) ~= nil, "the cut tree has grown back after the visit")
    expect(ke2eCut(30, 5), "cut the tree again to leave the garden (" .. where() .. ")")

    -- Beat: Brock. In by the gym door, past Camper Liam's gaze (a real fight), to the leader.
    expect(ke2eTo("PewterCity_Gym"), "into Pewter Gym (" .. where() .. ")")
    ke2eGo(6, 6)
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_CAMPER_LIAM"))), "beat Camper Liam on the way")
    ke2eTalk(6, 5)
    ke2eShot("1_15_brock_talk")
    ke2eAdvance(800)
    ke2eShot("1_15_brock_done")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_BROCK"))), "beat Brock")
    expect(flag(C.FLAG_BADGE_KANTO_1_GET), "BOULDERBADGE")
    expect(ka1BagCount(C.ITEM_TM39) == 1, "TM39")
    expect(var(C.VAR_KANTO_PEWTER_SCENE) == 1, "Pewter scene 1: the aide waits")

    -- Beat: Oak's aide by the east exit hands over the substitute gift, then the way east to Route 3
    expect(ke2eTo("PewterCity", 45, 22), "out of the gym and east across Pewter (" .. where() .. ")")
    expect(ke2eTo("Route3"), "east exit open: on to Route 3 (" .. where() .. ")")
    expect(ka1BagCount(C.ITEM_RARE_CANDY) == 2, "two RARE CANDIES from the aide on the way (" .. ka1BagCount(C.ITEM_RARE_CANDY) .. ")")
    expect(var(C.VAR_KANTO_PEWTER_SCENE) == 2, "Pewter scene 2")
    ke2eShot("1_16_route3")
    ke2eSave(1)
end)
