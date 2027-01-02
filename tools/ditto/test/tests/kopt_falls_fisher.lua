-- The Route 27 fisher by Tohjo Falls' west door: however the player first steps away from the door, he
-- says they have come into JOHTO, once; afterwards he speaks of the way back. Then the walk on to NEW
-- BARK (respawn moves there) and back east up the falls.
local function hometown()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    return (emu:read8(sb1 + 0x1C) << 8) | emu:read8(sb1 + 0x1D)
end

local function scene(name)
    wait(40)
    shot("kopt_fisher_" .. name .. "_1")
    local n = 0
    while not hascontrol() do
        hold(KEY.A, 4); wait(45)
        n = n + 1
        if n < 5 then shot(string.format("kopt_fisher_%s_%d", name, n + 1)) end
        if n > 40 then error(name .. ": never ended; " .. where()) end
    end
    wait(20)
    shot("kopt_fisher_" .. name .. "_done")
end

test(function()
    newgame()
    repel(); kjtBeatAll()
    givemon(C.SPECIES_GYARADOS, 100, C.MOVE_SURF, C.MOVE_WATERFALL)
    giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM07)
    setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)

    for _, t in ipairs({{"south", KEY.DOWN, 26, 7}, {"east", KEY.RIGHT, 27, 6}, {"west", KEY.LEFT, 25, 6}}) do
        clearflag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER)
        clearflag(C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN)
        warp(C.MAP_ROUTE_27, 26, 6)
        step(t[2])
        scene(t[1])
        expect(flag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER), t[1] .. ": he spoke")
        expect(at(C.MAP_ROUTE_27, t[3], t[4]), t[1] .. ": the player stands where they stepped (" .. where() .. ")")
        -- and the way back into the cave is clear
        expect(go(26, 6) and pushwarp(KEY.UP) and at(C.MAP_TOHJO_FALLS), t[1] .. ": back into the falls (" .. where() .. ")")
        expect(pushwarp(KEY.DOWN) and at(C.MAP_ROUTE_27) and hascontrol(), t[1] .. ": and out, with no second speech (" .. where() .. ")")
        step(t[2])
        expect(hascontrol(), t[1] .. ": silent the second time")
    end
    expect(hometown() == C.MAP_PLAYERS_HOUSE_1F, "west of the falls the respawn is the house in NEW BARK")

    -- Talked to afterwards: the way back.
    expect(go(27, 9), "walked below him (" .. where() .. ")")
    face(KEY.UP); interact()
    wait(90)
    shot("kopt_fisher_after_1")
    hold(KEY.A, 4); wait(90)
    shot("kopt_fisher_after_2")
    expect(dismiss() > 0, "he speaks afterwards")

    -- A game from before (it saw NEW BARK, never this fisher): no speech.
    clearflag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER)
    setflag(C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN)
    warp(C.MAP_ROUTE_27, 26, 6)
    step(KEY.DOWN)
    expect(hascontrol() and flag(C.FLAG_JOHTO_A1_SEEN_ROUTE27_FISHER), "an older save is left alone")
end)
