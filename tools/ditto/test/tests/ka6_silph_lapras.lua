-- Silph Co. 7F: the employee gives a LAPRAS at the top of Saffron's wild band (47), once.
test(function()
    newgame()
    repel()
    clearflag(C.FLAG_KANTO_GOT_LAPRAS_FROM_SILPH)
    clearparty()
    ka4Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    warp(C.MAP_SILPH_CO_7F, 2, 8)
    expect(ka6Talk(0, 7), "reached the employee (" .. where() .. ")")
    shot("ka6_lapras_offer")
    for _ = 1, 40 do
        if ka4PartyMon(2) then break end
        hold(KEY.A, 4); wait(30)
    end
    local species, level = ka4PartyMon(2)
    expect(species == C.SPECIES_LAPRAS and level == 47, "got LAPRAS Lv 47 (" .. tostring(species) .. "/" .. tostring(level) .. ")")
    -- decline the nickname and finish the speech
    dismiss()
    shot("ka6_lapras_after")
    expect(flag(C.FLAG_KANTO_GOT_LAPRAS_FROM_SILPH), "the flag is set")
    interact()
    dismiss()
    expect(ka4PartyMon(3) == nil, "no second LAPRAS")
end)
