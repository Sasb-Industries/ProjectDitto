-- End-to-end playthrough, part 11: the Kanto return. From part 10's state, with JOHTO's part
-- stood in for by EXACTLY these changes: FLAG_BADGE_JOHTO_1_GET..8_GET set and ITEM_HM10 (Rock
-- Climb, from the Dragon's Den) given. Nothing else. Viridian Gym and GIOVANNI, the late rival on
-- Route 22, Route 23's guards, Victory Road with real boulder pushes, up to the Indigo Plateau.
-- Loads state 10, saves state 11.
local function open(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    return (emu:read16(grid + 2 * ((y + 7) * w + x + 7)) >> 10) & 3 == 0
end

local function solve(start, keys, flagc, bx, by, name, sx, sy)
    if not at(map(), start[1], start[2]) then
        expect(ke2eGo(start[1], start[2]), name .. ": walked to the boulder's start (" .. where() .. ")")
    end
    expect(not flag(flagc) and not open(bx, by), name .. ": barrier shut")
    expect(ke2e2Soko(keys, name), name .. ": pushed the boulder (" .. where() .. ")")
    kretAdvance(30)
    expect(flag(flagc), name .. ": switch pressed, boulder at switch: " .. tostring(kretBoulder(sx, sy)))
    expect(open(bx, by) and open(bx, by + 1), name .. ": barrier open")
    ke2eShot("11_vr_" .. name .. "_open")
end

test(function()
    ke2eLoad(10)
    repel(); ke2eHeal()
    expect(not flag(C.FLAG_BADGE_KANTO_8_GET), "no EARTHBADGE yet")
    for _, f in ipairs({C.FLAG_BADGE_JOHTO_1_GET, C.FLAG_BADGE_JOHTO_2_GET, C.FLAG_BADGE_JOHTO_3_GET, C.FLAG_BADGE_JOHTO_4_GET,
            C.FLAG_BADGE_JOHTO_5_GET, C.FLAG_BADGE_JOHTO_6_GET, C.FLAG_BADGE_JOHTO_7_GET}) do setflag(f) end

    -- with seven of JOHTO's badges the gym is still shut
    expect(ke2eTo("Route22"), "out of the League gate (" .. where() .. ")")
    expect(objat(31, 5) == nil and var(C.VAR_KANTO_ROUTE22_LATE) == 0, "no late rival yet")
    expect(ke2eTo("ViridianCity"), "walked to Viridian (" .. where() .. ")")
    -- the guard stands on (36,11), the only tile under the door; (36,12) is a ledge
    expect(ke2eTalk(36, 11), "reached him (" .. where() .. ")")
    ke2eShot("11_01_gym_shut")
    expect(dismiss() > 0, "he speaks")
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    giveitem(C.ITEM_HM10)

    -- the gym: the spinner maze, its trainers, GIOVANNI
    expect(ke2e2Fly(KE2E2_FLY.pallet, C.MAP_PALLET_TOWN) and ke2e2Fly(KE2E2_FLY.viridian, C.MAP_VIRIDIAN_CITY),
        "left and came back (" .. where() .. ")")
    expect(ke2eTo("ViridianCity_Gym"), "into the gym (" .. where() .. ")")
    repel()
    expect(ke2eGo(17, 21), "to the start of the maze (" .. where() .. ")")
    local KEYS = "UUUUUULLLUULUUURRUUUULLLDLLUUUULLLDDDLLLLUUUL"
    local TRACE = "U:17,20 U:17,19 U:17,18 U:17,17 U:17,16 U:17,15 L:16,15 L:15,15 L:14,15 U:14,14 U:14,13 L:13,13 U:13,12 U:13,11 U:13,10 R:14,10 R:15,10 U:15,9 U:15,8 U:15,7 U:15,6 L:14,6 L:13,6 L:12,6 D:12,7 L:11,7 L:10,7 U:10,6 U:10,5 U:10,4 U:10,3 L:9,3 L:8,3 L:7,3 D:7,4 D:7,5 D:7,6 L:6,6 L:5,6 L:4,6 L:3,6 U:3,5 U:3,4 U:3,3 L:2,3"
    if not ke2eSpin(KEYS, TRACE) then
        -- A trainer who walked up stays on the path (as in FireRed) until the map is reloaded.
        -- Stand-in for walking out and back in: reload the gym at the maze's start.
        log("the maze path is blocked by a beaten trainer at " .. where() .. "; reloading the gym")
        warp(C.MAP_VIRIDIAN_CITY_GYM, 17, 21)
        expect(ke2eSpin(KEYS, TRACE), "walked the spinner maze (" .. where() .. ")")
    end
    expect(at(C.MAP_VIRIDIAN_CITY_GYM, 2, 3), "at GIOVANNI (" .. where() .. ")")
    ke2eShot("11_02_at_giovanni")
    expect(ke2eTalk(2, 2), "reached GIOVANNI (" .. where() .. ")")
    ke2eAdvance(3000)
    ke2eShot("11_02b_after_battle")
    expect(flag(C.FLAG_BADGE_KANTO_8_GET), "EARTHBADGE")
    expect(hmcount(C.ITEM_TM26) == 1 and flag(C.FLAG_KANTO_STORY_GOT_TM26), "TM26")
    expect(var(C.VAR_KANTO_ROUTE22_LATE) == 1, "the late rival is armed")
    expect(objat(2, 2) == nil, "GIOVANNI is gone")
    ke2eShot("11_03_after")
    repel()

    -- out, west, the late rival
    expect(ke2eSpin("DDDRRRRRUUURRRRRDDDDDDDL",
        "D:2,4 D:2,5 D:2,6 R:3,6 R:4,6 R:5,6 R:6,6 R:7,6 U:7,5 U:7,4 U:7,3 R:8,3 R:9,3 R:10,3 R:17,3 R:18,14 D:18,15 D:18,16 D:18,17 D:18,18 D:18,19 D:18,20 D:18,21 L:17,21"),
        "walked back out of the maze (" .. where() .. ")")
    ke2eUseWarp(17, 22)
    expect(ke2eHere() == "ViridianCity", "out of the gym (" .. where() .. ")")
    expect(keObjectAt(36, 11) == nil, "no door guard now")
    expect(ke2eTo("Route22", 35, 5), "onto Route 22 (" .. where() .. ")")
    expect(var(C.VAR_KANTO_ROUTE22_LATE) == 1, "the rival has not come yet")
    ke2eHeal()
    go(34, 5)
    step(KEY.LEFT) -- the rival's trigger
    ke2eAdvance(4000)
    expect(ke2eGo(31, 5), "on west (" .. where() .. ")")
    ke2eShot("11_04_route22")
    expect(var(C.VAR_KANTO_ROUTE22_LATE) == 2 and objat(25, 5) == nil, "the rival fought once and left (" .. var(C.VAR_KANTO_ROUTE22_LATE) .. ")")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_ROUTE22_LATE_" .. (var(C.VAR_KANTO_STARTER) == C.KANTO_STARTER_SQUIRTLE and "BULBASAUR" or var(C.VAR_KANTO_STARTER) == C.KANTO_STARTER_BULBASAUR and "CHARMANDER" or "SQUIRTLE")))), "beat the late team (player starter " .. var(C.VAR_KANTO_STARTER) .. ")")

    -- Route 23's guards recognise all eight badges
    ke2eHeal(); repel()
    expect(ke2eTo("Route23"), "into Route 23 (" .. where() .. ")")
    for _, p in ipairs({{13, 150}, {7, 141}, {12, 124}, {14, 113}, {8, 95}, {13, 65}, {4, 37}, {5, 30}}) do
        repel()
        expect(ke2eGo(p[1], p[2]), "Route 23: walked to " .. p[1] .. "," .. p[2] .. " (" .. where() .. ")")
        ke2eAdvance(600)
        if p[1] == 13 and p[2] == 65 then
            -- the cliff up to the Victory Road side is climbed with ROCK CLIMB (route.md)
            face(KEY.UP); interact(); wait(170); press(KEY.A, 1, 10)
            for _ = 1, 30 do hold(KEY.B, 4); wait(16); if hascontrol() then break end end
            wait(20)
            expect(at(C.MAP_ROUTE23, 13, 61), "climbed the cliff (" .. where() .. ")")
        end
    end
    ke2eShot("11_05_route23")
    expect(var(C.VAR_KANTO_ROUTE23) == 8, "every badge recognised (" .. var(C.VAR_KANTO_ROUTE23) .. ")")

    -- Victory Road, every boulder pushed
    expect(ke2eTo("Kanto_VictoryRoad_1F"), "into Victory Road (" .. where() .. ")")
    keBeatKantoTrainers()
    solve({11, 20}, "ULLLLLUURDDLDRRRRRRRRRDRRUUUULURRRRRRRRRRRRRDRRUUULLUURRURRD", C.FLAG_KANTO_STORY_VR_SWITCH_1F, 12, 14, "1f", 20, 16)
    repel()
    expect(ke2e2Walk(4, 3), "1F: past the open barrier to the ladder (" .. where() .. ")")
    for try = 1, 6 do
        if at(C.MAP_VICTORY_ROAD_2F) then break end
        if not ke2eControl() then ke2eAdvance(800) end
        ke2eGo(4, 3)
        step(KEY.UP)
        if not ke2eControl() then ke2eAdvance(800) end
        pushwarp(KEY.LEFT, 120)
        log("ladder try " .. try .. " " .. where() .. " obj " .. tostring(objat(3, 2)) .. "/" .. tostring(objat(4, 2)))
    end
    expect(at(C.MAP_VICTORY_ROAD_2F), "up to 2F (" .. where() .. ")")
    solve({1, 9}, "DRDDDDRDDRRRDDRDLLLULLDDRDLLL", C.FLAG_KANTO_STORY_VR_SWITCH_2F_A, 13, 10, "2f_a", 2, 19)
    repel()
    ke2eUseWarp(34, 9)
    expect(at(C.MAP_VICTORY_ROAD_3F), "up to 3F (" .. where() .. ")")
    solve({34, 9}, "UUULLUUUURULLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLULLDDRDLLLLLLLLLLULDDDDDDLDR",
        C.FLAG_KANTO_STORY_VR_SWITCH_3F, 12, 12, "3f", 7, 7)
    -- across 3F, the switch's barrier now open
    expect(ke2e2Walk(32, 18), "walked to the hole's boulder (" .. where() .. ")")
    expect(at(C.MAP_VICTORY_ROAD_3F, 32, 18), "there (" .. where() .. ")")
    expect(kretBoulder(33, 18), "the boulder is by the hole")
    expect(ke2e2Soko("R", "hole"), "pushed it in")
    wait(60)
    expect(flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_3F_BOULDER) and not flag(C.FLAG_KANTO_HIDE_VICTORY_ROAD_2F_BOULDER),
        "gone on 3F, revealed on 2F")
    repel()
    ke2eUseWarp(34, 18)
    expect(at(C.MAP_VICTORY_ROAD_2F), "down to 2F by the fallen boulder (" .. where() .. ")")
    solve({34, 19}, "LLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLLL", C.FLAG_KANTO_STORY_VR_SWITCH_2F_B, 33, 16, "2f_b", 14, 19)
    repel(); ke2eHeal()
    -- back up to 3F, across, and down to the eastern part of 2F where the exit is
    ke2e2Walk(36, 17)
    if not at(C.MAP_VICTORY_ROAD_3F) then ke2eUseWarp(36, 17) end
    expect(at(C.MAP_VICTORY_ROAD_3F), "up to 3F again (" .. where() .. ")")
    ke2e2Walk(37, 10)
    if not at(C.MAP_VICTORY_ROAD_2F) then ke2eUseWarp(37, 10) end
    expect(at(C.MAP_VICTORY_ROAD_2F), "down to 2F's east side (" .. where() .. ")")
    ke2e2Walk(48, 12)
    if not at(C.MAP_ROUTE23) then ke2eUseWarp(48, 12) end
    expect(at(C.MAP_ROUTE23), "out of Victory Road (" .. where() .. ")")
    expect(ke2eTo("IndigoPlateau_Exterior"), "up to the Plateau (" .. where() .. ")")
    ke2eShot("11_06_indigo")
    ke2eSave(11)
end)
