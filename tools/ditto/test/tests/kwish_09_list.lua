-- The STAR CHART, used from the bag, lists the seven wishes with what is granted.
test(function()
    kwishReady()
    setflag(C.FLAG_JOHTO_WISH_DONE_LETTER)
    setflag(C.FLAG_JOHTO_WISH_DONE_SKIES)
    warp(C.MAP_RUSTBORO_CITY, 26, 41)
    kitmOpenBag(true)
    kitmGoPocket(4)
    shot("kwish_list_bag")
    hold(KEY.A, 4); wait(60)
    hold(KEY.A, 4); wait(200)
    shot("kwish_list_open")
    for _ = 1, 8 do if menuopen() then break end; hold(KEY.A, 4); wait(100) end
    wait(60)
    shot("kwish_list_menu")
    hold(KEY.DOWN, 4); wait(30)
    hold(KEY.A, 4); wait(150)
    shot("kwish_list_hint2")
    for _ = 1, 4 do hold(KEY.A, 4); wait(150) end
    shot("kwish_list_status")
    for _ = 1, 6 do hold(KEY.A, 4); wait(100) end
    for _ = 1, 3 do hold(KEY.B, 4); wait(100) end
    for _ = 1, 20 do if hascontrol() then break end; hold(KEY.B, 4); wait(60) end
    expect(hascontrol(), "the chart closes")
end)
