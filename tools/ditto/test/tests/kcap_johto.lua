-- Badge level cap in Johto: after Morty (Chuck's strongest is 66, cap 81), on a Johto map.
test(function()
    newgame()
    for _, f in ipairs({C.FLAG_BADGE05_GET, C.FLAG_BADGE_KANTO_7_GET, C.FLAG_BADGE_JOHTO_4_GET}) do setflag(f) end
    warp(C.MAP_NEW_BARK_TOWN, 13, 8)
    kcapStep("kcap_johto4", 81)
end)
