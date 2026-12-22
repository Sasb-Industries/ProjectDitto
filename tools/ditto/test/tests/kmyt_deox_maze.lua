-- The maze of currents: shut until the signal; then ridden from Seven Island's sea to Birth Island,
-- whose sailor takes the player back.
local ROUTE = "RRUUUUUUURRRRRRRRDDDDRRRRDDDDLDDLLDDRRRDDDRRRRUUUUUUURRRR"
local K = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_LAPRAS, 80, C.MOVE_SURF)
    repel()
    warp(C.MAP_SEVEN_ISLAND_TRAINER_TOWER, 118, 18)
    expect(surfing(), "surfing east of the tower")
    shot("kmyt_maze_door")
    kmytRide(KEY.RIGHT); kmytRide(KEY.RIGHT)
    expect(at(C.MAP_SEVEN_ISLAND_BIRTH_SEA, 0, 18), "into the maze's mouth (" .. where() .. ")")
    emu:setKeys(KEY.RIGHT); wait(30); emu:setKeys(0); wait(90)
    shot("kmyt_maze_swell")
    expect(keMessage():find("swell", 1, true), "the swell")
    dismiss(); wait(60)
    expect(at(C.MAP_SEVEN_ISLAND_BIRTH_SEA, 0, 18), "pushed back (" .. where() .. ")")

    setflag(C.FLAG_DITTO_DEOXYS_SIGNAL)
    local i = 0
    for c in ROUTE:sub(1):gmatch(".") do
        kmytRide(K[c]); i = i + 1
        if i == 12 then shot("kmyt_maze_middle") end
        if not (map() == C.MAP_SEVEN_ISLAND_BIRTH_SEA) then break end
        local x = pos()
        if x >= 38 then break end
    end
    for _ = 1, 20 do
        if map() == C.MAP_KANTO_BIRTH_ISLAND_EXTERIOR then break end
        if keMessage():find("lonely", 1, true) then shot("kmyt_maze_ashore") end
        hold(KEY.A, 4); wait(60)
    end
    wait(100)
    expect(at(C.MAP_KANTO_BIRTH_ISLAND_EXTERIOR, 15, 23), "ashore on Birth Island (" .. where() .. ")")
    expect(not surfing(), "on foot")
    shot("kmyt_birth_dock")

    step(KEY.DOWN); step(KEY.DOWN); wait(150)
    expect(map() == C.MAP_KANTO_BIRTH_ISLAND_HARBOR, "into the harbor (" .. where() .. ")")
    expect(go(8, 5), "to the sailor")
    face(KEY.DOWN); interact(); wait(200)
    shot("kmyt_birth_sailor")
    hold(KEY.A, 4)
    for _ = 1, 20 do
        wait(60)
        if map() == C.MAP_SEVEN_ISLAND_HARBOR and hascontrol() then break end
    end
    expect(map() == C.MAP_SEVEN_ISLAND_HARBOR, "back at Seven Island (" .. where() .. ")")
end)
