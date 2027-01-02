-- With all four puzzles solved the "!" and "?" UNOWN join the wild ones, and the fourth solving says so.
local function solve(chamber)
    warp(chamber, 3, 5); wait(40)
    expect(go(3, 3), "below the panels (" .. where() .. ")")
    face(KEY.UP); interact()
    wait(90); hold(KEY.A, 4); wait(150)
    ja2uSolve()
    wait(60)
end

test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE)
    setflag(C.FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE)
    setflag(C.FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE)
    setflag(C.FLAG_JOHTO_A2_MADE_UNOWN_APPEAR)
    solve(C.MAP_RUINS_OF_ALPH_HO_OH_CHAMBER)
    hold(KEY.A, 4); wait(150)
    shot("jans_unown_line")
    local t = ja2ReadAll(3)
    expect(ja2Has(t, "new kinds of UNOWN"), "the new line ('" .. t .. "')")
    wait(400); dismiss()
    expect(at(C.MAP_RUINS_OF_ALPH_INNER_CHAMBER, 3, 15), "fell in (" .. where() .. ")")

    local got, letters = {}, {}
    warp(C.MAP_RUINS_OF_ALPH_INNER_CHAMBER, 10, 12); wait(60)
    local n = 0
    while not (got[26] or got[27]) and n < 120 do -- both wait on the same flag, and waiting for both can take too long
        n = n + 1
        setvar(C.VAR_REPEL_STEP_COUNT, 0)
        for i = 1, 300 do
            walk(i % 2 == 0 and KEY.LEFT or KEY.RIGHT, 1)
            if not hascontrol() then break end
        end
        wait(300)
        local l = ja2uLetter(); letters[#letters + 1] = l
        if (l == 26 or l == 27) and not got[l] then got[l] = true; shot("jans_unown_" .. l) end
        expect(fleebattle(), "ran")
    end
    log("letters " .. table.concat(letters, " "))
    expect(got[26] or got[27], "met ! or ? (" .. n .. " encounters)")
end)
