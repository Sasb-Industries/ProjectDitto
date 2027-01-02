-- Area 4: Bill's Time Capsule scene in Ecruteak's Pokemon Center, then the EEVEE at his Goldenrod house.
test(function()
    ja4Ready()
    -- before: Bill is not at home, his mum says he was called to Ecruteak
    warp(C.MAP_BILLS_FAMILYS_HOUSE, 5, 4)
    expect(not ja4Here(2, 3), "Bill is not home before the scene")
    warp(C.MAP_ECRUTEAK_POKECENTER_1F, 3, 7)
    wait(150); shot("ja4_bill_scene_1")
    local t = ja4Read("ja4_bill_scene_2", 80)
    expect(ja4Has(t, "link") and ja4Has(t, "Buh-bye") and not ja4Has(t, "TIME CAPSULE"), "Bill's speech (" .. t .. ")")
    wait(30); shot("ja4_bill_scene_after")
    expect(flag(C.FLAG_JOHTO_STORY_BILL_SCENE_DONE), "scene done")
    expect(not flag(C.FLAG_JOHTO_HIDE_MET_BILL) and flag(C.FLAG_JOHTO_HIDE_ECRUTEAK_POKE_CENTER_BILL), "Bill moved home")
    expect(hascontrol() and not ja4Here(3, 3) and not ja4Here(4, 7), "Bill gone, control back (" .. where() .. ")")
    warp(C.MAP_ECRUTEAK_CITY, 20, 21)
    warp(C.MAP_ECRUTEAK_POKECENTER_1F, 4, 7); wait(120)
    expect(hascontrol() and not ja4Here(3, 3), "the scene does not repeat (" .. where() .. ")")

    warp(C.MAP_BILLS_FAMILYS_HOUSE, 3, 3); face(KEY.LEFT)
    expect(ja4Here(2, 3), "Bill is home")
    -- refuse: B turns the pages and answers NO at the yes/no box
    hold(KEY.A, 4); wait(60)
    dismiss()
    t = ja4Msg()
    expect(ja4Has(t, "Now what to do") and not flag(C.FLAG_JOHTO_STORY_GOT_EEVEE), "refused (" .. t .. ")")
    local n = ja1PartyCount()
    t = ja4Talk("ja4_bill_give")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_EEVEE) and ja1PartyCount() == n + 1, "EEVEE joins")
    local p = sym("gPlayerParty") + n * 100
    expect(emu:read8(p + 84) == 60, "EEVEE at level 60 (" .. emu:read8(p + 84) .. ")")
    t = ja4Talk("ja4_bill_after")
    expect(ja4Has(t, "goof off") and ja1PartyCount() == n + 1, "only once (" .. t .. ")")

    warp(C.MAP_BILLS_FAMILYS_HOUSE, 5, 4); wait(10)
    warp(C.MAP_BILLS_FAMILYS_HOUSE, 6, 3); face(KEY.LEFT)
    t = ja4Talk("ja4_bill_mum")
    expect(ja4Has(t, "POKéMANIAC"), "mum after meeting him (" .. t .. ")")
    -- a full party is refused
    clearflag(C.FLAG_JOHTO_STORY_GOT_EEVEE)
    while ja1PartyCount() < 6 do givemon(C.SPECIES_PIDGEY, 5) end
    warp(C.MAP_BILLS_FAMILYS_HOUSE, 3, 3); face(KEY.LEFT)
    t = ja4Talk()
    expect(ja4Has(t, "can't carry any more") and not flag(C.FLAG_JOHTO_STORY_GOT_EEVEE), "full party (" .. t .. ")")
end)
