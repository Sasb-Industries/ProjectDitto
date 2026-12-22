-- Rocket base B1F: a security camera (two Rockets, one fight each, once only), a floor trap (a wild
-- Koffing Lv 64 that knows only Self-Destruct), and the camera switch turning both off.
test(function()
    newgame()
    ja6Lead()
    warp(C.MAP_TEAM_ROCKET_BASE_B1F, 25, 2)
    expect(not flag(C.FLAG_JOHTO_A6_CAMERA_1), "camera 1 has not fired")
    emu:setKeys(KEY.LEFT); wait(40); emu:setKeys(0) -- the first frames only turn, then it steps onto (24,2)
    wait(30)
    shot("ja6_b1f_camera_start")
    local n = 0
    for _ = 1, 500 do
        if ktrInBattle() then
            n = n + 1
            local sp, lvl = ktrEnemy(1)
            log("camera battle " .. n .. ": species " .. tostring(sp) .. " Lv" .. tostring(lvl))
            wait(150); shot("ja6_b1f_camera_battle" .. n)
            while ktrInBattle() do hold(KEY.A, 4); wait(16) end
            if n == 2 then break end
        else
            hold(KEY.A, 4); wait(16)
        end
    end
    for _ = 1, 40 do hold(KEY.A, 4); wait(20) end
    expect(n == 2, "two Rockets fought (" .. n .. ")")
    expect(flag(C.FLAG_JOHTO_A6_CAMERA_1), "camera 1 is marked done")
    shot("ja6_b1f_camera_done")
    -- a trap
    warp(C.MAP_TEAM_ROCKET_BASE_B1F, 2, 6)
    emu:setKeys(KEY.DOWN); wait(40); emu:setKeys(0); wait(30)
    local ok = ja6WaitFor(ktrInBattle, 300)
    expect(ok, "a trap went off at (2,7)")
    if ok then
        local sp, lvl = ktrEnemy(1)
        expect(sp == C.SPECIES_KOFFING and lvl == 64, "it is Koffing Lv 64 (" .. tostring(sp) .. " Lv" .. tostring(lvl) .. ")")
        wait(150); shot("ja6_b1f_trap")
        ktrWinBattle(600)
    end
    expect(flag(C.FLAG_JOHTO_A6_TRAP_1), "trap 1 is spent")
end)
