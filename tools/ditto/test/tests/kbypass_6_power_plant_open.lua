-- Route 10's water channel (x = 19-21) leads to the Power Plant and nowhere else. It is open as soon
-- as Route 9 is, with the Thunder Badge (Sasha, 2026-12-29; three boats closed it until the Soul Badge).
test(function()
    kbStart()
    setflag(C.FLAG_BADGE_KANTO_1_GET); setflag(C.FLAG_BADGE_KANTO_2_GET); setflag(C.FLAG_BADGE_KANTO_3_GET)
    warp(C.MAP_ROUTE10, 17, 6)
    expect(kbGo(20, 29), "surfed down the channel (" .. where() .. ")")
    for x = 19, 21 do expect(objat(x, 30) == nil, "no boat at (" .. x .. ",30)") end
    expect(kbGo(20, 33), "surfed past row 30 (" .. where() .. ")")
    shot("kbypass_6_open")
end)
