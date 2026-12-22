-- Ilex Forest: the path north is shut by a woodcutter at (8,26) until the Farfetch'd has been herded
-- home (Crystal's puzzle: ten spots, the way it runs depends on the way the player faces), then the
-- Charcoal Master thanks the player (SEA INCENSE for CUT), the Kiln folk move back, and the Headbutt guy.
test(function()
    ja2Start()
    ja2BeatMost()
    -- the state the Well rescue leaves
    setflag(C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED)
    clearflag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_APPRENTICE)
    clearflag(C.FLAG_JOHTO_HIDE_ILEX_FOREST_FARFETCHD)
    setflag(C.FLAG_JOHTO_HIDE_CHARCOAL_KILN_FARFETCH_D)
    setflag(C.FLAG_JOHTO_HIDE_CHARCOAL_KILN_APPRENTICE)
    setvar(C.VAR_JOHTO_A2_FARFETCHD_POS, 1)
    warp(C.MAP_ILEX_FOREST, 8, 29)
    shot("ja2_5_forest_south")
    expect(keObjectAt(8, 26) ~= nil, "the woodcutter stands at (8,26)")
    local t = ja2TalkFrom(8, 27, KEY.UP, "ja2_5_blocker")
    expect(ja2Has(t, "CHARCOAL MAN"), "the woodcutter's line (got '" .. t:gsub("\n", " / ") .. "')")
    expect(not kbGo(8, 24, {replans = 3, quiet = true}), "the way north is shut (" .. where() .. ")")
    warp(C.MAP_ILEX_FOREST, 8, 29)
    local m = ja2TalkFrom(7, 29, KEY.UP, "ja2_5_apprentice")   -- (7,28) is the apprentice
    expect(ja2Has(m, "boss"), "the apprentice asks for the FARFETCH'D (got '" .. m:gsub("\n", " / ") .. "')")

    -- herding: spot 1 (14,31) -> 2 (15,25) -> (down) 8 (15,29) -> 9 (10,35) -> (up) 10 (6,28)
    expect(keObjectAt(14, 31) ~= nil, "the FARFETCH'D is at spot 1 (14,31)")
    ja2TalkFrom(14, 32, KEY.UP, "ja2_5_farfetchd_1")
    wait(120)
    expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == 2, "spot 2 (" .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. ")")
    expect(keObjectAt(15, 25) ~= nil, "now at (15,25)")
    ja2TalkFrom(15, 24, KEY.DOWN, nil)     -- facing DOWN: it runs back down
    wait(160)
    expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == 8, "spot 8 (" .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. ")")
    expect(keObjectAt(15, 29) ~= nil, "now at (15,29)")
    ja2TalkFrom(15, 28, KEY.DOWN, nil)     -- default: on to spot 9
    wait(160)
    expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == 9, "spot 9 (" .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. ")")
    expect(keObjectAt(10, 35) ~= nil, "now at (10,35)")
    shot("ja2_5_farfetchd_9")
    ja2TalkFrom(11, 35, KEY.LEFT, nil)     -- facing LEFT: home to the master
    wait(200)
    shot("ja2_5_farfetchd_home")
    expect(var(C.VAR_JOHTO_A2_FARFETCHD_POS) == 10, "spot 10 (" .. var(C.VAR_JOHTO_A2_FARFETCHD_POS) .. ")")
    expect(flag(C.FLAG_JOHTO_A2_HERDED_FARFETCHD), "the quest flag is set")
    expect(keObjectAt(5, 28) ~= nil, "the Charcoal Master appeared at (5,28)")
    expect(keObjectAt(8, 26) == nil, "the woodcutter is gone")
    expect(flag(C.FLAG_JOHTO_HIDE_CHARCOAL_KILN_BOSS), "the Kiln's boss left the Kiln")
    -- the Master
    local mt = ja2TalkFrom(5, 29, KEY.UP, "ja2_5_master")
    expect(ja2Count(C.ITEM_SEA_INCENSE) == 1, "the Charcoal Master gave a SEA INCENSE for CUT")
    expect(flag(C.FLAG_JOHTO_A2_GOT_CUT_GIFT), "gift flag")
    expect(keObjectAt(5, 28) == nil and keObjectAt(7, 28) == nil, "the forest trio went home")
    expect(not flag(C.FLAG_JOHTO_HIDE_CHARCOAL_KILN_APPRENTICE), "the Kiln apprentice is back")
    -- and the way north is open
    expect(jbVia({{8, 28}, {8, 26}}) and kbCut(8, 25) and jbVia({{8, 24}}), "the way north is open once the tree is cut (" .. where() .. ")")
    -- the Kiln
    warp(C.MAP_CHARCOAL_KILN, 3, 5)
    wait(30)
    shot("ja2_5_kiln")
    -- the apprentice wanders a tile either way from (5,3): look for him each time
    local k = ""
    for _ = 1, 6 do
        for y = 2, 4 do
            for x = 4, 6 do
                if ja2Count(C.ITEM_CHARCOAL) == 0 and keObjectAt(x, y) and talkto(x, y) then
                    k = ja2Read("ja2_5_kiln_apprentice", 150)
                end
            end
        end
        if ja2Count(C.ITEM_CHARCOAL) > 0 then break end
    end
    expect(ja2Has(k, "CHARCOAL") or ja2Count(C.ITEM_CHARCOAL) == 1, "apprentice line (got '" .. k:gsub("\n", " / ") .. "')")
    expect(ja2Count(C.ITEM_CHARCOAL) == 1, "the apprentice gave CHARCOAL")
    -- Headbutt TM
    warp(C.MAP_ILEX_FOREST, 15, 15)
    ja2Talk(15, 14, nil)
    expect(ja2Count(C.ITEM_TM56) == 1, "TM56 Headbutt")
    expect(flag(C.FLAG_JOHTO_A2_GOT_HEADBUTT), "headbutt flag")
end)
