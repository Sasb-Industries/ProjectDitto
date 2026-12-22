-- An ordinary leader battle still plays to the end, with the enemy team as generated.
test(function()
    newgame()
    givemon(C.SPECIES_SWAMPERT, 60, C.MOVE_SURF)
    ktrSetBattleStyle()
    expect(ktrStartBattle(C.TRAINER_ROXANNE_1), "the battle starts")
    expect(ktrWinBattle(300), "and is won, back on the map")
    shot("kbai_normal")
end)
