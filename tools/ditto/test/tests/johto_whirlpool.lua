-- HM09 Whirlpool: the Mahogany giver hands it over once; a whirlpool only hints without the
-- GLACIERBADGE, clears with it, lets the player surf through, and is back after reloading.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL)
    setflag(C.FLAG_BADGE05_GET)

    -- The giver, beside Mahogany's souvenir shop.
    warp(C.MAP_MAHOGANY_TOWN, 13, 9)
    face(KEY.UP); interact()
    shot("johto_whirlpool_giver")
    dismiss()
    expect(flag(C.FLAG_DITTO_RECEIVED_HM09), "the Mahogany giver gives HM09")
    interact(); local n = dismiss()
    shot("johto_whirlpool_giver_again")
    expect(n > 0 and n < 14, "a second talk only explains it (" .. n .. " presses)")
    -- Only one HM09: the giver's check uses checkitem, so a second copy would show as 2.
    -- (No helper reads bag quantities; the flag above plus the short second talk are the check.)

    -- Route 27's whirlpool at (66,14), between rocks. Surf from (61,12).
    warp(C.MAP_ROUTE_27, 61, 12)
    expect(startsurf(KEY.RIGHT), "surfing on Route 27 (" .. where() .. ")")
    expect(go(66, 15), "surfed up to the whirlpool from the south (" .. where() .. ")")
    face(KEY.UP)
    expect(metatile(66, 14) == 9, "the whirlpool is at (66,14) (metatile " .. metatile(66, 14) .. ")")
    expect(not step(KEY.UP), "it blocks the way north")

    -- No badge: only the hint.
    interact()
    shot("johto_whirlpool_hint")
    expect(dismiss() > 0, "without the GLACIERBADGE the whirlpool shows a hint")
    expect(metatile(66, 14) == 9, "and stays")

    -- Badge and HM09 (the Gyarados can learn Whirlpool without knowing it).
    setflag(C.FLAG_BADGE_JOHTO_7_GET)
    interact()
    shot("johto_whirlpool_prompt")
    for _ = 1, 10 do
        if metatile(66, 14) ~= 9 then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); dismiss()
    shot("johto_whirlpool_cleared")
    expect(metatile(66, 14) == 11, "Whirlpool clears it to plain water (metatile " .. metatile(66, 14) .. ")")
    expect(step(KEY.UP) and at(C.MAP_ROUTE_27, 66, 14), "and the player surfs onto it (" .. where() .. ")")
    expect(step(KEY.UP) and at(C.MAP_ROUTE_27, 66, 13), "and through it (" .. where() .. ")")

    -- Leave and come back: the whirlpool is back, as in Crystal.
    warp(C.MAP_NEW_BARK_TOWN, 10, 9)
    warp(C.MAP_ROUTE_27, 61, 12)
    expect(metatile(66, 14) == 9, "after reloading the map the whirlpool is back (metatile " .. metatile(66, 14) .. ")")
end)
