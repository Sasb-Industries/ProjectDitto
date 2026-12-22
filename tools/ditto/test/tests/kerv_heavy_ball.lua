-- A HEAVY BALL takes 20 off a light Pokemon's catch rate. On a legendary (catch rate 3) that left
-- catch odds of 0, which the shake formula divides by: the ball always caught. The odds are now at
-- least 1, so a MEWTWO at 1 HP and asleep breaks out (it is caught about 1 time in 100).
test(function()
    newgame()
    givemon(C.SPECIES_PIKACHU, 100)
    giveitem(C.ITEM_HEAVY_BALL)
    kitmThrowBall("kerv_heavy", C.SPECIES_MEWTWO, 70, false)
    wait(120)
    local outcome = emu:read8(sym("gBattleOutcome"))
    expect(outcome ~= 7, "MEWTWO broke out of the HEAVY BALL (battle outcome " .. outcome .. ")")
    shot("kerv_heavy_end")
end)
