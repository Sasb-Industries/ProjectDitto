-- The Day-Care house on Route 34: the man hands over the ODD EGG once (a baby of Crystal's list, as an egg).
-- A full party sends it on to the incubator or PC instead: tests kinc_6_gifts and kinc_7_gifts_pc.
test(function()
    ja3Ready()
    local BABIES = {C.SPECIES_PICHU, C.SPECIES_CLEFFA, C.SPECIES_IGGLYBUFF, C.SPECIES_SMOOCHUM, C.SPECIES_MAGBY, C.SPECIES_ELEKID, C.SPECIES_TYROGUE}
    warp(C.MAP_DAY_CARE, 3, 6); wait(40)
    shot("ja3_oddegg_inside")
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
    expect(talkto(2, 3), "talked to the man")
    wait(60); shot("ja3_oddegg_offer")
    for _ = 1, 8 do hold(KEY.A, 4); wait(40) end
    advance(120)
    shot("ja3_oddegg_given")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_ODD_EGG) and ka2PartyCount() == 2, "the egg is in the party (" .. ka2PartyCount() .. ")")
    local sp = ka1PartySpecies(2)
    local ok = false
    for _, b in ipairs(BABIES) do if b == sp then ok = true end end
    expect(ok, "it is one of Crystal's seven babies (species " .. tostring(sp) .. ")")
    talkto(2, 3); wait(60); advance(80)
    expect(ka2PartyCount() == 2, "no second egg")
end)
