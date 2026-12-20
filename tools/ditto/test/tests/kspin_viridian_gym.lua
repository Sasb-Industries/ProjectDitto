-- Viridian Gym solved the FireRed way: from the door to the tile below Giovanni, with the key
-- presses and stops from tools/ditto/check_kanto_spinners.py --route, then talk to him.
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    warp(C.MAP_VIRIDIAN_CITY_GYM, 17, 21)
    expect(kspinRoute("UUUUUULLLUULUUURRUUUULLLDLLUUUULLLDDDLLLLUUUL",
        "U:17,20 U:17,19 U:17,18 U:17,17 U:17,16 U:17,15 L:16,15 L:15,15 L:14,15 U:14,14 U:14,13 L:13,13 U:13,12 U:13,11 U:13,10 R:14,10 R:15,10 U:15,9 U:15,8 U:15,7 U:15,6 L:14,6 L:13,6 L:12,6 D:12,7 L:11,7 L:10,7 U:10,6 U:10,5 U:10,4 U:10,3 L:9,3 L:8,3 L:7,3 D:7,4 D:7,5 D:7,6 L:6,6 L:5,6 L:4,6 L:3,6 U:3,5 U:3,4 U:3,3 L:2,3", "Gym"),
        "Gym: followed the route (" .. where() .. ")")
    expect(at(C.MAP_VIRIDIAN_CITY_GYM, 2, 3), "Gym: below the leader (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("kspin_viridian_gym_leader")
    expect(dismiss() > 0, "the leader talks")
end)
