-- Kurt after the Well: his LURE BALL thank-you once, then an Apricorn becomes its ball at once
-- (he asks colour by colour; the player holds a red and a blue one and picks the blue).
test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED)
    clearflag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1)
    warp(C.MAP_KURTS_HOUSE, 3, 4)
    expect(go(3, 3), "next to Kurt")
    face(KEY.UP); interact()
    wait(60); shot("ja2_4_kurt_thanks")
    for _ = 1, 30 do
        if ja2Count(C.ITEM_LURE_BALL) > 0 then break end
        hold(KEY.A, 4); wait(60)
    end
    expect(ja2Count(C.ITEM_LURE_BALL) == 1, "Kurt gave a LURE BALL")
    dismiss()
    expect(flag(C.FLAG_JOHTO_A2_KURT_GAVE_LURE_BALL), "the flag is set")
    -- second talk, no Apricorns: he explains and that is all
    face(KEY.UP); interact()
    local t = ja2Read("ja2_4_kurt_apricorns")
    expect(ja2Has(t, "APRICORN"), "Kurt explains APRICORNS (got '" .. t:gsub("\n", " / ") .. "')")
    expect(ja2Count(C.ITEM_LURE_BALL) == 1, "no second LURE BALL")
    -- with a red and a blue Apricorn: decline red, accept blue
    giveitem(C.ITEM_RED_APRICORN, 1); giveitem(C.ITEM_BLUE_APRICORN, 2)
    face(KEY.UP); interact()
    for i = 1, 8 do
        wait(60)
        if ja2Has(keMessage(), "RED APRICORN") then break end
        hold(KEY.A, 4); wait(40)
    end
    wait(220); shot("ja2_4_kurt_asks_red")
    hold(KEY.B, 4); wait(60)    -- NO to the red one
    wait(240); shot("ja2_4_kurt_asks_blue")
    hold(KEY.A, 4); wait(60)    -- YES to the blue one
    dismiss()
    expect(ja2Count(C.ITEM_LURE_BALL) == 2, "the BLUE APRICORN became a LURE BALL at once (balls: " .. ja2Count(C.ITEM_LURE_BALL) .. ")")
    expect(ja2Count(C.ITEM_BLUE_APRICORN) == 1, "one blue Apricorn left")
    expect(ja2Count(C.ITEM_RED_APRICORN) == 1, "the red Apricorn was kept")
    shot("ja2_4_kurt_done")
    -- granddaughter: the Slowpoke are back
    local g = ja2Talk(5, 3, "ja2_4_granddaughter")
    expect(ja2Has(g, "SLOWPOKE") or ja2Has(g, "back"), "the granddaughter's line (got '" .. g:gsub("\n", " / ") .. "')")
end)
