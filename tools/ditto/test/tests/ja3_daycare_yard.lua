-- Route 34's yard: with an egg waiting (FLAG_PENDING_DAYCARE_EGG) the Day-Care man stands outside; he
-- leaves the house empty. Refusing the egg twice makes him keep it, clears the flag and sends him back in.
test(function()
    ja3Ready()
    warp(C.MAP_ROUTE_34, 15, 18); wait(40)
    expect(keObjectAt(15, 16) == nil, "no man outside with no egg waiting")
    setflag(C.FLAG_PENDING_DAYCARE_EGG)
    warp(C.MAP_ROUTE_34, 15, 18); wait(40)
    shot("ja3_yard_man")
    expect(keObjectAt(15, 16) ~= nil, "the man stands at (15,16) with an egg waiting")
    expect(talkto(15, 16), "talked to him")
    wait(60)
    advance(60) -- the egg offer; then NO to both questions
    for _ = 1, 2 do hold(KEY.B, 4); wait(60); advance(30) end
    wait(60); advance(60)
    for _ = 1, 20 do if not flag(C.FLAG_PENDING_DAYCARE_EGG) then break end wait(20) end
    expect(not flag(C.FLAG_PENDING_DAYCARE_EGG), "the egg was refused, flag cleared")
    wait(150)
    shot("ja3_yard_man_gone")
    expect(keObjectAt(15, 16) == nil and flag(C.FLAG_JOHTO_HIDE_DAY_CARE_MAN_ON_ROUTE_34), "he walked back inside")
    clearflag(C.FLAG_PENDING_DAYCARE_EGG)
    warp(C.MAP_DAY_CARE, 3, 6); wait(40)
    expect(keObjectAt(2, 3) ~= nil, "he is back in the house")
end)
