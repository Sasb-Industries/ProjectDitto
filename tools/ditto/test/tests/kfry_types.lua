-- Gen 6's chart in battle: Steel takes Ghost and Dark normally, Dragon does nothing to Fairy.
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()
    local function neutral(tag, attacker, move, o)
        local dealt, a, d = ksplHit(attacker, move, C.SPECIES_REGISTEEL)
        if not a then return end
        o.eff = 1
        local full = ksplFull(a, d, o)
        o.eff = 0.5
        local half = ksplFull(a, d, o)
        log(tag .. ": took " .. dealt .. ", neutral " .. full .. ", resisted " .. half)
        expect(ksplFits(dealt, full), tag .. " is neutral on Steel")
        expect(not ksplFits(dealt, half), tag .. " does not fit a resisted hit")
    end
    neutral("Shadow Ball", C.SPECIES_GENGAR, C.MOVE_SHADOW_BALL, {power = 80, physical = false, stab = true})
    neutral("Bite", C.SPECIES_MACHAMP, C.MOVE_BITE, {power = 60, physical = true})

    kbaiStart({{species = C.SPECIES_CLEFAIRY, level = 50, moves = {C.MOVE_SPLASH}}},
        {{species = C.SPECIES_DRAGONITE, level = 50, moves = {C.MOVE_DRAGON_CLAW}}}, 31)
    kbaiMenu()
    local hp = kbaiMon(1, "hp")
    kbaiTurn(1, 31)
    wait(150); shot("kfry_dragon_on_fairy")
    wait(100); shot("kfry_dragon_on_fairy_2")
    kbaiMenu()
    expect(kbaiMon(1, "hp") == hp, "Dragon Claw does nothing to Clefairy")
    kbaiEnd()
end)
