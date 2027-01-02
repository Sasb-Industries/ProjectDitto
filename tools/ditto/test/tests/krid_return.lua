-- Back in Hoenn for the last leg: a blackout right after the return, before any Center, and the
-- Johto arrival by the League gate with a save on arrival.
test(function()
    krlStart()
    kphArrive() -- Kanto by sea: home is the Pallet house
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    warp(C.MAP_TIDAL_HOLLOW_EAST, 16, 20)
    local m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_ROUTE135) and flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "back in Hoenn (" .. where() .. ")")
    wait(60)
    kclkSet(1, 12)
    kridSaveContinue("krid_return_route135")
    kridLoseWild("krid_return_blackout")
    expect(map() == C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F or map() == C.MAP_PALLET_TOWN, "woke at home in Pallet (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_RAILWAY_OPEN) and flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "the story flags stayed")

    warp(C.MAP_ROUTE_26, 7, 6)
    wait(60)
    kridSaveContinue("krid_return_route26")
    kridLoseWild("krid_return_johto_blackout")
    -- Route 26 is still on the KANTO side of Tohjo Falls: home stays where it was
    expect(map() == C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F or map() == C.MAP_PALLET_TOWN, "woke in Pallet (" .. where() .. ")")
    kclkRelease()
end)
