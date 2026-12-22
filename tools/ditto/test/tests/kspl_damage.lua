-- The physical/special split against hand-computed damage: the move's category, not its type,
-- picks the stats, and decides burn, Reflect and Light Screen.
MAX_FRAMES = 60 * 60 * 60

test(function()
    newgame()

    -- expected: the fields of ksplFull. The hit must be a roll of it, and must not be a roll of
    -- what Gen 3's by-type rule would have given (where the two differ).
    local function check(tag, attacker, move, defender, expected, opts, unlike)
        local dealt, a, d = ksplHit(attacker, move, defender, opts)
        if not a then return end
        local full = ksplFull(a, d, expected)
        local other = {}
        for k, v in pairs(unlike or expected) do other[k] = v end
        if not unlike then other.physical = not expected.physical end
        local wrong = ksplFull(a, d, other)
        log(string.format("%s: took %d; expected %d..%d (other category %d..%d; atk %d spa %d def %d spd %d)",
            tag, dealt, full * 85 // 100, full, wrong * 85 // 100, wrong, a.atk, a.spa, d.def, d.spd))
        expect(ksplFits(dealt, full), tag .. ": " .. dealt .. " of " .. full)
        expect(not ksplFits(dealt, wrong), tag .. ": also fits the other category")
    end

    local MEW, BURN, RAIN = C.SPECIES_MEW, 0x10, 0x01
    -- attackers: Hitmonchan atk >> spa, Alakazam and Gengar spa >> atk
    local bite = {power = 60, physical = true, eff = 2}
    local ghost = {power = 80, physical = false, stab = true, eff = 2}
    local punch = {power = 75, physical = true}
    local swift = {power = 60, physical = false}

    check("physical Dark (Bite)", C.SPECIES_MACHAMP, C.MOVE_BITE, MEW, bite)
    check("special Ghost (Shadow Ball)", C.SPECIES_GENGAR, C.MOVE_SHADOW_BALL, MEW, ghost)
    check("physical Fire (Fire Punch)", C.SPECIES_HITMONCHAN, C.MOVE_FIRE_PUNCH, MEW, punch)
    check("special Normal (Swift)", C.SPECIES_ALAKAZAM, C.MOVE_SWIFT, MEW, swift)

    check("burn halves a physical Fire move", C.SPECIES_HITMONCHAN, C.MOVE_FIRE_PUNCH, MEW,
        {power = 75, physical = true, burn = true}, {status = BURN}, punch)
    check("burn leaves a special Normal move", C.SPECIES_ALAKAZAM, C.MOVE_SWIFT, MEW, swift, {status = BURN})

    check("Reflect halves a physical Fire move", C.SPECIES_HITMONCHAN, C.MOVE_FIRE_PUNCH, MEW,
        {power = 75, physical = true, screen = true}, {side = "reflect"})
    check("Light Screen leaves a physical Fire move", C.SPECIES_HITMONCHAN, C.MOVE_FIRE_PUNCH, MEW,
        punch, {side = "lightScreen"})
    check("Light Screen halves a special Ghost move", C.SPECIES_GENGAR, C.MOVE_SHADOW_BALL, MEW,
        {power = 80, physical = false, stab = true, eff = 2, screen = true}, {side = "lightScreen"})
    check("Reflect leaves a special Ghost move", C.SPECIES_GENGAR, C.MOVE_SHADOW_BALL, MEW,
        ghost, {side = "reflect"})

    check("rain halves a physical Fire move", C.SPECIES_HITMONCHAN, C.MOVE_FIRE_PUNCH, MEW,
        {power = 75, physical = true, rain = true}, {weather = RAIN})
    shot("kspl_damage")
end)
