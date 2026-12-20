-- The Kanto rival is named by the player: the name defaults to BLUE, the naming screen
-- changes it, and battles show it. Look at the screenshots: the challenge line should read
-- "RIVAL BLUE" in the first battle and "RIVAL AAB" in the second.
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    warp(C.MAP_ROUTE1, 12, 7)
    repel()
    local id = ktrId("TRAINER_KANTO_RIVAL_OAKS_LAB_SQUIRTLE")

    expect(ktrStartBattle(id), "the rival battle starts with the default name")
    wait(280); shot("kanto_rival_name_1_default")
    expect(ktrWinBattle(300), "won and back in control (" .. where() .. ")")

    krvOpenNamingScreen()
    shot("kanto_rival_name_2_screen")
    press(KEY.A, 2, 20)          -- A A
    hold(KEY.RIGHT, 4); wait(20)
    press(KEY.A, 1, 20)          -- B
    shot("kanto_rival_name_3_typed")
    hold(KEY.START, 4); wait(20) -- cursor to OK
    hold(KEY.A, 4); wait(200)
    expect(at(C.MAP_ROUTE1), "back on the map after naming (" .. where() .. ")")
    dismiss()

    clearflag(ktrFlag(id))
    expect(ktrStartBattle(id), "the rival battle starts again")
    wait(280); shot("kanto_rival_name_4_named")
    expect(ktrWinBattle(300), "won and back in control (" .. where() .. ")")
end)
