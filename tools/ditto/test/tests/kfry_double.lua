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
    kbaiTurn(1, 31)
    kbaiMenu()
    hold(KEY.A, 4); wait(30); hold(KEY.A, 4)
    local n = 0
    for i = 1, 600 do
        wait(2)
        if emu:read8(sym("gAnimScriptActive")) == 1 then
            n = n + 1
            if n % 8 == 4 and n < 90 then shot("kfry_double_gleam_" .. n) end
        elseif i % 16 == 0 then hold(KEY.B, 2) end
        if kbaiMon(1, "hp") < a and kbaiMon(3, "hp") < b and i > 100 then break end
    end
    log("took " .. (a - kbaiMon(1, "hp")) .. " and " .. (b - kbaiMon(3, "hp")))
    expect(kbaiMon(1, "hp") < a, "the first foe is hit")
    expect(kbaiMon(3, "hp") < b, "the second foe is hit")
    kbaiEnd()
end)
