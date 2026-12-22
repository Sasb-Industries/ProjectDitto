-- Kanto return: Route 23's seven badge guards each push back a player without his badge and let
-- one with it through, once.
test(function()
    kretStart(1)
    local KB = {C.FLAG_BADGE_KANTO_1_GET, C.FLAG_BADGE_KANTO_2_GET, C.FLAG_BADGE_KANTO_3_GET, C.FLAG_BADGE_KANTO_4_GET,
        C.FLAG_BADGE_KANTO_5_GET, C.FLAG_BADGE_KANTO_6_GET, C.FLAG_BADGE_KANTO_7_GET, C.FLAG_BADGE_KANTO_8_GET}
    -- badge number, start tile below the trigger
    local gates = {{2, 13, 150, "cascade"}, {3, 7, 141, "thunder"}, {4, 12, 124, "rainbow"}, {5, 14, 113, "soul"},
                   {6, 8, 95, "marsh"}, {7, 12, 61, "volcano"}, {8, 4, 37, "earth"}}
    for _, g in ipairs(gates) do
        local n, x, y, name = g[1], g[2], g[3], g[4]
        setvar(C.VAR_KANTO_ROUTE23, n - 1)
        if name == "soul" then -- this gate is crossed by surfing
            warp(C.MAP_ROUTE23, 11, 112)
            surfon(KEY.DOWN)
            goany(x, y)
            face(KEY.UP)
        else
            warp(C.MAP_ROUTE23, x, y)
        end
        local took = false
        for _ = 1, 4 do
            if ka1StepIntoScene(KEY.UP) then took = true; break end
        end
        expect(took, name .. ": the guard stops the player (" .. where() .. ")")
        wait(120); shot("kret_route23_" .. name .. "_refused")
        kretAdvance()
        local _, ry = pos()
        expect(var(C.VAR_KANTO_ROUTE23) == n - 1, name .. ": not recorded without the badge")
        setflag(KB[n])
        took = false
        for _ = 1, 4 do
            if ka1StepIntoScene(KEY.UP) then took = true; break end
        end
        expect(took, name .. ": the guard checks again")
        kretAdvance()
        expect(var(C.VAR_KANTO_ROUTE23) == n, name .. ": recognised (" .. where() .. ")")
        shot("kret_route23_" .. name .. "_passed")
        local x1, y1 = pos()
        expect(walk(KEY.UP, 1) == 1 or walk(KEY.LEFT, 1) == 1, name .. ": and the way is open (" .. where() .. ")")
    end
end)
