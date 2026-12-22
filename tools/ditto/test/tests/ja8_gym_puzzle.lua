-- Blackthorn Gym: the three 2F boulders are pushed down their holes with real inputs, and each fills
-- the lava on 1F; then Clair can be reached on foot from the gym door.
test(function()
    ja8Ready()
    local G1, G2 = C.MAP_BLACKTHORN_GYM_1F, C.MAP_BLACKTHORN_GYM_2F
    -- Clair's room is on the far side of 2F: the 1F ladder at (7,9) comes down beside it
    warp(G1, 7, 9); wait(30)
    expect(not kbGo(5, 4, {replans = 8, quiet = true}), "Clair cannot be reached before the boulders fall")
    shot("ja8_gym1f_before")
    warp(G2, 1, 7); wait(30)
    if not ja8Route("DDRRDDDDRRRUUUUUULUUUUUUrRrRrRd", "gym boulder 1") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_1), "gym boulder 1 fell (" .. where() .. ")")
    shot("ja8_gym2f_fell_1")
    warp(G2, 1, 7); wait(30)
    if not ja8Route("UUURRuUuULdDd", "gym boulder 2") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_2), "gym boulder 2 fell (" .. where() .. ")")
    shot("ja8_gym2f_fell_2")
    warp(G2, 1, 7); wait(30)
    if not ja8Route("DDRRDDDDRRRRRdDdDdDLDLuUuUuUuUuUuUuUuUuULUrRr", "gym boulder 3") then return end
    wait(60); advance(20)
    expect(flag(C.FLAG_JOHTO_HIDE_BOULDER_IN_BLACKTHORN_GYM_3), "gym boulder 3 fell (" .. where() .. ")")
    shot("ja8_gym2f_fell_3")
    warp(G2, 1, 7); wait(30)
    kbGo(7, 9, {replans = 60, quiet = true})
    wait(200)
    expect(map() == G1, "walked across 2F and down the ladder to 1F (" .. where() .. ")")
    shot("ja8_gym1f_after")
    expect(kbGo(5, 4, {replans = 60}), "walked to Clair over the fallen boulders (" .. where() .. ")")
    shot("ja8_gym1f_at_clair")
end)
