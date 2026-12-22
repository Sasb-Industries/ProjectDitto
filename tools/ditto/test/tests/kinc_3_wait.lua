-- A full party: a finished egg waits, the machine says so, a save keeps it, and it hatches once
-- there is room. Two ready at once hatch one after the other.
test(function()
    kincReady(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    kincEgg(C.SPECIES_WYNAUT, 0); kincStash(1)
    kincEgg(C.SPECIES_PICHU, 0); kincStash(2)
    for _ = 1, 5 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 7, 7)
    kincTickSoon(); kincStep(KEY.LEFT); kincStep(KEY.RIGHT)
    expect(kincReadyBits() == 3 and kincCount() == 2 and kincParty() == 6 and hascontrol(), "both wait: " .. kincReadyBits())

    kincGoTo(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    interact(); wait(60); shot("kinc_ready")
    expect(kincText():find("ready to hatch", 1, true), "told: " .. kincText())
    expect(kincClose(), "closes")
    kincUse(); kincLook(1)
    expect(kincSee("about to hatch"), "wording: " .. kincText())
    kincTakeOut()
    expect(kincSee("no room"), "full: " .. kincText())
    expect(kincClose() and kincCount() == 2, "both still there")

    ja9bSaveContinue()
    expect(kincCount() == 2 and kincReadyBits() == 3 and kincParty() == 6, "after CONTINUE: " .. kincCount() .. " eggs")
    expect(kincSpecies(kincSlot(1)) == C.SPECIES_WYNAUT and kincSpecies(kincSlot(2)) == C.SPECIES_PICHU, "the same eggs")

    -- Take one out by hand: it is finished, so it hatches there.
    kincDropLast()
    kincGoTo(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    kincUse(); kincLook(2); kincTakeOut()
    wait(120); shot("kinc_collect")
    expect(kincHatch("collect"), "hatches when collected")
    expect(kincCount() == 1 and kincParty() == 6 and kincSpecies(kincMon(6)) == C.SPECIES_PICHU
        and not kincIsEgg(kincMon(6)), "a PICHU")

    -- Two ready with room for two: one step each.
    kincDropLast(); kincDropLast()
    kincEgg(C.SPECIES_PICHU, 0); kincStash(2)
    warp(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F, 7, 7)
    emu:write8(kincSlot(7), 3)
    step(KEY.LEFT); wait(30)
    expect(not hascontrol(), "the first hatches")
    expect(kincHatch("first"), "first done")
    expect(kincCount() == 1, "one left")
    step(KEY.RIGHT); wait(30)
    expect(not hascontrol(), "the second hatches on the next step")
    expect(kincHatch("second"), "second done")
    expect(kincCount() == 0 and kincParty() == 6 and kincReadyBits() == 0, "none lost: " .. kincParty())
end)
