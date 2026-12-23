-- Phoebe's fight played to its end with nothing healed: six level 90 Pokemon, first moves only.
MAX_FRAMES = 60 * 60 * 30

test(function()
    khrStart()
    clearparty()
    givemon(C.SPECIES_TYRANITAR, 90, C.MOVE_CRUNCH, C.MOVE_ROCK_SLIDE)
    givemon(C.SPECIES_SWAMPERT, 90, C.MOVE_SURF, C.MOVE_EARTHQUAKE)
    givemon(C.SPECIES_HOUNDOOM, 90, C.MOVE_CRUNCH, C.MOVE_FLAMETHROWER)
    givemon(C.SPECIES_METAGROSS, 90, C.MOVE_METEOR_MASH, C.MOVE_EARTHQUAKE)
    givemon(C.SPECIES_GARDEVOIR, 90, C.MOVE_PSYCHIC, C.MOVE_THUNDERBOLT)
    givemon(C.SPECIES_SALAMENCE, 90, C.MOVE_DRAGON_CLAW, C.MOVE_EARTHQUAKE)
    ktrSetBattleStyle()
    warp(C.MAP_EVER_GRANDE_CITY_PHOEBES_ROOM, 6, 12)
    khrRun(4000)
    talkto(6, 5)
    for _ = 1, 100 do if ktrInBattle() then break end; hold(KEY.A, 4); wait(20) end
    expect(ktrInBattle(), "Phoebe's battle started")
    klegHbFight(6, "phoebe")
    khrRun(4000)
    expect(flag(C.FLAG_DEFEATED_ELITE_4_PHOEBE), "Phoebe beaten")
    khrShot("kleg_hb_phoebe_done")
end)
