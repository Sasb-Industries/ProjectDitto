-- Every Rocket base camera from each of its trigger tiles: both grunts come, are fought, leave, and
-- nobody walks into a wall or onto somebody (Camera 4's grunt jumps two tiles over a trap).
test(function()
    newgame()
    kjtBeatAll()
    ja6Army()
    local cameras = {
        {C.FLAG_JOHTO_A6_CAMERA_1, 25, 2, "1a"}, {C.FLAG_JOHTO_A6_CAMERA_1, 25, 3, "1b"},
        {C.FLAG_JOHTO_A6_CAMERA_2, 7, 2, "2a"}, {C.FLAG_JOHTO_A6_CAMERA_2, 7, 3, "2b"},
        {C.FLAG_JOHTO_A6_CAMERA_3, 25, 6, "3a"}, {C.FLAG_JOHTO_A6_CAMERA_3, 25, 7, "3b"},
        {C.FLAG_JOHTO_A6_CAMERA_4, 23, 16, "4"}, {C.FLAG_JOHTO_A6_CAMERA_5, 9, 16, "5"},
    }
    for _, c in ipairs(cameras) do
        warp(C.MAP_TEAM_ROCKET_BASE_B1F, c[2], c[3])
        clearflag(c[1])
        local before = emu:read16(SYM.gDittoBadStepCount)
        emu:setKeys(KEY.LEFT); wait(40); emu:setKeys(0); wait(20)
        local b = 0
        for k = 1, 12 do
            b = b + ja6Mash(20)
            if b == 1 and k < 6 then shot("jp6_camera" .. c[4] .. "_first") end
            if b == 2 then break end
        end
        b = b + ja6Mash(30)
        dismiss()
        shot("jp6_camera" .. c[4] .. "_done")
        expect(b == 2, "camera " .. c[4] .. ": two grunts (" .. b .. ")")
        expect(flag(c[1]), "camera " .. c[4] .. " is done")
        expect(emu:read16(SYM.gDittoBadStepCount) == before, "camera " .. c[4] .. ": no bad step")
    end
end)
