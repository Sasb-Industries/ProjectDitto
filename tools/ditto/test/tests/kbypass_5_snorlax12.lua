-- BYPASS 5 (documents CURRENT behaviour; if Sasha closes this bypass, invert or remove it):
-- on Route 12 the sleeping Snorlax at (14,70) blocks the pier, but Surf takes the player
-- off the pier, round it through the water and back onto the pier south of it, with no
-- Poke Flute and no Kanto badge.
test(function()
    kbStart()
    warp(C.MAP_ROUTE12, 14, 66)
    local sn = keObjectAt(14, 70)
    expect(sn ~= nil and sn.gid == keGfx("KANTO_SNORLAX"), "the Snorlax sleeps at (14,70)")
    walk(KEY.DOWN, 12)
    local x, y = pos()
    expect(y == 69 and not surfing(), "walking straight down the pier stops in front of it at (14,69) (" .. where() .. ")")
    shot("kbypass_5_snorlax_blocked")
    expect(kbGo(14, 66), "back at the pier's north part (" .. where() .. ")")
    expect(kbGo(14, 73, {replans = 40}), "surfed round the Snorlax and landed on the pier south of it (" .. where() .. ")")
    expect(not surfing(), "on foot on the pier")
    shot("kbypass_5_south_of_snorlax")
    local x2, y2 = pos()
    expect(x2 == 14 and y2 == 73 and keObjectAt(14, 70) ~= nil, "Snorlax still asleep behind the player; at (" .. x2 .. "," .. y2 .. ")")
end)
