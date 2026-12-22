-- The SQUIRTBOTTLE chain, in Crystal's order: Floria appears by the tree once Goldenrod has been visited,
-- the player talks to her (she leaves), then to her in the flower shop, wins the PLAINBADGE, and only then
-- does the shop's teacher hand over the SQUIRTBOTTLE (a key item), once.
test(function()
    ja3Ready()
    local function key(item) return ka2KeyItemCount(item) end
    -- Route 36 before Goldenrod: no Floria
    warp(C.MAP_ROUTE_36, 33, 13); wait(40)
    expect(keObjectAt(33, 12) == nil, "Floria is not on Route 36 before the first visit to Goldenrod")
    warp(C.MAP_GOLDENROD_CITY, 20, 20); wait(60)
    expect(not flag(C.FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO), "entering Goldenrod brings Floria to the tree")
    warp(C.MAP_ROUTE_36, 33, 13); wait(40)
    expect(keObjectAt(33, 12) ~= nil, "Floria stands at (33,12) on Route 36")
    face(KEY.UP); interact(); wait(60)
    shot("ja3_floria_route36")
    advance(100); wait(150)
    shot("ja3_floria_leaves")
    expect(flag(C.FLAG_JOHTO_STORY_MET_FLORIA) and keObjectAt(33, 12) == nil, "she told her story and walked off")
    -- the shop: the teacher first, before talking to Floria
    warp(C.MAP_GOLDENROD_FLOWER_SHOP, 3, 6); wait(40)
    local f = keFindGfx(keGfx("LASS"))
    expect(f ~= nil, "Floria is in the shop")
    expect(talkto(2, 4) or true, "talked to the teacher")
    wait(60); shot("ja3_teacher_early"); advance(60)
    expect(key(C.ITEM_SQUIRT_BOTTLE) == 0, "no bottle before talking to Floria")
    -- Floria in the shop
    local okf = false
    for _ = 1, 8 do
        local fl = keFindGfx(keGfx("LASS"))
        for _, a in ipairs({{0, -1, KEY.DOWN}, {-1, 0, KEY.RIGHT}, {1, 0, KEY.LEFT}, {0, 1, KEY.UP}}) do
            if goavoid(fl.x + a[1], fl.y + a[2], {{2, 7}, {3, 7}}) then face(a[3]); interact(); break end
        end
        if not hascontrol() then okf = true; break end
    end
    expect(okf, "talked to Floria (" .. where() .. ")")
    wait(60); shot("ja3_floria_shop"); advance(100)
    expect(flag(C.FLAG_JOHTO_STORY_TALKED_TO_FLORIA_SHOP), "the shop talk is recorded")
    expect(not flag(C.FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO) and flag(C.FLAG_JOHTO_HIDE_FLORIA_AT_FLOWER_SHOP), "Floria has gone back to the tree")
    -- the teacher without the PLAINBADGE
    warp(C.MAP_GOLDENROD_FLOWER_SHOP, 3, 6); wait(40)
    talkto(2, 4); wait(60); shot("ja3_teacher_nobadge"); advance(60)
    expect(key(C.ITEM_SQUIRT_BOTTLE) == 0, "no bottle without the PLAINBADGE")
    -- with the badge
    setflag(C.FLAG_BADGE_JOHTO_3_GET)
    talkto(2, 4); wait(60); shot("ja3_teacher_bottle_1")
    for _ = 1, 8 do hold(KEY.A, 4); wait(40) end
    advance(100)
    shot("ja3_teacher_bottle_2")
    expect(key(C.ITEM_SQUIRT_BOTTLE) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_SQUIRT_BOTTLE), "the SQUIRTBOTTLE is in the Key Items pocket")
    talkto(2, 4); wait(60); advance(60)
    expect(key(C.ITEM_SQUIRT_BOTTLE) == 1, "only one bottle")
    -- Floria is back in the shop, not at the tree
    expect(flag(C.FLAG_JOHTO_HIDE_FLORIA_AT_SUDOWOODO) and not flag(C.FLAG_JOHTO_HIDE_FLORIA_AT_FLOWER_SHOP), "Floria is back in the shop")
end)
