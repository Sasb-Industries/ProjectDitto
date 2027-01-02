-- The road to Mt. Silver: the real Hall of Fame and credits open the League gate's Route 28
-- guard; then Route 28 and its house (PP MAX), the Silver Cave Pokemon Center (heal, respawn)
-- and the cave, walked with real inputs.
test(function()
    ke2eActive = true
    newgame()
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_DRAGON_CLAW, C.MOVE_FLY, C.MOVE_FLASH, C.MOVE_SURF)
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_STRENGTH, C.MOVE_CUT)
    for _, f in ipairs({C.FLAG_SYS_POKEMON_GET, C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET,
            C.FLAG_BADGE05_GET, C.FLAG_BADGE06_GET, C.FLAG_DITTO_JOHTO_GATE_OPEN}) do setflag(f) end
    giveitem(C.ITEM_HM03)
    giveitem(C.ITEM_HM01)
    giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM07)
    repel()
    expect(not flag(C.FLAG_SYS_GAME_CLEAR), "not champion yet")
    expect(kredHallOfFame(), "Hall of Fame, credits and Continue wake the player at home (" .. where() .. ")")
    expect(flag(C.FLAG_SYS_GAME_CLEAR), "the game is cleared after the credits")
    expect(not flag(C.FLAG_JOHTO_HIDE_RED_IN_MT_SILVER), "the Hall of Fame puts Red on Mt. Silver")
    repel()

    -- The League gate: the Mt. Silver guard is gone and Route 28's door is open.
    warp(C.MAP_VICTORY_ROAD_GATE, 6, 5)
    kredShot("gate")
    expect(ke2eTo("Route28", 31, 6), "walked through the gate to Route 28 (" .. where() .. ")")
    kredShot("route28")

    -- Mt. Silver's foot and its Pokemon Center: hurt the lead, heal.
    -- West across Route 28: surf the pond, then walk out by the west edge.
    expect(go(24, 9), "to the pond (" .. where() .. ")")
    face(KEY.LEFT); interact(); ke2eRead(); wait(60)
    expect(surfing(), "surfing (" .. where() .. ")")
    walk(KEY.LEFT, 6)
    expect(not surfing(), "ashore (" .. where() .. ")")
    expect(go(0, 13), "to the west edge (" .. where() .. ")")
    step(KEY.LEFT); wait(60)
    expect(map() == C.MAP_SILVER_CAVE_OUTSIDE, "at Mt. Silver (" .. where() .. ")")
    kredShot("outside")
    expect(ke2eTo("SilverCavePokecenter1F", 3, 4), "into the Pokemon Center (" .. where() .. ")")
    local hp = sym("gPlayerParty") + 86
    emu:write16(hp, 1)
    expect(go(3, 3), "at the counter")
    face(KEY.UP); interact()
    ke2eRead()
    expect(emu:read16(hp) == emu:read16(hp + 2), "healed")
    kredShot("center")

    -- The celebrity's house: a PP MAX once. As in Crystal it is reached from Mt. Silver's side:
    -- two cut trees, then back onto Route 28 by its south-west.
    for _, t in ipairs({{31, 24}, {34, 23}}) do
        expect(ke2eTo("SilverCaveOutside") and ke2eTalk(t[1], t[2]), "at the cut tree (" .. where() .. ")")
        ke2eRead()
    end
    expect(ke2eTo("Route28", 7, 4), "back onto Route 28, to the house (" .. where() .. ")")
    expect(ke2eTo("Route28SteelWingHouse"), "into the house (" .. where() .. ")")
    expect(ke2eTalk(2, 3), "talked to the celebrity (" .. where() .. ")")
    kredShot("celebrity")
    ke2eRead()
    expect(flag(C.FLAG_JOHTO_LEFTOVER_GOT_STEEL_WING), "got the gift")
    expect(ke2eTalk(2, 3), "talked again")
    kredShot("celebrity_again")
    ke2eRead()

    -- Into the cave: dark until Flash.
    expect(ke2eTo("SilverCaveRoom1", 9, 31), "into the cave (" .. where() .. ")")
    wait(60)
    kredShot("room1_dark")
    expect(ke2eTo("SilverCaveRoom1") and ke2eTalk(7, 18), "at an item ball (" .. where() .. ")")
    ke2eRead()
    expect(flag(C.FLAG_JOHTO_ITEM_SILVER_CAVE_ROOM_1_ULTRA_BALL), "picked it up")
    expect(ke2eTo("SilverCaveRoom3", 9, 16), "through Rooms 1 and 2 to Red's chamber (" .. where() .. ")")
    kredShot("room3")
end)
