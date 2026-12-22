-- The incubator by hand, upstairs in Oldale's Center: nothing to put in, a non-egg refused, an egg
-- put in, looked at, taken out, a full party and a full incubator.
test(function()
    kincReady(C.MAP_OLDALE_TOWN_POKEMON_CENTER_2F)
    shot("kinc_oldale")
    kincUse(); shot("kinc_menu")
    expect(kincText():find("EGG incubator", 1, true), "the machine: " .. kincText())
    kincLook(1)
    expect(kincSee("no EGGS"), "empty: " .. kincText()); shot("kinc_empty")
    expect(kincClose(), "closes")

    kincUse(); hold(KEY.A, 4)
    expect(kincSee("no EGG with you"), "no egg: " .. kincText())
    expect(kincClose(), "closes")

    kincEgg(C.SPECIES_WYNAUT, 30)
    kincUse(); expect(kincPutIn(1), "asks which")
    expect(kincSee("Only EGGS"), "a POKéMON is refused: " .. kincText()); shot("kinc_refused")
    expect(kincClose() and kincParty() == 2 and kincCount() == 0, "nothing moved")

    kincUse(); expect(kincPutIn(2), "asks which")
    expect(kincSee("put the EGG"), "in: " .. kincText()); shot("kinc_put_in")
    expect(kincClose(), "closes")
    expect(kincParty() == 1 and kincCount() == 1, "party " .. kincParty() .. ", incubator " .. kincCount())
    expect(kincSpecies(kincSlot(1)) == C.SPECIES_WYNAUT and kincCycles(kincSlot(1)) == 30, "the same egg")

    kincUse(); kincLook(1)
    expect(kincSee("take some time"), "30 cycles: " .. kincText()); shot("kinc_wording")
    expect(kincClose() and kincCount() == 1, "B keeps it in")
    kincSetCycles(kincSlot(1), 100)
    kincUse(); kincLook(1)
    expect(kincSee("long time"), "100 cycles: " .. kincText())
    expect(kincClose(), "closes")

    for _ = 1, 5 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
    kincUse(); kincLook(1); kincTakeOut()
    expect(kincSee("no room"), "full party: " .. kincText()); shot("kinc_no_room")
    expect(kincClose() and kincCount() == 1 and kincParty() == 6, "stays in")

    kincDropLast()
    kincUse(); kincLook(1); kincTakeOut()
    expect(kincSee("took the EGG"), "out: " .. kincText())
    expect(kincClose() and kincCount() == 0 and kincParty() == 6, "back in the party")
    expect(kincIsEgg(kincMon(6)) and kincSpecies(kincMon(6)) == C.SPECIES_WYNAUT, "the egg")

    for slot = 1, 6 do
        kincDropLast(); kincEgg(C.SPECIES_PICHU, 20); kincStash(slot)
        givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE)
    end
    kincDropLast(); kincEgg(C.SPECIES_PICHU, 20)
    expect(kincCount() == 6, "six in")
    kincUse(); hold(KEY.A, 4)
    expect(kincSee("is full"), "full: " .. kincText()); shot("kinc_full")
    expect(kincClose(), "closes")
    expect(kincParty() == 6 and kincCount() == 6, "nothing moved: " .. kincParty() .. "/" .. kincCount())
    kincUse(); press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(60); shot("kinc_list_six")
    expect(kincClose(), "closes")
end)
