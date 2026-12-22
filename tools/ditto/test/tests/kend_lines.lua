-- Lines reworded for this game, read on screen; and beaten() sets the second-range flag.
local function say(mapConst, x, y, nx, ny, name, pages)
    warp(mapConst, x, y)
    expect(talkto(nx, ny), "talking: " .. name)
    for i = 1, pages do wait(170); shot("kend_" .. name .. "_" .. i); hold(KEY.A, 4) end
    dismiss(300)
end

test(function()
    newgame()
    kjtBeatAll()
    say(C.MAP_ROUTE114_FOSSIL_MANIACS_HOUSE, 3, 3, 3, 2, "fossil", 4)
    expect(flag(C.FLAG_RECEIVED_TM_DIG), "the brother gave his TM")
    say(C.MAP_ROUTE114_FOSSIL_MANIACS_HOUSE, 3, 3, 3, 2, "fossil_after", 1)
    say(C.MAP_GOLDENROD_DEPT_STORE_2F, 9, 7, 9, 6, "numbers", 2)
    say(C.MAP_CERULEAN_CITY_HOUSE2, 1, 3, 1, 2, "robbed", 3)
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_DRAGON_SHRINE, 5, 2)
    expect(talkto(5, 1), "the elder still answers")
    wait(170); shot("kend_elder"); dismiss(300)
    beaten("TRAINER_KANTO_TEAM_ROCKET_GRUNT_5")
    expect(flag(0x960 + C.TRAINER_KANTO_TEAM_ROCKET_GRUNT_5 - 864), "beaten() set the second-range flag")
end)
