-- BYPASS 4, CLOSED 2026-12-20 (as a consequence of kbypass_3 and kbypass_5): Route 8's cut
-- trees (47,12), (33,15) and the east-west Underground Path used to take the player from
-- Lavender to Celadon around Saffron, but Lavender could be reached at once. Now Lavender is
-- reached only by Route 9 (the camper) or by Route 12's pier (the Snorlax and the net line),
-- so no extra blocker stands on Route 8. This test checks the last way in from Route 11:
-- Route 12's west road ends beside the sleeping Snorlax, and from there neither the water
-- north to Lavender nor the pier south is reachable with Surf.
test(function()
    kbStart()
    warp(C.MAP_ROUTE12, 8, 70)
    local sn = keObjectAt(14, 70)
    expect(sn ~= nil and sn.gid == keGfx("KANTO_SNORLAX"), "the Snorlax sleeps at (14,70)")
    expect(kbGo(13, 70), "walked the west road to the pad (" .. where() .. ")")
    shot("kbypass_4_west_road")
    expect(not kbGo(14, 66, {replans = 20, quiet = true}), "no way north from the west road to the pier above the Snorlax (" .. where() .. ")")
    expect(not kbGo(14, 73, {replans = 20, quiet = true}), "no way south to the pier below it (" .. where() .. ")")
    local x, y = pos()
    expect(map() == C.MAP_ROUTE12 and y >= 69 and y <= 70, "still on the road (" .. x .. "," .. y .. ")")
end)
