-- Closed 2026-12-20 (new): Route 10's water channel (x = 19-21) is the only way from Route 10's
-- north half to the Power Plant side with Surf, and also skips Rock Tunnel. Three boats at
-- (19,30), (20,30), (21,30) close it until the Soul Badge (FireRed's Surf comes with it).
test(function()
    kbStart()
    warp(C.MAP_ROUTE10, 17, 6)
    expect(kbGo(20, 29), "surfed down the channel to the boats (" .. where() .. ")")
    for x = 19, 21 do expect(objat(x, 30) ~= nil, "a boat at (" .. x .. ",30)") end
    expect(surfing(), "still surfing")
    face(KEY.DOWN); step(KEY.DOWN); step(KEY.DOWN)
    local x, y = pos()
    expect(y == 29, "the boats stop the player at y=29 (" .. x .. "," .. y .. ")")
    interact()
    local msg = keMessage()
    expect(msg:find("current"), "the boat's sign mentions the current: " .. msg)
    wait(200); shot("kbypass_6_boats")
    press(KEY.A, 1, 10); wait(200); shot("kbypass_6_boats_2")
    dismiss()
    expect(not kbGo(20, 33, {replans = 20, quiet = true}), "no way past them (" .. where() .. ")")
    -- the Soul Badge lifts them
    setflag(C.FLAG_BADGE_KANTO_5_GET)
    warp(C.MAP_ROUTE10, 17, 6)
    expect(kbGo(20, 33), "surfed past row 30 (" .. where() .. ")")
    shot("kbypass_6_open")
end)
