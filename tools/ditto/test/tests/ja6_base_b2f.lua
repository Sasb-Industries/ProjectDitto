-- Rocket base B2F end to end: Lance heals the party, the executive and her Dragonite-fearing grunt
-- are beaten, the three Electrodes (Lv 65) are beaten, Lance gives HM09 and the base is cleared.
test(function()
    newgame()
    kjtBeatAll()
    ja6Army()
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 5, 15)
    expect(var(C.VAR_JOHTO_A6_B2F_SCENE) == 0, "scene starts at Lance heals")
    -- Lance heals
    emu:setKeys(KEY.UP); wait(50); emu:setKeys(0)
    ja6Mash(24)
    shot("ja6_b2f_lance_heals")
    expect(flag(C.FLAG_JOHTO_A6_LANCE_HEALED_PLAYER) and var(C.VAR_JOHTO_A6_B2F_SCENE) == 1, "Lance healed the party and left")
    -- the executive
    setflag(C.FLAG_JOHTO_A6_TRANSMITTER_DOOR_OPEN) -- the password door is open (tested in ja6_base_b3f)
    warp(C.MAP_TEAM_ROCKET_BASE_B2F, 14, 10)
    emu:setKeys(KEY.DOWN); wait(50); emu:setKeys(0)
    shot("ja6_b2f_boss_start")
    local b = 0
    for k = 1, 8 do
        b = b + ja6Mash(30)
        log("after chunk " .. k .. ": " .. where())
        shot("ja6_b2f_boss_chunk" .. k)
    end
    shot("ja6_b2f_boss_after")
    expect(b == 1, "one battle against the executive (" .. b .. ")")
    expect(var(C.VAR_JOHTO_A6_B2F_SCENE) == 2, "now at the Electrodes")
    expect(not flag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED), "base is not cleared yet")
    expect(not flag(C.FLAG_DITTO_RECEIVED_HM09), "no HM09 yet")
    -- the Electrodes
    for i, y in ipairs({5, 7, 9}) do
        warp(C.MAP_TEAM_ROCKET_BASE_B2F, 6, y)
        face(KEY.RIGHT)
        hold(KEY.A, 4); wait(60)
        local bb = ja6Mash(i == 3 and 260 or 30)
        local sp, lvl = ktrEnemy(1)
        log("electrode " .. i .. " battles " .. bb)
        expect(bb == 1, "electrode " .. i .. " fought")
        shot("ja6_b2f_electrode" .. i)
        log("hide flags: " .. tostring(flag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_1)) .. tostring(flag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_2)) .. tostring(flag(C.FLAG_JOHTO_HIDE_TEAM_ROCKET_BASE_B2F_ELECTRODE_3)))
    end
    shot("ja6_b2f_cleared")
    expect(flag(C.FLAG_JOHTO_STORY_ROCKET_BASE_CLEARED) and flag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER), "base cleared flags set")
    expect(flag(C.FLAG_DITTO_RECEIVED_HM09) and hmcount(C.ITEM_HM09) == 1, "HM09 given from Lance")
    expect(flag(C.FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM), "the gym blocker is gone")
    expect(flag(C.FLAG_JOHTO_A6_CAMERAS_OFF), "cameras are off")
end)
