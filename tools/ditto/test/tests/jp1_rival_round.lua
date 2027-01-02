-- AREA 1: SILVER at Cherrygrove when the Guide Gent's tour was never taken: coming from the north
-- trigger, his way out goes round the old man instead of through him.
test(function()
    ja1Start()
    setvar(C.VAR_JOHTO_A1_PROGRESS, 4)
    setvar(C.VAR_JOHTO_STARTER, C.SPECIES_CHIKORITA)
    warp(C.MAP_CHERRYGROVE_CITY, 34, 6)
    wait(30)
    expect(ka1Object(1) ~= nil, "the Gent is in the street")
    step(KEY.LEFT)
    wait(30)
    local n = 0
    while not ktrInBattle() and n < 60 do hold(KEY.A, 4); wait(16); n = n + 1 end
    expect(ktrInBattle(), "the battle began")
    while ktrInBattle() do hold(KEY.A, 4); wait(16) end
    n = 0
    while not hascontrol() and n < 200 do
        hold(KEY.A, 4)
        for i = 1, 3 do
            wait(6)
            local rx, ry = ka1Object(2)
            if rx and rx <= 33 and n % 2 == 0 then shot("jp1_rr_" .. n .. "_" .. i) end
        end
        n = n + 1
    end
    wait(30)
    expect(flag(C.FLAG_JOHTO_A1_BEAT_CHERRYGROVE_RIVAL), "done")
    expect(ka1Object(2) == nil, "SILVER has gone")
    local gx, gy = ka1Object(1)
    expect(gx == 32 and gy == 6, "the Gent did not move")
end)
