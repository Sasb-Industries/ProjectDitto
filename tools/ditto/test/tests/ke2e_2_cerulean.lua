-- End-to-end playthrough, part 2: Route 3, Mt. Moon (Miguel, the fossil), Route 4, Cerulean (the
-- rival, Nugget Bridge, Bill, Misty). Starts from part 1's end state.
-- Ends with ke2eSave(2).
test(function()
    ke2eLoad(1)
    expect(at(C.MAP_ROUTE3), "part 1 ended on Route 3 (" .. where() .. ")")
    repel(); ke2eHeal()

    -- Beat: Route 4's west end: the Magikarp salesman in the Pokemon Center
    expect(ke2eTo("Route4_PokemonCenter_1F"), "into Route 4's Pokemon Center (" .. where() .. ")")
    local n0 = ka2PartyCount()
    expect(talkto(1, 3), "talked to the Magikarp salesman")
    ka2ToQuestion()
    press(KEY.A, 1, 160) -- YES
    for _ = 1, 12 do if ka2PartyCount() > n0 then break end wait(30) end
    ke2eAdvance()
    local sp, lv = ka2Mon(ka2PartyCount())
    expect(ka2PartyCount() == n0 + 1 and sp == C.SPECIES_MAGIKARP and lv == 30, "bought a level 30 Magikarp (" .. tostring(sp) .. " lv " .. tostring(lv) .. ")")
    ke2eShot("2_05_magikarp")

    -- Beat: Mt. Moon, as far as Miguel on B2F
    expect(ke2eTo("MtMoon_1F"), "into Mt. Moon (" .. where() .. ")")
    ke2eShot("2_01_moon_1f")
    ke2eLog = {}
    expect(ke2eTo("MtMoon_B2F", 14, 13), "down to Mt. Moon B2F (" .. where() .. ")")
    ke2eShot("2_02_moon_b2f")
    ke2eLog = {}
    -- the four Rocket grunts here are fought as they spot the player; Miguel's trigger is at (14,11)
    expect(var(C.VAR_KANTO_SCENE_MT_MOON_B2F) == 0, "Miguel not met yet")
    walk(KEY.UP, 2)
    ke2eAdvance(800)
    expect(var(C.VAR_KANTO_SCENE_MT_MOON_B2F) == 1, "Miguel beaten (scene var 1)")
    -- the fossil: NO to the Dome Fossil first is covered by ka2; the player takes the Helix
    expect(talkto(14, 7), "talked to the Helix Fossil (" .. where() .. ")")
    wait(100)
    press(KEY.A, 1, 40)
    ke2eAdvance()
    expect(ka2Count(C.ITEM_HELIX_FOSSIL) == 1 and flag(C.FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON), "got the Helix Fossil")
    ke2eShot("2_03_fossil")

    -- Beat: out of Mt. Moon, over the ledges of Route 4 and on to Cerulean
    expect(ke2eTo("Route4"), "out of Mt. Moon onto Route 4 (" .. where() .. ")")
    ke2eShot("2_04_route4")
    expect(ke2eTo("CeruleanCity"), "walked into Cerulean City (" .. where() .. ")")
    ke2eShot("2_06_cerulean")

    -- Beat: Cerulean's gates before the S.S. Ticket: the policeman and the SLOWBRO girl block the way
    -- the player would need for later; the rival's ambush at the north exit comes first.
    expect(ke2eTo("CeruleanCity", 23, 10), "walked to Cerulean's north exit (" .. where() .. ")")
    ke2eShot("2_07_north_exit")
    expect(var(C.VAR_KANTO_SCENE_CERULEAN_RIVAL) == 0, "the rival has not ambushed the player yet")
    expect(ke2eTo("Route24"), "up to Route 24, past the rival (" .. where() .. ")")
    ke2eShot("2_08_rival_done")
    expect(var(C.VAR_KANTO_SCENE_CERULEAN_RIVAL) == 1, "Cerulean rival beaten, scene var 1 (" .. var(C.VAR_KANTO_SCENE_CERULEAN_RIVAL) .. ")")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_CERULEAN_BULBASAUR"))), "beat the Bulbasaur team (he holds the line strong against a Squirtle)")

    -- Beat: Nugget Bridge (five trainers, then the mystery TRAINER's NUGGET and battle) and Route 25 to Bill
    expect(ke2eTo("Route25_SeaCottage"), "across Nugget Bridge and Route 25 to Bill's cottage (" .. where() .. ")")
    expect(ka2Count(C.ITEM_NUGGET) == 1, "the bridge's NUGGET (" .. ka2Count(C.ITEM_NUGGET) .. ")")
    expect(var(C.VAR_KANTO_SCENE_ROUTE24) == 1, "Route 24 scene var 1")
    ke2eShot("2_09_bill_cottage")
    expect(keObjectAt(10, 6) ~= nil, "Bill the Clefairy is at (10,6)")
    ke2eTalk(10, 6)
    wait(300)
    for _ = 1, 5 do press(KEY.A, 1, 200) end
    wait(100)
    press(KEY.A, 1, 40) -- YES: he steps into the teleporter
    for _ = 1, 40 do if hascontrol() then break end hold(KEY.A, 4); wait(40) end
    expect(hascontrol(), "control back after Bill's plea (" .. where() .. ")")
    expect(keCheckFrom(4, 6, KEY.UP), "used the PC")
    wait(60)
    for _ = 1, 60 do
        if hascontrol() and flag(C.FLAG_KANTO_STORY_HELPED_BILL) then break end
        hold(KEY.A, 4); wait(60)
    end
    expect(flag(C.FLAG_KANTO_STORY_HELPED_BILL), "the Cell Separator ran")
    local bill
    for _, o in ipairs(keObjects()) do if o.gid == keGfx("KANTO_BILL") then bill = o end end
    expect(bill ~= nil, "Bill the human is in the room")
    ke2eTalk(bill.x, bill.y)
    ke2eAdvance(400)
    expect(ka2Count(C.ITEM_SS_TICKET) == 1 and flag(C.FLAG_KANTO_GOT_SS_TICKET), "got the S.S. TICKET")
    ke2eShot("2_10_ticket")

    -- Beat: back in Cerulean the policeman and the SLOWBRO girl step aside; the Rocket grunt behind the robbed house
    expect(ke2eTo("CeruleanCity", 34, 7), "walked round the east side to behind the robbed house (" .. where() .. ")")
    expect(keObjectAt(33, 6) ~= nil, "the grunt is behind the house")
    walk(KEY.LEFT, 1)
    ke2eAdvance(800)
    ke2eShot("2_11_grunt_done")
    expect(hmcount(C.ITEM_TM28) == 1 and flag(C.FLAG_KANTO_GOT_TM28_FROM_ROCKET), "got TM28 from the grunt")
    expect(var(C.VAR_KANTO_SCENE_CERULEAN_ROCKET) == 1, "the grunt's scene var is set")

    -- Beat: Misty
    expect(ke2eTo("CeruleanCity_Gym"), "into Cerulean Gym (" .. where() .. ")")
    ke2eShot("2_12_gym")
    -- (the gym's trainers spot the player first; each scene is played out, then Misty is talked to)
    for _ = 1, 3 do
        if ktrInBattle() then ktrWinBattle(800) end
        if ke2eControl() and flag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_MISTY"))) then break end
        ke2eTalk(8, 6)
        ke2eAdvance(800)
        if ktrInBattle() then ktrWinBattle(800) end
        ke2eAdvance(800)
    end
    ke2eShot("2_13_misty_done")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_MISTY"))), "beat Misty")
    expect(flag(C.FLAG_BADGE_KANTO_2_GET), "the CASCADEBADGE")
    expect(hmcount(C.ITEM_TM03) == 1 and flag(C.FLAG_KANTO_STORY_DEFEATED_MISTY), "TM03 and the defeated flag")
    expect(ke2eTo("CeruleanCity"), "out of the gym (" .. where() .. ")")
    ke2eSave(2)
end)
