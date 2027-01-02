-- Every spot of the Farfetch'd puzzle, spoken to from every side that can be stood on: it goes to the next
-- spot Crystal's rules give, and no scripted step ends in a tree, on the player or on somebody.
test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED)
    clearflag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_APPRENTICE)
    clearflag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD)
    -- {spot, player x, player y, facing, next spot}
    local cases = {
        {1,14,30,KEY.DOWN,2}, {1,14,32,KEY.UP,2}, {1,15,31,KEY.LEFT,2},
        {2,15,24,KEY.DOWN,8}, {2,15,26,KEY.UP,3},
        {3,20,23,KEY.DOWN,4}, {3,21,24,KEY.LEFT,2},
        {4,29,23,KEY.UP,3}, {4,28,22,KEY.RIGHT,5},
        {5,28,30,KEY.DOWN,6}, {5,28,32,KEY.UP,4}, {5,27,31,KEY.RIGHT,4}, {5,29,31,KEY.LEFT,7},
        {6,23,35,KEY.RIGHT,5}, {6,25,35,KEY.LEFT,7},
        {7,22,30,KEY.DOWN,5}, {7,22,32,KEY.UP,8}, {7,23,31,KEY.LEFT,6},
        {8,15,28,KEY.DOWN,9}, {8,15,30,KEY.UP,2}, {8,14,29,KEY.RIGHT,7}, {8,16,29,KEY.LEFT,2},
        {9,10,34,KEY.DOWN,8}, {9,9,35,KEY.RIGHT,8}, {9,11,35,KEY.LEFT,10},
    }
    local names = {[KEY.UP]="up", [KEY.DOWN]="down", [KEY.LEFT]="left", [KEY.RIGHT]="right"}
    for _, c in ipairs(cases) do
        local spot, x, y, dir, nxt = c[1], c[2], c[3], c[4], c[5]
        local tag = "spot " .. spot .. " facing " .. names[dir]
        setvar(C.VAR_JOHTO_A2_FARFETCHD_POS, spot)
        clearflag(C.FLAG_JOHTO_A2_HERDED_FARFETCHD)
        warp(C.MAP_ILEX_FOREST, x, y)
        wait(20); face(dir)
        local bad = emu:read16(SYM.gDittoBadStepCount)
        interact()
        for i = 1, 60 do
            if i > 3 and hascontrol() then break end -- the test mailbox waits while a script runs
            if spot == 1 and dir == KEY.DOWN and i == 12 then shot("jp2_1_around") end
            hold(KEY.A, 4); wait(20)
        end
        wait(30)
        expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == nxt, tag .. ": goes to spot " .. nxt .. " (got " .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. ", " .. where() .. ")")
        -- spot 4 driven north: the leap passes over the corner of a tree at (27,22)
        local over = (spot == 4 and dir == KEY.UP) and "1@27,22" or ""
        expect(jp2Bad(bad) == over, tag .. ": no step into anything (" .. jp2Bad(bad) .. ")")
        expect(at(C.MAP_ILEX_FOREST, x, y) and hascontrol(), tag .. ": the player has not been moved (" .. where() .. ")")
    end
    shot("jp2_1_home")
end)
