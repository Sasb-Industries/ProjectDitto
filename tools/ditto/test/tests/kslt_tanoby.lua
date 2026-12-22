-- The Tanoby Key: seven boulders onto seven switches, real pushes; then the ruins light up.
test(function()
    ksltReady()
    warp(C.MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, 6, 8)
    wait(60); shot("kslt_chamber_dark")
    setflag(C.FLAG_SYS_USE_STRENGTH)
    warp(C.MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY, 7, 12)
    setflag(C.FLAG_SYS_USE_STRENGTH)
    local keys = {L = KEY.LEFT, R = KEY.RIGHT, U = KEY.UP, D = KEY.DOWN}
    local paths = {
        "LLUUUURURU!UU!UU!UU!", "RRDDL!LDLU!UU!RRUULL!LL!LL!", "LDDR!RDRU!UU!LLUURR!RR!RR!",
        "LDDDDDDL!UURRDDDDLLLLUU!UU!", "RRUURRDL!DDDLLLLUURRU!UU!UU!URUL!LL!",
        "DDDDLLUR!DRRU!UU!UU!ULUR!RR!", "DDDDR!LLDDRRRRUU!UU!",
    }
    for i, path in ipairs(paths) do
        local n = 1
        while n <= #path do
            local k, push = path:sub(n, n), path:sub(n + 1, n + 1) == "!"
            if push then expect(ksltPush(keys[k]), "push " .. i .. " at " .. n .. " (" .. where() .. ")"); n = n + 2
            else expect(step(keys[k]), "walk " .. i .. " at " .. n .. " (" .. where() .. ")"); n = n + 1 end
        end
        wait(150)
        if i < 7 then expect(hascontrol(), "switch " .. i .. " done") end
        if i == 3 then shot("kslt_tanoby_mid") end
    end
    wait(100); shot("kslt_tanoby_solved")
    ksltPlay()
    expect(flag(C.FLAG_KANTO_STORY_UNLOCKED_TANOBY), "solved (" .. where() .. ")")
    warp(C.MAP_SEVEN_ISLAND_SEVAULT_CANYON_TANOBY_KEY, 7, 12)
    wait(30); shot("kslt_tanoby_again")
    warp(C.MAP_SEVEN_ISLAND_TANOBY_RUINS_MONEAN_CHAMBER, 6, 8)
    wait(60); shot("kslt_chamber_lit")
end)
