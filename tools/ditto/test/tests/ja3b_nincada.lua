-- An entrant NINCADA that evolves after a contest battle keeps its SHEDINJA.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_NINCADA, 99, C.MOVE_AERIAL_ACE)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF)
    kclkSet(1, 12)
    ja3bSetExp(0, 599999) -- one point short of level 100 (ERRATIC: 600000)
    ja3bEnter()
    expect(ja3bGrass(), "battle")
    expect(kitmWaitBattleMenu(), "menu")
    emu:write16(sym("gBattleMons") + 0x58 + 0x28, 1)
    hold(KEY.A, 4); wait(60); hold(KEY.A, 4)
    for _ = 1, 80 do
        wait(40)
        if ja3bPartyCount() >= 2 and hascontrol() then break end
        hold(KEY.A, 4)
    end
    wait(60); shot("ja3b_nincada")
    local function species(i) return ja3bSub(i, "G", 0) & 0xFFFF end
    log("party " .. ja3bPartyCount() .. ": " .. species(0) .. " " .. species(1) .. " " .. species(2))
    expect(ja3bPartyCount() == 3, "three")
    expect(species(0) == C.SPECIES_NINJASK, "NINJASK")
    expect(species(1) == C.SPECIES_BLISSEY, "BLISSEY kept")
    expect(species(2) == C.SPECIES_SHEDINJA, "SHEDINJA added")
end)
