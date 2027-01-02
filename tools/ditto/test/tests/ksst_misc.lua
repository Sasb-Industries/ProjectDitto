-- Turning Bill down and sailing from the Center, a blackout on an island, the Ember Spa gift and the
-- Dunsparce prospector.
test(function()
    ksstStart(7)
    warp(C.MAP_CINNABAR_ISLAND, 20, 5)
    wait(100)
    -- BILL's news and HM07 come first; B moves the text on and answers NO to the holiday
    for i = 1, 150 do
        if i > 10 and hascontrol() then break end
        hold(KEY.B, 4); wait(30)
    end
    wait(100)
    expect(ksstSevii() == 1 and hascontrol(), "turned Bill down (" .. ksstSevii() .. ")")
    expect(enterdoor(C.MAP_CINNABAR_ISLAND, 14, 11, C.MAP_CINNABAR_ISLAND_POKEMON_CENTER_1F), "into the Center")
    expect(objat(11, 5) ~= nil, "Bill waits there")
    shot("ksst_center_bill")
    expect(talkto(11, 5), "reached Bill")
    dismiss()
    expect(ksstSevii() == 1, "NO again keeps him waiting")
    interact()
    ksstRun("center_sail", 4)
    expect(at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F) and ksstSevii() == 4, "sailed from the Center (" .. where() .. ")")

    -- A blackout on Two Island returns to One Island's Center, and the ferry still sails
    warp(C.MAP_TWO_ISLAND_HARBOR, 8, 5)
    clearparty()
    givemon(C.SPECIES_MAGIKARP, 2, C.MOVE_SPLASH)
    emu:write16(sym("gPlayerParty") + 0x56, 1)
    ktrStartBattle(ktrId("TRAINER_KANTO_CUE_BALL_PAXTON"))
    for _ = 1, 300 do
        if at(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F) and hascontrol() then break end
        hold(KEY.A, 4); wait(30)
    end
    ksstRun("blackout", 5)
    expect(at(C.MAP_ONE_ISLAND, 14, 6), "woke outside One Island's Center (" .. where() .. ")")
    shot("ksst_blackout")
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY), "the ferry home still sails (" .. where() .. ")")

    -- Ember Spa
    warp(C.MAP_ONE_ISLAND_KINDLE_ROAD_EMBER_SPA, 10, 6)
    face(KEY.UP); interact()
    ksstRun("spa_gift", 3)
    expect(keBagCount(C.ITEM_HARD_STONE) == 1, "Hard Stone")
    interact(); ksstRun("spa_gift2", 3)
    expect(keBagCount(C.ITEM_HARD_STONE) == 1, "only once")
    emu:write16(sym("gPlayerParty") + 0x56, 1)
    warp(C.MAP_ONE_ISLAND_KINDLE_ROAD_EMBER_SPA, 13, 14)
    step(KEY.UP)
    ksstRun("spa_heal", 1)
    expect(emu:read16(sym("gPlayerParty") + 0x56) == emu:read16(sym("gPlayerParty") + 0x58), "the spring heals")

    warp(C.MAP_THREE_ISLAND_DUNSPARCE_TUNNEL, 23, 3)
    face(KEY.UP); interact()
    ksstRun("nugget", 3)
    expect(keBagCount(C.ITEM_NUGGET) == 1, "Nugget")
end)
