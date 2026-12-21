-- Viridian Gym is locked until Johto's eighth badge: a guard stands on the only tile in
-- front of its door. Once the badge is set he is gone, the door works, and the leader
-- gives the EARTHBADGE.
test(function()
    newgame()
    keBeatKantoTrainers() -- FireRed's gym trainers would stop the walk to the leader
    -- Row 12 below the door is a ledge, so the door row is reached from the side.
    warp(C.MAP_VIRIDIAN_CITY, 34, 11)
    walk(KEY.RIGHT, 3)
    expect(at(C.MAP_VIRIDIAN_CITY, 35, 11), "the guard at (36,11) stops the player beside him (" .. where() .. ")")
    interact()
    shot("kanto_viridian_gym_guard")
    expect(dismiss() > 0, "the guard says the gym is closed")
    -- The door cannot be reached any other way.
    for _, xy in ipairs({{35, 11}, {37, 11}}) do
        warp(C.MAP_VIRIDIAN_CITY, xy[1], xy[2])
        face(xy[1] < 36 and KEY.RIGHT or KEY.LEFT)
        step(xy[1] < 36 and KEY.RIGHT or KEY.LEFT)
        step(KEY.UP)
        expect(map() == C.MAP_VIRIDIAN_CITY, "the door is not reached from (" .. xy[1] .. "," .. xy[2] .. ") (" .. where() .. ")")
    end

    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_VIRIDIAN_CITY, 34, 11)
    walk(KEY.RIGHT, 2)
    shot("kanto_viridian_gym_guard_gone")
    expect(at(C.MAP_VIRIDIAN_CITY, 36, 11), "with the badge the guard is gone (" .. where() .. ")")
    expect(pushwarp(KEY.UP) and at(C.MAP_VIRIDIAN_CITY_GYM) and hascontrol(), "and the door leads into the gym (" .. where() .. ")")
    shot("kanto_viridian_gym_inside")
    -- The gym has FireRed's spinner floors: play the route from tools/ditto/check_kanto_spinners.py.
    warp(C.MAP_VIRIDIAN_CITY_GYM, 17, 21)
    kspinRoute("UUUUUULLLUULUUURRUUUULLLDLLUUUULLLDDDLLLLUUUL")
    expect(at(C.MAP_VIRIDIAN_CITY_GYM, 2, 3), "played the spinner route to below the leader (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("kanto_viridian_gym_leader")
    expect(dismiss() > 0 and flag(C.FLAG_BADGE_KANTO_8_GET), "the leader gives the EARTHBADGE")
    interact()
    expect(dismiss() > 0, "and speaks again")
    kspinRoute("DDDRRRRRUUURRRRRDDDDDDDL") -- back through the spinners to the tile above the exit (route from the tool)
    expect(at(C.MAP_VIRIDIAN_CITY_GYM, 17, 21), "played the spinner route back to the exit (" .. where() .. ")")
    expect(go(17, 22) or at(C.MAP_VIRIDIAN_CITY), "walked to the exit")
    if map() == C.MAP_VIRIDIAN_CITY_GYM then pushwarp(KEY.DOWN) end
    expect(at(C.MAP_VIRIDIAN_CITY, 36, 11) and hascontrol(), "and out again (" .. where() .. ")")
end)
