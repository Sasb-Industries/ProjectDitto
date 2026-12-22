-- Dazzling Gleam hits both foes in a double battle.
MAX_FRAMES = 60 * 60 * 30

test(function()
    newgame()
    kbaiStart({{species = C.SPECIES_SNORLAX, level = 100, moves = {C.MOVE_SPLASH}},
               {species = C.SPECIES_SNORLAX, level = 100, moves = {C.MOVE_SPLASH}}},
        {{species = C.SPECIES_GARDEVOIR, level = 50, moves = {C.MOVE_DAZZLING_GLEAM}},
         {species = C.SPECIES_SNORLAX, level = 100, moves = {C.MOVE_SPLASH}}}, 31, C.TRAINER_GINA_AND_MIA_1)
    kbaiMenu()
    local a, b = kbaiMon(1, "hp"), kbaiMon(3, "hp")
    -- Gardevoir: FIGHT, DAZZLING GLEAM; then Snorlax: FIGHT, SPLASH
    emu:write32(sym("gRngValue"), 31)
    emu:write8(sym("gActionSelectionCursor"), 0); emu:write8(sym("gActionSelectionCursor") + 2, 0)
    emu:write8(sym("gMoveSelectionCursor"), 0); emu:write8(sym("gMoveSelectionCursor") + 2, 0)
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end
    local n = 0
    for i = 1, 500 do
        wait(2)
        if emu:read8(sym("gAnimScriptActive")) == 1 then
            n = n + 1
            if n % 8 == 4 and n < 90 then shot("kfry_double_gleam_" .. n) end
        elseif i % 24 == 0 then hold(KEY.B, 2) end
    end
    expect(n > 0, "the animation was seen")
    log("took " .. (a - kbaiMon(1, "hp")) .. " and " .. (b - kbaiMon(3, "hp")))
    expect(kbaiMon(1, "hp") < a, "the first foe is hit")
    expect(kbaiMon(3, "hp") < b, "the second foe is hit")
    kbaiEnd()
end)
