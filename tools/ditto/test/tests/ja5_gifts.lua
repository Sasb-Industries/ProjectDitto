-- Area 5 gift NPCs: Strength sailor, Good Rod guru, Monica of Monday (clock pinned), friendship checker.
test(function()
    ja5Ready()

    -- ---- Monica: only on Mondays
    kclkSet(2, 12)
    warp(C.MAP_ROUTE_40, 8, 12); wait(40)
    local bgid = keGfx("BEAUTY")
    expect(keFindGfx(bgid) == nil or not ja5Here(8, 10), "Monica is not on Route 40 on a Tuesday")
    kclkSet(1, 12)
    warp(C.MAP_ROUTE_40, 8, 12); wait(40)
    shot("ja5_gifts_monica_monday")
    expect(ja5Here(8, 10), "Monica is on Route 40 on a Monday")
    expect(keTalkToGfx(bgid), "talked to Monica")
    wait(30); shot("ja5_gifts_monica_1")
    advance(80)
    expect(ja5Count(C.ITEM_SHARP_BEAK) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_SHARP_BEAK), "Monica gave the SHARP BEAK")
    expect(keTalkToGfx(bgid), "talked to Monica again")
    advance(60)
    expect(ja5Count(C.ITEM_SHARP_BEAK) == 1, "only one SHARP BEAK")
    shot("ja5_gifts_monica_2")
    kclkRelease()

    -- ---- the Cafe sailor: a BLACK BELT instead of HM Strength, once
    warp(C.MAP_OLIVINE_CAFE, 4, 5); wait(30)
    local sg = keGfx("SAILOR")
    expect(keTalkToGfx(sg), "talked to the Strength sailor")
    wait(30); shot("ja5_gifts_sailor_1")
    advance(80)
    expect(ja5Count(C.ITEM_BLACK_BELT) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_STRENGTH_SUBSTITUTE), "the BLACK BELT was given")
    expect(keTalkToGfx(sg), "talked to him again")
    advance(60)
    expect(ja5Count(C.ITEM_BLACK_BELT) == 1, "only one BLACK BELT")

    -- ---- the Good Rod guru: a rod to a player with none, NET BALLs to one who has a rod
    warp(C.MAP_OLIVINE_GOOD_ROD_HOUSE, 2, 5); wait(30)
    local fg = keGfx("KANTO_FISHER")
    expect(keTalkToGfx(fg), "talked to the Good Rod guru")
    wait(30); shot("ja5_gifts_rod_1")
    for _ = 1, 40 do hold(KEY.A, 4); wait(30); if hascontrol() then break end end  -- YES/NO defaults to YES
    wait(30)
    shot("ja5_gifts_rod_2")
    local gotRod = ja5Count(C.ITEM_GOOD_ROD) == 1 and ja5Count(C.ITEM_NET_BALL) == 0
    local gotNets = ja5Count(C.ITEM_NET_BALL) == 10 and ja5Count(C.ITEM_GOOD_ROD) == 0
    expect(gotRod or gotNets, "the guru gave a GOOD ROD or NET BALLs (rod " .. ja5Count(C.ITEM_GOOD_ROD) .. ", nets " .. ja5Count(C.ITEM_NET_BALL) .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_GOOD_ROD_GIFT), "the guru's flag is set")

    -- ---- friendship checker
    warp(C.MAP_OLIVINE_POKECENTER_1F, 8, 6); wait(30)
    expect(keTalkToGfx(fg), "talked to the friendship checker")
    wait(30); shot("ja5_gifts_happy")
    expect(keMessage() ~= "", "the friendship checker says something (" .. ja5Msg() .. ")")
    advance(40)
end)
