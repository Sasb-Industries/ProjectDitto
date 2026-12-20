-- Kanto items from FireRed: the ETHER item ball on Route 2 is picked up, gone, and still
-- gone after leaving the map and coming back; the hidden MAX ETHER in Vermilion City (by
-- the gym's tree) is found once.
test(function()
    newgame()
    keBeatKantoTrainers()

    -- Item ball: Route 2 at (17,54).
    warp(C.MAP_ROUTE2, 17, 57)
    shot("kanto_events_item_ball_before")
    expect(keObjectAt(17, 54) ~= nil, "the item ball is on Route 2 at (17,54)")
    local before = keBagCount(C.ITEM_ETHER)
    expect(talkto(17, 54) and not hascontrol(), "picked up the item ball (" .. where() .. ")")
    shot("kanto_events_item_ball_found")
    local text = keMessage()
    expect(dismiss() > 0 and keBagCount(C.ITEM_ETHER) == before + 1, "the ETHER is in the bag (" .. keBagCount(C.ITEM_ETHER) .. ")")
    expect(keObjectAt(17, 54) == nil and flag(C.FLAG_KANTO_ITEM_ROUTE2_ETHER), "the ball is gone and its flag set")
    warp(C.MAP_VIRIDIAN_CITY, 26, 27)
    warp(C.MAP_ROUTE2, 17, 57); wait(30)
    shot("kanto_events_item_ball_after")
    expect(keObjectAt(17, 54) == nil, "the ball is still gone after coming back")

    -- Hidden item: Vermilion City at (14,11).
    before = keBagCount(C.ITEM_MAX_ETHER)
    warp(C.MAP_VERMILION_CITY, 15, 7)
    local found = false
    for _, a in ipairs({{14, 12, KEY.UP}, {13, 11, KEY.RIGHT}, {15, 11, KEY.LEFT}, {14, 10, KEY.DOWN}}) do
        if keCheckFrom(a[1], a[2], a[3]) then found = true; break end
    end
    expect(found and not hascontrol(), "found the hidden item (" .. where() .. ")")
    shot("kanto_events_hidden_item")
    dismiss()
    expect(keBagCount(C.ITEM_MAX_ETHER) == before + 1 and flag(C.FLAG_KANTO_HIDDEN_ITEM_VERMILION_CITY_MAX_ETHER),
        "the MAX ETHER is in the bag (" .. keBagCount(C.ITEM_MAX_ETHER) .. ") and its flag set")
    interact()
    expect(dismiss() == 0 and keBagCount(C.ITEM_MAX_ETHER) == before + 1, "a second look finds nothing")
end)
