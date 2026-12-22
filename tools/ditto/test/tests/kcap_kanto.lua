-- Badge level cap in Kanto: after Misty (Surge's strongest is 42, cap 52), on a Kanto map.
test(function()
    newgame()
    for _, f in ipairs({C.FLAG_BADGE05_GET, C.FLAG_BADGE_KANTO_1_GET, C.FLAG_BADGE_KANTO_2_GET}) do setflag(f) end
    warp(C.MAP_ROUTE1, 12, 20)
    kcapStep("kcap_kanto2", 52)
end)
