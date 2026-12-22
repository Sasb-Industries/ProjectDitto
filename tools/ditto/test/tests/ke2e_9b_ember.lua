-- End-to-end playthrough, part 10: the Seagallop from Vermilion, Fly between the islands, Mt. Ember
-- and MOLTRES, the ferry home, and west out of Kanto to the League gate on the Johto side.
-- Loads state 9, saves state 10.
test(function()
    ke2eLoad(9)
    repel(); ke2eHeal()
    expect(ksstSevii() == 10, "the Sevii quest is done")

    -- Vermilion's pier: the S.S. Anne is gone, the Seagallop menu opens
    expect(ke2e2Fly(KE2E2_FLY.vermilion, C.MAP_VERMILION_CITY), "flew to Vermilion (" .. where() .. ")")
    expect(ke2eGo(23, 32), "walked to the pier (" .. where() .. ")")
    step(KEY.DOWN); wait(240)
    shot("ke2e_10_01_vermilion_menu")
    hold(KEY.A, 4); wait(60) -- ONE ISLAND is the first entry
    ksstRun("e2e_vsail", 6)
    expect(at(C.MAP_ONE_ISLAND_HARBOR), "sailed to One Island (" .. where() .. ")")

    -- Fly between the islands
    expect(ke2eTo("OneIsland"), "into One Island (" .. where() .. ")")
    local lit, one = ke2e2FlyLit("ke2e_10_02_fly_islands")
    expect(hascontrol(), "the map closed (" .. where() .. ")")
    log("lit " .. #lit .. " player " .. one[1] .. "," .. one[2])
    for _, c in ipairs(lit) do log("marker " .. c[1] .. "," .. c[2]) end
    expect(#lit >= 2, "Two and Three Island offered (" .. #lit .. ")")
    expect(ke2e2Fly(lit[#lit], C.MAP_THREE_ISLAND), "flew to Three Island (" .. where() .. ")")
    ke2eShot("10_02b_three")
    expect(ke2e2Fly(one, C.MAP_ONE_ISLAND), "flew back to One Island (" .. where() .. ")")

    -- Mt. Ember, on foot
    repel(); ke2eHeal()
    expect(ke2eTo("MtEmber_Exterior"), "up Kindle Road to Mt. Ember (" .. where() .. ")")
    expect(ke2eGo(28, 47), "at the foot (" .. where() .. ")")
    -- the way in needs two boulders shoved aside (Rock Smash rocks are left alone)
    expect(ke2e2Soko("LLLLLUULLLLLLDLLLLLLLLULLLLLUUULUUUUUUUUURRDDRRDDDDRRRRDRDRRRRRRRUUUUUUUULLLLLLDDDLLLLUUULUUUUUUUU", "ember"),
        "pushed up to the summit path (" .. where() .. ")")
    expect(ke2eTo("MtEmber_Summit", 9, 14), "climbed Mt. Ember (" .. where() .. ")")
    ke2eShot("10_03_summit")
    local keys = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
    local delta = {U = {0, -1}, D = {0, 1}, L = {-1, 0}, R = {1, 0}}
    local strong = false
    for c in ("URUULLULLUULURRRRUU"):gmatch(".") do
        local x, y = pos()
        if objat(x + delta[c][1], y + delta[c][2]) then
            if not strong then
                face(keys[c]); interact()
                ksstRun("e2e_strength", 2)
                strong = true
            end
            hold(keys[c], 24); wait(40)
        else
            expect(step(keys[c]), "stepped " .. c .. " (" .. where() .. ")")
        end
    end
    expect(at(C.MAP_MT_EMBER_SUMMIT, 9, 7), "below MOLTRES (" .. where() .. ")")
    face(KEY.UP); interact(); wait(100)
    hold(KEY.A, 4); wait(200)
    for _ = 1, 600 do if ktrInBattle() then break end hold(KEY.A, 4); wait(10) end
    expect(ktrInBattle(), "MOLTRES battles")
    wait(400)
    local sp, lv = ktrEnemy(1)
    expect(sp == C.SPECIES_MOLTRES and lv == 55, "MOLTRES at 55 (" .. tostring(sp) .. ", " .. tostring(lv) .. ")")
    ke2eShot("10_04_moltres")
    expect(ktrWinBattle(), "won")
    ke2eAdvance()
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_MOLTRES) and objat(9, 6) == nil, "MOLTRES is gone")

    -- home: down the summit, Fly to One Island (the way down has its boulders again), the ferry
    repel(); ke2eHeal()
    expect(ke2eTo("MtEmber_Exterior"), "down from the summit (" .. where() .. ")")
    expect(ke2e2Fly(one, C.MAP_ONE_ISLAND), "flew from Mt. Ember to One Island (" .. where() .. ")")
    repel()
    ke2e2Sail("OneIsland_Harbor", 0, "VermilionCity", "10_one_home_menu")
    expect(at(C.MAP_VERMILION_CITY, 23, 32), "landed on the pier (" .. where() .. ")")
    ke2eShot("10_05_vermilion")

    -- west: Route 22's gatehouse to the League gate; the JOHTO guard lets seven badges through
    expect(ke2e2Fly(KE2E2_FLY.viridian, C.MAP_VIRIDIAN_CITY), "flew to Viridian (" .. where() .. ")")
    expect(ke2eTo("VictoryRoadGate"), "through Route 22 to the League gate (" .. where() .. ")")
    ke2eShot("10_06_gate")
    expect(var(C.VAR_KANTO_ROUTE22_LATE) == 0, "no late rival yet (" .. var(C.VAR_KANTO_ROUTE22_LATE) .. ")")
    expect(objat(10, 11) ~= nil, "the JOHTO guard is in the way")
    expect(ke2eTalk(10, 11), "the guard (" .. where() .. ")")
    ke2eShot("10_07_guard")
    ke2eAdvance()
    expect(flag(C.FLAG_DITTO_JOHTO_GATE_OPEN) and objat(10, 11) == nil, "the way to JOHTO is open")
    expect(objat(3, 5) ~= nil, "the MT. SILVER guard stays")
    expect(ke2eGo(9, 16), "down to the Route 26 door (" .. where() .. ")")
    ke2eShot("10_08_door")
    ke2eSave(10)
end)
