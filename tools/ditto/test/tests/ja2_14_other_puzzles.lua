-- The Omanyte, Aerodactyl and Ho-Oh panels solved with real key presses; each releases its UNOWN letters, checked by one
-- wild encounter in the Inner Chamber with only that puzzle's flag set (A-K is ja2_10).
local function solve(chamber, solvedFlag, wx, wy)
    warp(chamber, 3, 5); wait(40)
    expect(go(3, 3), "below the panels (" .. where() .. ")")
    face(KEY.UP); interact()
    wait(90); hold(KEY.A, 4); wait(150)
    ja2uSolve()
    wait(30)
    hold(KEY.A, 4); wait(500)
    expect(at(C.MAP_RUINS_OF_ALPH_INNER_CHAMBER, wx, wy), "fell into the Inner Chamber (" .. where() .. ")")
    ja2ReadAll(3); dismiss()
    expect(flag(solvedFlag), "solved flag")
end

local function letter(name, lo, hi)
    warp(C.MAP_RUINS_OF_ALPH_INNER_CHAMBER, 10, 12); wait(60)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    local found = false
    for i = 1, 300 do
        walk(i % 2 == 0 and KEY.LEFT or KEY.RIGHT, 1)
        if not hascontrol() then found = true; break end
    end
    expect(found, name .. ": a wild battle (" .. where() .. ")")
    wait(300); shot("ja2_14_" .. name)
    local l = ja2uLetter()
    expect(l >= lo and l <= hi, name .. ": letter index " .. l .. " in " .. lo .. ".." .. hi)
    expect(fleebattle(), "ran")
    repel()
end

test(function()
    ja2Start()
    ja2BeatMost()
    local flags = {C.FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE, C.FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE,
                   C.FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE}
    solve(C.MAP_RUINS_OF_ALPH_OMANYTE_CHAMBER, flags[1], 3, 21)
    letter("omanyte", 11, 17)
    clearflag(flags[1])
    solve(C.MAP_RUINS_OF_ALPH_AERODACTYL_CHAMBER, flags[2], 15, 24)
    letter("aerodactyl", 18, 22)
    clearflag(flags[2])
    solve(C.MAP_RUINS_OF_ALPH_HO_OH_CHAMBER, flags[3], 3, 15)
    letter("hooh", 23, 25)
end)
