-- The items can still be held: an Everstone stops a Metal Coat evolution, and a held Metal
-- Coat still boosts a Steel move (same RNG, same frames, with and without it).
test(function()
    newgame()
    givemon(C.SPECIES_ONIX, 30)
    kevoGive(C.ITEM_EVERSTONE, 1)
    giveitem(C.ITEM_METAL_COAT, 1)
    kevoUse(C.ITEM_METAL_COAT)
    shot("everstone_party")
    kevoPick(1)
    shot("everstone_result")
    kevoBack()
    expect(kitmMon(0).species == C.SPECIES_ONIX, "Everstone: no evolution")
    expect(kitmCount("items", C.ITEM_METAL_COAT) == 1, "Everstone: Metal Coat kept")

    SYM_BCF = sym("gBattlerControllerFuncs")
    local rng, mons = sym("gRngValue"), sym("gBattleMons")
    local function damage(held, tag)
        kevoFresh()
        givemon(C.SPECIES_STEELIX, 50, C.MOVE_METAL_CLAW)
        if held then kevoGive(C.ITEM_METAL_COAT, 1) end
        cmd(14, C.SPECIES_SNORLAX, 60, 0)
        expect(kitmWaitBattleMenu(), tag .. ": battle menu")
        expect(emu:read16(mons + 0x2E) == (held and C.ITEM_METAL_COAT or 0), tag .. ": held item in battle")
        emu:write16(mons + 0x58 + 0x28, emu:read16(mons + 0x58 + 0x2C))
        local before = emu:read16(mons + 0x58 + 0x28)
        hold(KEY.A, 4); wait(60)      -- FIGHT
        emu:write32(rng, 0x1234)
        hold(KEY.A, 4)                -- the move
        wait(700)
        shot(tag)
        local d = before - emu:read16(mons + 0x58 + 0x28)
        emu:write16(mons + 0x58 + 0x28, 1) -- the next hit ends the battle
        for _ = 1, 50 do hold(KEY.A, 4); wait(40) end
        wait(100); shot(tag .. "_left"); dismiss()
        return d
    end
    local plain = damage(false, "steel_plain")
    local boosted = damage(true, "steel_coat")
    log("damage plain " .. plain .. " with coat " .. boosted)
    expect(plain > 0 and boosted > plain and boosted <= math.ceil(plain * 1.15) + 1, "Metal Coat boosts Steel")
end)
