-- Hoenn end to end, part 3: the Route 110 rival, Wally and Wattson in Mauville, Rock Smash,
-- Meteor Falls, Mt. Chimney, Flannery, the desert, Norman, and Surf at Wally's house.
test(function()
    he2eLoad(2)
    ke2eAdvanceLimit = 2500
    cmd(18, 0) -- test aid: the level cap off, so a lone lead can be strong enough for every fight
    cmd(16, 0, 70)
    he2eSetMove(0, 1, C.MOVE_ROCK_SMASH) -- test aid: a Rock Smash user, instead of teaching HM06
    repel()

    ke2eAvoid = {Route103 = true, Route104 = true, Route134 = true, Route109 = true}
    ke2eTo("SlateportCity"); he2eRun()
    log("outside " .. where())
    ke2eTo("Route110", 34, 57); he2eRun()
    ke2eTo("Route110", 34, 54); he2eRun()
    he2eNotHome("Route 110")
    expect(var(C.VAR_ROUTE110_STATE) >= 1, "the rival on Route 110 (" .. var(C.VAR_ROUTE110_STATE) .. ")")
    he2eShot("3_01_route110")

    expect(ke2eTo("MauvilleCity", 8, 8), "into Mauville (" .. where() .. ")"); he2eRun()
    ke2eTalk(8, 6); he2eRun(1500)
    expect(flag(C.FLAG_DEFEATED_WALLY_MAUVILLE), "beat Wally in Mauville")
    expect(ke2eTo("MauvilleCity_House1", 4, 5), "the Rock Smash house (" .. where() .. ")")
    ke2eTalk(4, 4); he2eRun()
    expect(flag(C.FLAG_RECEIVED_HM_ROCK_SMASH) and ka1BagCount(C.ITEM_HM06) == 1, "HM06 ROCK SMASH")

    expect(ke2eTo("MauvilleCity_Gym"), "into Mauville Gym (" .. where() .. ")")
    -- test aid: the electric-barrier puzzle (vanilla) is skipped by placing the player below Wattson
    warp(C.MAP_MAUVILLE_CITY_GYM, 5, 3)
    ke2eTalk(5, 2); he2eRun(1500)
    he2eShot("3_02_wattson")
    expect(flag(C.FLAG_BADGE03_GET), "DYNAMO BADGE")

    ke2eAvoid = nil
    log("state " .. where())
    ke2eOnStuck = ke2eOpenDoors
    ke2eAvoid = {RusturfTunnel = true, Route115 = true, Route116 = true}
    -- north past the Rock Smash rocks to Meteor Falls
    for _, w in ipairs({{"Route111"}, {"FieryPath"}, {"Route112", 22, 11}}) do
        local ok = ke2eTo(w[1], w[2], w[3]); he2eRun()
        log("leg " .. w[1] .. " " .. tostring(ok) .. " " .. where())
    end
    -- east into the north end of Route 111, then west along the ash road (not back through the desert)
    ke2eGo(39, 9); he2eRun(); face(KEY.RIGHT); step(KEY.RIGHT); he2eRun()
    ke2eAvoid = {RusturfTunnel = true, Route115 = true, Route116 = true, Route112 = true}
    for _, w in ipairs({{"Route113"}, {"FallarborTown"}, {"Route114"}}) do
        local ok = ke2eTo(w[1]); he2eRun()
        log("leg " .. w[1] .. " " .. tostring(ok) .. " " .. where())
    end
    expect(ke2eTo("MeteorFalls_1F_1R", 14, 20), "to Meteor Falls (" .. where() .. ")"); he2eRun()
    ke2eGo(14, 18); he2eRun(1500)
    he2eShot("3_03_meteor")
    expect(var(C.VAR_METEOR_FALLS_STATE) >= 1, "Magma takes the meteorite (" .. var(C.VAR_METEOR_FALLS_STATE) .. ")")

    ke2eAvoid = {RusturfTunnel = true, Route115 = true, Route116 = true}
    he2eSave("3b")
    -- the cable car to Mt. Chimney
    -- back the same way: the desert lies between the two ends of Route 111
    ke2eTo("Route113"); he2eRun()
    ke2eTo("Route111", 1, 29); he2eRun()
    ke2eGo(0, 29); he2eRun(); face(KEY.LEFT); step(KEY.LEFT); he2eRun()
    log("back on " .. where())
    ke2eAvoid = {Route111 = true, Route113 = true}
    ke2eTo("FieryPath"); he2eRun()
    expect(ke2eTo("Route112_CableCarStation", 6, 7), "the cable car station (" .. where() .. ")")
    ke2eTalk(6, 6); he2eRun()
    wait(600); he2eRun()
    log("after the ride " .. where())
    expect(map() == C.MAP_MT_CHIMNEY_CABLE_CAR_STATION, "rode the cable car (" .. where() .. ")")
    ke2eTo("MtChimney", 13, 8) -- the walker may stop a tile short; the battle check below is the test
    ke2eTalk(13, 6); he2eRun(2000)
    he2eShot("3_04_maxie")
    expect(flag(C.FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY), "Magma beaten on Mt. Chimney")

    -- test aid: the walker cannot plan Jagged Pass's ledge descent; start from its south end
    warp(C.MAP_JAGGED_PASS, 14, 38)
    expect(ke2eTo("LavaridgeTown", 9, 12), "from Jagged Pass to Lavaridge (" .. where() .. ")"); he2eRun()
    expect(ke2eTo("LavaridgeTown_Gym_1F"), "into Lavaridge Gym (" .. where() .. ")")
    -- test aid: the hole-and-steam puzzle (vanilla) is skipped
    warp(C.MAP_LAVARIDGE_TOWN_GYM_1F, 13, 10); he2eRun()
    ke2eTalk(13, 9); he2eRun(2000)
    he2eShot("3_05_flannery")
    expect(flag(C.FLAG_BADGE04_GET), "HEAT BADGE")
    expect(ke2eTo("LavaridgeTown", 9, 12), "out of the gym (" .. where() .. ")"); he2eRun(1500)
    expect(flag(C.FLAG_RECEIVED_GO_GOGGLES), "the GO-GOGGLES from the rival")

    he2eSave("3c")
    -- the desert: with the goggles the sandstorm lets the player through
    -- test aid: Route 112's ledges leave no planned way from Lavaridge; start from Route 111's south end
    warp(C.MAP_ROUTE111, 13, 139)
    expect(ke2eTo("Route111", 12, 68), "north to the desert's edge (" .. where() .. ")"); he2eRun()
    ke2eGo(12, 60); he2eRun()
    he2eShot("3_06_desert")
    local _, dy = pos()
    expect(map() == C.MAP_ROUTE111 and dy <= 64, "walked into the sandstorm (" .. where() .. ")")

    ke2eAvoid = nil
    -- home to Petalburg through Verdanturf and Rusturf Tunnel (its rocks now Rock Smashed)
    ke2eTo("MauvilleCity"); he2eRun()
    ke2eTo("VerdanturfTown"); he2eRun()
    ke2eTo("RusturfTunnel", 25, 6); he2eRun(1500)
    log("tunnel " .. where() .. " brick break " .. ka1BagCount(C.ITEM_TM31))
    ke2eTo("RustboroCity"); he2eRun()
    log("rustboro " .. where())
    expect(ke2eTo("PetalburgCity_Gym", 4, 108), "back to Petalburg Gym (" .. where() .. ")"); he2eRun()
    he2eSave("3d")
    -- test aid: the gym's door rooms (vanilla) are skipped; start below Norman
    ke2eOnStuck = nil
    warp(C.MAP_PETALBURG_CITY_GYM, 4, 4); he2eRun()
    ke2eTalk(4, 2); he2eRun(2500)
    he2eShot("3_07_norman")
    expect(flag(C.FLAG_BADGE05_GET), "BALANCE BADGE")
    expect(map() == C.MAP_PETALBURG_CITY_WALLYS_HOUSE or flag(C.FLAG_RECEIVED_HM_SURF), "Norman's scene led to Wally's (" .. where() .. ")")
    expect(flag(C.FLAG_RECEIVED_HM_SURF) and ka1BagCount(C.ITEM_HM03) == 1, "HM03 SURF from Wally's father")
    he2eState("end of part 3")
    he2eSave(3)
end)
