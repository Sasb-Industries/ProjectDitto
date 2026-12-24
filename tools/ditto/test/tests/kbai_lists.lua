-- The AI's two lists of 2-byte move ids must sit at even addresses. At an odd one the GBA misreads
-- them, the end marker is never seen and the game freezes when a trainer weighs up Mirror Move
-- (found 2026-12-24 with the rival's Blaziken at Lilycove).
test(function()
    newgame()
    expect(sym("AI_CV_MirrorMove_EncouragedMovesToMirror") % 2 == 0, "Mirror Move's list is at an even address")
    expect(sym("sMovesTable_ProtectMoves") % 2 == 0, "Baton Pass's list is at an even address")

    -- A gym leader (who weighs moves up) with Mirror Move, against a Pokemon whose last move is "none"
    -- (what the game records when it was too paralysed to act): that never matched on the old list.
    kbaiStart({{species = C.SPECIES_BLAZIKEN, level = 60, moves = {C.MOVE_MIRROR_MOVE, C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH}}},
              {{species = C.SPECIES_SNORLAX, level = 60, moves = {C.MOVE_SPLASH}}}, 21, C.TRAINER_NORMAN_1)
    local plain = wait
    wait = function(n) for _ = 1, n or 1 do plain(1); emu:write16(sym("gLastMoves"), 0xFFFF) end end
    -- the menu stays up in a freeze, so turns are counted by the PP Splash has lost
    local pp = sym("gBattleMons") + 0x24
    kbaiMenu()
    local first = emu:read8(pp)
    for t = 1, 5 do
        if not kbaiMenu() then break end
        kbaiTurn(1, 400 + t * 7919)
    end
    local menu = kbaiMenu()
    local turns = first - emu:read8(pp)
    wait = plain
    expect(turns == 5 and menu, "five turns against Mirror Move without a freeze (" .. turns .. ")")
    shot("kbai_lists")
    if turns == 5 then kbaiEnd() end
end)
