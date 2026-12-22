-- Gate check: Trainer Tower's elevator is a way through, not a trap (it used to warp to itself). Walk in from the
-- lobby and out again; ride from the roof down to the lobby on the panel.
local function walkIn(map, x, y)
    warp(map, x, y)
    pushwarp(KEY.UP, 90)
    wait(90)
    expect(at(C.MAP_TRAINER_TOWER_ELEVATOR), "walked in (" .. where() .. ")")
end

local function walkOut()
    for _ = 1, 5 do walk(KEY.DOWN, 1); wait(30) end
    for _ = 1, 3 do walk(KEY.LEFT, 1); wait(30) end
    walk(KEY.RIGHT, 1); wait(30)
    pushwarp(KEY.DOWN, 90); wait(120)
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100)
    walkIn(C.MAP_TRAINER_TOWER_LOBBY, 17, 9)
    shot("kgat_tower_elevator_in")
    walkOut()
    expect(at(C.MAP_TRAINER_TOWER_LOBBY), "back in the lobby (" .. where() .. ")")
    shot("kgat_tower_elevator_out")

    walkIn(C.MAP_TRAINER_TOWER_ROOF, 13, 6)
    walkOut()
    expect(at(C.MAP_TRAINER_TOWER_ROOF), "back on the roof (" .. where() .. ")")

    walkIn(C.MAP_TRAINER_TOWER_ROOF, 13, 6)
    goany(0, 3)
    face(KEY.UP); interact(); wait(120)
    shot("kgat_tower_elevator_panel")
    press(KEY.A, 8); wait(400); dismiss()
    goany(2, 5)
    pushwarp(KEY.DOWN, 90); wait(120)
    expect(at(C.MAP_TRAINER_TOWER_LOBBY), "rode down to the lobby (" .. where() .. ")")
    shot("kgat_tower_elevator_rode")
end)
