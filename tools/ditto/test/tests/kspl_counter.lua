-- Counter answers physical moves and Mirror Coat special ones, whatever their type; a physical
-- Fire move thaws.
MAX_FRAMES = 60 * 60 * 40

test(function()
    newgame()

    -- The enemy hits with `theirs`, the player answers with `mine` (priority -5). Returns the HP
    -- the player lost and the HP the enemy lost. HO-OH cannot be burned, which would add to both.
    local function exchange(theirs, mine, seed)
        kbaiStart({{species = C.SPECIES_WAILORD, level = 100, moves = {theirs, theirs, theirs, theirs}}},
            {{species = C.SPECIES_HO_OH, level = 100, moves = {mine}}}, seed)
        kbaiMenu()
        local mineHp, theirHp = kbaiMon(0, "hp"), kbaiMon(1, "hp")
        kbaiTurn(1, seed)
        kbaiMenu()
        local took, gave = mineHp - kbaiMon(0, "hp"), theirHp - kbaiMon(1, "hp")
        log(string.format("enemy move %d, player move %d: took %d, gave back %d", theirs, mine, took, gave))
        kbaiEnd()
        return took, gave
    end

    local function check(tag, theirs, mine, answers)
        local took, gave = exchange(theirs, mine, 33)
        expect(took > 0, tag .. ": the enemy hit")
        expect(gave == (answers and took * 2 or 0), tag .. ": " .. gave .. " back for " .. took)
    end

    check("Counter against a physical Fire move", C.MOVE_FIRE_PUNCH, C.MOVE_COUNTER, true)
    check("Counter against a special Ghost move", C.MOVE_SHADOW_BALL, C.MOVE_COUNTER, false)
    check("Mirror Coat against a special Ghost move", C.MOVE_SHADOW_BALL, C.MOVE_MIRROR_COAT, true)
    check("Mirror Coat against a physical Fire move", C.MOVE_FIRE_PUNCH, C.MOVE_MIRROR_COAT, false)
    check("Mirror Coat against a special Normal move", C.MOVE_SWIFT, C.MOVE_MIRROR_COAT, true)
    check("Counter against a physical Dark move", C.MOVE_THIEF, C.MOVE_COUNTER, true)

    kbaiStart({{species = C.SPECIES_WAILORD, level = 100, moves = {C.MOVE_SPLASH}, status = 0x20}},
        {{species = C.SPECIES_HITMONCHAN, level = 100, moves = {C.MOVE_FIRE_PUNCH}}}, 33)
    kbaiMenu()
    expect(kbaiMon(1, "status1") & 0x20 ~= 0, "the enemy starts frozen")
    kbaiTurn(1, 33)
    kbaiMenu()
    expect(kbaiMon(1, "status1") & 0x20 == 0, "a physical Fire move thaws")
    kbaiEnd()
end)
