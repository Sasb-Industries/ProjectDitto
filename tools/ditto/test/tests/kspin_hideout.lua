-- Rocket Hideout B2F and B3F solved the FireRed way: the key presses and the stop after each
-- one come from tools/ditto/check_kanto_spinners.py --route. B2F: from the arrival tile
-- beside the stairs up from B1F to the stairs down to B3F; B3F: from its arrival tile to the
-- stairs down to B4F.
test(function()
    newgame()
    keBeatKantoTrainers()
    repel()
    warp(C.MAP_ROCKET_HIDEOUT_B2F, 27, 2)
    expect(kspinRoute("DDDDLLULLULLULU",
        "D:27,3 D:27,4 D:27,5 D:27,6 L:26,6 L:25,6 U:25,5 L:24,5 L:23,5 U:23,4 L:22,4 L:21,4 U:21,3 L:20,3 U:20,2", "B2F"),
        "B2F: followed the route (" .. where() .. ")")
    expect(at(C.MAP_ROCKET_HIDEOUT_B2F, 20, 2), "B2F: beside the stairs (" .. where() .. ")")
    pushwarp(KEY.RIGHT)
    expect(at(C.MAP_ROCKET_HIDEOUT_B3F), "B2F: down to B3F (" .. where() .. ")")
    shot("kspin_hideout_b3f_arrival")

    warp(C.MAP_ROCKET_HIDEOUT_B3F, 18, 3)
    expect(kspinRoute("DLLLLLLDDDLLLLLLDLDLDDLLDDDLLLDDRRLLDDDDDRRRRRUUUUURRRRRURU",
        "D:18,4 L:17,4 L:16,4 L:15,4 L:14,4 L:13,4 L:12,4 D:12,5 D:12,6 D:12,7 L:11,7 L:10,7 L:9,7 L:8,7 L:7,7 L:6,7 D:6,8 L:5,8 D:5,9 L:2,9 D:2,10 D:6,11 L:5,11 L:4,11 D:4,12 D:4,13 D:4,14 L:3,14 L:2,14 L:1,14 D:1,15 D:1,16 R:2,16 R:7,20 L:6,20 L:5,20 D:5,21 D:5,22 D:5,23 D:5,24 D:5,25 R:6,25 R:7,25 R:8,25 R:9,25 R:10,25 U:10,24 U:10,23 U:10,22 U:10,21 U:10,20 R:11,20 R:12,20 R:13,20 R:14,20 R:15,20 U:15,19 R:16,19 U:16,18", "B3F"),
        "B3F: followed the route (" .. where() .. ")")
    shot("kspin_hideout_b3f_end")
    expect(at(C.MAP_ROCKET_HIDEOUT_B3F, 16, 18), "B3F: beside the stairs (" .. where() .. ")")
    pushwarp(KEY.LEFT)
    expect(at(C.MAP_ROCKET_HIDEOUT_B4F), "B3F: down to B4F (" .. where() .. ")")
    shot("kspin_hideout_b4f_arrival")
end)
