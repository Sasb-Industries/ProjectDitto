-- Hoenn end to end, part 1: a real new game from the title screen (no test hook skips the intro):
-- naming, the truck, the house, the clock, the TV, the rival's house, Birch's rescue, the lab,
-- the rival on Route 103, the Pokedex, the running shoes, Petalburg.
MAX_FRAMES = 60 * 60 * 120

test(function()
    local n = 0
    while not ka1InNaming() do
        hold(KEY.A, 4); wait(20); hold(KEY.START, 4); wait(20)
        n = n + 1
        if n % 20 == 0 then he2eShot("1_intro_" .. n) end
        if n > 300 then error("never reached the naming screen") end
    end
    log("naming after " .. n)
    wait(60); he2eShot("1_00_naming")
    press(KEY.A, 1, 20); hold(KEY.START, 4); wait(20); hold(KEY.A, 4); wait(200)
    he2eShot("1_01_after_name")
    for i = 1, 60 do
        if overworld() and hascontrol() then break end
        hold(KEY.A, 4); wait(30)
        if i % 10 == 0 then he2eShot("1_truck_" .. i) end
    end
    expect(overworld(), "in the overworld")
    log(where()); he2eShot("1_02_truck")
    expect(map() == C.MAP_INSIDE_OF_TRUCK, "inside the truck")

    -- out of the truck: Mom takes the player in
    walk(KEY.RIGHT, 3); ke2eAdvance()
    log(where()); he2eShot("1_03_house")
    expect(map() == C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_1F, "in the player's house")
    -- upstairs to set the clock
    expect(ke2eTo("LittlerootTown_BrendansHouse_2F"), "went upstairs (" .. where() .. ")")
    ke2eAdvance(); log(where())
    ke2eGo(5, 2); face(KEY.UP); interact(); he2eShot("1_04_clock_a")
    hold(KEY.A, 4); wait(150); he2eShot("1_04_clock_b")
    hold(KEY.A, 4); wait(60); he2eShot("1_04_clock_c")
    hold(KEY.A, 4); wait(150) -- CONFIRM, then the yes/no box (it starts on NO)
    hold(KEY.UP, 4); wait(20); hold(KEY.A, 4); wait(250)
    he2eShot("1_04_clock_d")
    ke2eAdvance(200); log(where()); he2eShot("1_05_after_clock")
    expect(flag(C.FLAG_SET_WALL_CLOCK), "the clock is set")
    -- downstairs: Mom and the TV report about Dad's gym
    expect(ke2eTo("LittlerootTown_BrendansHouse_1F"), "downstairs (" .. where() .. ")")
    ke2eAdvance(400); log(where()); he2eShot("1_06_tv")
    expect(var(C.VAR_LITTLEROOT_INTRO_STATE) == 7, "told to meet the rival (" .. var(C.VAR_LITTLEROOT_INTRO_STATE) .. ")")
    -- the rival's house: meet the mom, go upstairs, meet the rival
    expect(ke2eTo("LittlerootTown_MaysHouse_1F"), "into the rival's house (" .. where() .. ")")
    ke2eAdvance(400)
    expect(ke2eTo("LittlerootTown_MaysHouse_2F"), "upstairs (" .. where() .. ")")
    ke2eAdvance(200)
    ke2eTalk(5, 4); ke2eAdvance(600)
    he2eShot("1_07_rival")
    log(where() .. " rivalstate " .. var(C.VAR_LITTLEROOT_RIVAL_STATE) .. " town " .. var(C.VAR_LITTLEROOT_TOWN_STATE) .. " r101 " .. var(C.VAR_ROUTE101_STATE))
    expect(var(C.VAR_LITTLEROOT_RIVAL_STATE) == 3, "met the rival")
    -- out to Route 101, where Birch is chased
    expect(ke2eTo("LittlerootTown"), "back outside (" .. where() .. ")")
    he2eShot("1_08_littleroot")
    ke2eTo("Route101", 10, 18)
    ke2eAdvance(400); he2eShot("1_09_birch")
    log(where() .. " r101 " .. var(C.VAR_ROUTE101_STATE))
    expect(map() == C.MAP_ROUTE101, "on Route 101")
    ke2eGo(7, 15); face(KEY.UP); interact(); wait(120); he2eShot("1_10_bag")
    hold(KEY.LEFT, 4); wait(20); hold(KEY.RIGHT, 4); wait(20)
    he2eShot("1_11_choose")
    he2eRun()
    log(where() .. " party " .. he2eParty())
    he2eShot("1_12_lab")
    expect(ka1PartyCount() == 1, "one Pokemon after the rescue")
    expect(map() == C.MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, "taken to the lab")
    expect(flag(C.FLAG_RESCUED_BIRCH), "Birch rescued")
    ktrSetBattleStyle()
    cmd(16, 0, 14) -- test aid: the lead at Lv 14 (under the cap) so fights are not a coin toss
    repel()
    log(where() .. " party " .. he2eParty() .. " r103 " .. tostring(flag(C.FLAG_HIDE_ROUTE_103_RIVAL)))
    -- the rival on Route 103
    expect(ke2eTo("Route103", 10, 8), "up Route 101 to Route 103 (" .. where() .. ")")
    ke2eTalk(10, 3); he2eRun()
    he2eShot("1_13_rival103")
    expect(flag(C.FLAG_DEFEATED_RIVAL_ROUTE103), "beat the rival on Route 103")
    -- back to the lab: the Pokedex and Poke Balls
    expect(ke2eTo("LittlerootTown_ProfessorBirchsLab", 6, 8), "back to the lab (" .. where() .. ")")
    he2eRun()
    he2eShot("1_14_dex")
    expect(flag(C.FLAG_SYS_POKEDEX_GET), "got the Pokedex")
    expect(flag(C.FLAG_ADVENTURE_STARTED), "adventure started")
    expect(ka1BagCount(C.ITEM_POKE_BALL) >= 5, "POKe BALLS (" .. ka1BagCount(C.ITEM_POKE_BALL) .. ")")
    -- out of the lab: Mom gives the running shoes on the way north
    expect(ke2eTo("LittlerootTown"), "outside (" .. where() .. ")")
    ke2eTo("Route101", 10, 17); he2eRun()
    expect(flag(C.FLAG_SYS_B_DASH), "got the running shoes")
    expect(ke2eTo("PetalburgCity", 12, 15), "to Petalburg (" .. where() .. ")")
    he2eRun(); he2eShot("1_15_petalburg")
    expect(ke2eTo("PetalburgCity_Gym", 4, 109), "into Petalburg Gym (" .. where() .. ")")
    ke2eTalk(4, 107); he2eRun(1500)
    expect(var(C.VAR_PETALBURG_GYM_STATE) == 2, "Norman, Wally's catch and back (" .. var(C.VAR_PETALBURG_GYM_STATE) .. ")")
    expect(map() == C.MAP_PETALBURG_CITY_GYM, "back in the gym")
    he2eShot("1_16_gym")
    he2eState("end of part 1")
    he2eSave(1)
end)
