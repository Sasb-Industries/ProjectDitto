-- Walking: the incubator's eggs count with the party's, Flame Body halves both, and a finished egg
-- hatches in the field when the party has room.
test(function()
    kincReady(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    kincEgg(C.SPECIES_WYNAUT, 9); kincStash(1)
    kincEgg(C.SPECIES_PICHU, 9)
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 7, 7)

    kincTickSoon(); kincStep(KEY.LEFT); kincStep(KEY.RIGHT)
    expect(kincCycles(kincSlot(1)) == 8 and kincCycles(kincMon(2)) == 8,
        "one cycle each: " .. kincCycles(kincSlot(1)) .. "/" .. kincCycles(kincMon(2)))

    givemon(C.SPECIES_SLUGMA, 5, C.MOVE_TACKLE) -- Flame Body or Magma Armor, either counts
    kincTickSoon(); kincStep(KEY.LEFT); kincStep(KEY.RIGHT)
    expect(kincCycles(kincSlot(1)) == 6 and kincCycles(kincMon(2)) == 6,
        "two each with Flame Body: " .. kincCycles(kincSlot(1)) .. "/" .. kincCycles(kincMon(2)))
    kincDropLast()

    kincSetCycles(kincSlot(1), 1); kincSetCycles(kincMon(2), 50)
    kincTickSoon(); kincStep(KEY.LEFT)
    expect(kincCycles(kincSlot(1)) == 0 and kincReadyBits() == 0 and hascontrol(), "at zero, one more cycle, as in the party")
    kincTickSoon(); step(KEY.RIGHT); wait(60)
    shot("kinc_huh")
    expect(not hascontrol(), "it hatches")
    expect(kincHatch("field"), "the scene ends")
    expect(kincCount() == 0 and kincParty() == 3, "out of the incubator: " .. kincCount() .. "/" .. kincParty())
    expect(not kincIsEgg(kincMon(3)) and kincSpecies(kincMon(3)) == C.SPECIES_WYNAUT, "a WYNAUT")
    expect(kincIsEgg(kincMon(2)), "the other egg is still an egg")
    shot("kinc_after_hatch")
end)
