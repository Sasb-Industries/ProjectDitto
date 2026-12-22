-- Six in the party, the entrant moved to slot 4 during the contest: everyone is the same before and after a
-- battle, and the kept Pokemon stays in its box at the end.
test(function()
    ja3bReady()
    givemon(C.SPECIES_PIDGEOT, 60); givemon(C.SPECIES_MAGIKARP, 10); givemon(C.SPECIES_ZUBAT, 20); givemon(C.SPECIES_GEODUDE, 30)
    local items = {C.ITEM_LEFTOVERS, C.ITEM_SITRUS_BERRY, C.ITEM_QUICK_CLAW, C.ITEM_EVERSTONE, C.ITEM_ORAN_BERRY, C.ITEM_NUGGET}
    for i = 0, 5 do ja3bSetHeld(i, items[i + 1]) end
    ja3bSetHP(2, 17); ja3bSetHP(3, 0)
    ja3bEnter()
    local entrant = ja3bWho(0).pid
    ja3bSwapMons(0, 4)
    local before = {}
    for i = 0, 5 do before[i] = ja3bWho(i) end
    expect(ja3bGrass(), "battle")
    expect(kitmWaitBattleMenu(), "menu")
    expect(emu:read16(sym("gBattleMons")) == C.SPECIES_MEWTWO, "the entrant battles from slot 4")
    expect(ja3bPartyCount() == 1, "alone")
    expect(ja3bThrow(), "caught"); ja3bPress(hascontrol, 20)
    expect(ja3bPartyCount() == 6, "six again")
    for i = 0, 5 do
        local a, b = ja3bWho(i), before[i]
        expect(a.pid == b.pid and a.held == b.held, "slot " .. i .. " same Pokemon and item")
        if a.pid == entrant then log("entrant HP " .. b.hp .. " -> " .. a.hp)
        else expect(a.hp == b.hp, "slot " .. i .. " HP " .. b.hp .. " -> " .. a.hp) end
    end
    local catch = var(C.VAR_JOHTO_BUG_CONTEST_CATCH)
    local seen = ja3bRetire("ja3b_six")
    expect(seen:find("party's full", 1, true) ~= nil, "told the party is full")
    expect(ja3bPartyCount() == 6, "still six")
    local slot = emu:read32(sym("gPokemonStoragePtr")) + 4 + catch * 80
    expect(emu:read32(slot) ~= 0, "the catch stays in its box, position " .. catch)
end)
