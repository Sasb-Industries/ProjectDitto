-- Gate check: Trainer Tower's elevator. Its only warp leads to itself and its floor menu is a placeholder, so a
-- player who walks in from the lobby cannot leave (check_kanto_gates.py --trapped, set TrainerTower_Elevator).
-- When the elevator is scripted, this test should fail: change it to walk out again.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100)
    warp(C.MAP_TRAINER_TOWER_LOBBY, 17, 9)
    pushwarp(KEY.UP, 90)
    wait(60)
    expect(at(C.MAP_TRAINER_TOWER_ELEVATOR), "walked in from the lobby (" .. where() .. ")")
    shot("kgat_tower_elevator_in")
    for _ = 1, 2 do
        for _, d in ipairs({KEY.DOWN, KEY.LEFT, KEY.DOWN, KEY.RIGHT, KEY.DOWN, KEY.UP, KEY.DOWN}) do
            walk(d, 3); wait(60); dismiss()
        end
        pushwarp(KEY.DOWN, 90); wait(90)
    end
    expect(at(C.MAP_TRAINER_TOWER_ELEVATOR), "still inside after trying every way out (" .. where() .. ")")
    -- the panel is a sign: it only asks which floor
    warp(C.MAP_TRAINER_TOWER_ELEVATOR, 0, 3)
    face(KEY.UP); interact(); wait(120)
    shot("kgat_tower_elevator_panel")
    dismiss(); wait(60)
    expect(at(C.MAP_TRAINER_TOWER_ELEVATOR), "the panel leads nowhere (" .. where() .. ")")
end)
