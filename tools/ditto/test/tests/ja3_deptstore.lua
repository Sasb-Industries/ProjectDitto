-- Goldenrod Dept. Store: 5F's Sunday lady (TM21 Frustration for a lead with no friendship, once a day,
-- gone on other days), Mike's Abra-for-Machop trade, the 5F clerk's TM shop, the roof sale clerk on
-- Sundays only, and the bike shop (lends the MACH BIKE once to a player with none). The Return branch needs a friendly lead: not driven here.
test(function()
    ja3Ready()
    -- 5F on a Monday: no lady
    kclkSet(1, 12)
    warp(C.MAP_GOLDENROD_DEPT_STORE_5F, 4, 3); wait(40)
    expect(keObjectAt(7, 5) == nil, "no lady on Mondays")
    -- on Sunday she is there
    kclkSet(0, 12)
    warp(C.MAP_GOLDENROD_DEPT_STORE_5F, 4, 3); wait(40)
    expect(keObjectAt(7, 5) ~= nil, "the lady stands at (7,5) on Sundays")
    expect(go(7, 3), "to the counter"); face(KEY.DOWN); interact()
    wait(60); shot("ja3_5f_lady"); advance(150)
    expect(hmcount(C.ITEM_TM21) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_TM27_RETURN), "TM21 Frustration for an unloved lead (" .. hmcount(C.ITEM_TM21) .. ")")
    go(7, 3); face(KEY.DOWN); interact(); wait(60); advance(80)
    expect(hmcount(C.ITEM_TM21) == 1, "only one a day")
    -- the clerk sells his TMs: buy the first (TM13 Ice Beam, 3000)
    expect(go(8, 3), "to the clerk"); face(KEY.DOWN); interact()
    wait(100); hold(KEY.A, 4); wait(100)
    shot("ja3_5f_clerk")                                -- BUY / SELL / QUIT
    hold(KEY.A, 4); wait(150); shot("ja3_5f_stock")     -- the stock
    local had = hmcount(C.ITEM_TM13)
    hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(300) -- TM13, one of it
    hold(KEY.A, 4); wait(200); shot("ja3_5f_bought")    -- YES
    expect(hmcount(C.ITEM_TM13) == had + 1, "TM13 bought at Goldenrod (" .. hmcount(C.ITEM_TM13) .. ")")
    hold(KEY.A, 4); wait(100)
    for _ = 1, 3 do hold(KEY.B, 4); wait(200) end
    shot("ja3_5f_leaving")
    advance(60)
    expect(hascontrol(), "out of the shop")
    -- Mike
    givemon(C.SPECIES_ABRA, 20, C.MOVE_TELEPORT)
    expect(talkto(6, 3), "talked to Mike")
    wait(60); shot("ja3_5f_mike")
    -- decline with B
    hold(KEY.A, 4); wait(80); hold(KEY.B, 4); wait(60); advance(150)
    expect(hascontrol() and not flag(C.FLAG_JOHTO_STORY_TRADED_WITH_MIKE), "declining leaves the trade open")
    -- and now trade for real: YES, pick the ABRA (third in the party)
    expect(talkto(6, 3), "talked to Mike again")
    wait(60); hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(200)
    shot("ja3_5f_mike_party")
    hold(KEY.DOWN, 4); wait(16); hold(KEY.DOWN, 4); wait(16); hold(KEY.A, 4); wait(60)
    shot("ja3_5f_mike_confirm")
    for _ = 1, 30 do hold(KEY.A, 4); wait(70) end
    wait(200); advance(100)
    expect(flag(C.FLAG_JOHTO_STORY_TRADED_WITH_MIKE), "the trade happened")
    expect(ka1PartySpecies(3) == C.SPECIES_MACHOP, "the third Pokémon is now a Machop (" .. tostring(ka1PartySpecies(3)) .. ")")
    shot("ja3_5f_mike_done")
    -- roof: sale clerk only on Sundays
    warp(C.MAP_GOLDENROD_DEPT_STORE_ROOF, 5, 6); wait(40)
    expect(keObjectAt(1, 4) ~= nil, "the sale clerk is on the roof on Sunday")
    kclkSet(3, 12)
    warp(C.MAP_GOLDENROD_DEPT_STORE_ROOF, 5, 6); wait(40)
    expect(keObjectAt(1, 4) == nil, "no sale clerk on Wednesday")
    shot("ja3_roof_weekday")
    -- bike shop: a player with a bike only gets talk
    warp(C.MAP_GOLDENROD_BIKE_SHOP, 5, 5); wait(40)
    expect(go(5, 2), "to the counter"); face(KEY.RIGHT); interact()
    wait(60); shot("ja3_bike")
    for _ = 1, 10 do hold(KEY.A, 4); wait(80) end
    advance(100)
    expect(ka2KeyItemCount(C.ITEM_MACH_BIKE) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_BIKE_FROM_SHOP), "a player with no bike is lent the MACH BIKE")
    face(KEY.RIGHT); interact(); wait(60); advance(100)
    expect(ka2KeyItemCount(C.ITEM_MACH_BIKE) == 1, "only one bike")
end)
