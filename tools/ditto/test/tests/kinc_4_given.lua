-- Eggs given by scripts with a full party go to the incubator: ELM's aide's TOGEPI in Violet and the
-- ODD EGG at the Day-Care.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    for _ = 1, 6 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
    repel()
    setflag(C.FLAG_BADGE_JOHTO_1_GET)
    warp(C.MAP_VIOLET_POKECENTER_1F, 4, 4); face(KEY.UP)
    interact(); wait(200)
    hold(KEY.A, 4); wait(200)
    local seen = false
    for _ = 1, 20 do
        if kincText():find("incubator", 1, true) then seen = true; wait(150); shot("kinc_sent"); break end
        hold(KEY.A, 4); wait(150)
    end
    expect(seen, "told it went to the incubator: " .. kincText())
    for _ = 1, 20 do if hascontrol() then break end; hold(KEY.A, 4); wait(150) end
    expect(flag(C.FLAG_JOHTO_A1_GOT_TOGEPI_EGG), "got the egg")
    expect(kincCount() == 1 and kincSpecies(kincSlot(1)) == C.SPECIES_TOGEPI and kincParty() == 6, "it is there")

    -- The Johto machine, on the ground floor.
    kincGoTo(C.MAP_VIOLET_POKECENTER_1F, true)
    kincUse(); shot("kinc_violet")
    expect(kincText():find("EGG incubator", 1, true), "Violet's machine: " .. kincText())
    expect(kincClose(), "closes")
end)
