-- AREA 1: Tuscany of Tuesday (Route 29, (29,12)) stands there on Tuesdays only and gives a SILK SCARF
-- (the substitute for Crystal's PINK BOW) once; the cooltrainer by the gate speaks by the time of day.
test(function()
    ja1Start(1, 12) -- Monday noon
    warp(C.MAP_ROUTE_29, 27, 12)
    wait(40)
    expect(flag(C.FLAG_JOHTO_HIDE_ROUTE_29_TUSCANY_OF_TUESDAY), "Monday: Tuscany is hidden")
    expect(ka1Object(7) == nil, "Monday: no one at (29,12)")
    shot("ja1_r29_1_monday")
    kclkSet(2, 12) -- Tuesday noon
    warp(C.MAP_ROUTE_26, 7, 6); wait(30)
    warp(C.MAP_ROUTE_29, 27, 12)
    wait(40)
    expect(not flag(C.FLAG_JOHTO_HIDE_ROUTE_29_TUSCANY_OF_TUESDAY), "Tuesday: Tuscany is out")
    expect(ka1Object(7) ~= nil, "Tuesday: she stands at (29,12)")
    shot("ja1_r29_2_tuesday")
    expect(talkto(29, 12), "reached Tuscany")
    ja1Mash("ja1_r29_3_gift", 60, 4)
    expect(ja1Count(C.ITEM_SILK_SCARF) == 1, "SILK SCARF given")
    expect(talkto(29, 12), "talk again")
    ja1Mash(nil, 40)
    expect(ja1Count(C.ITEM_SILK_SCARF) == 1, "only once")
    kclkRelease()
end)
