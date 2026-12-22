-- Johto field obstacles: the Ilex Forest cut tree and Route 29's headbutt trees.
test(function()
    newgame()
    givemon(C.SPECIES_FARFETCHD, 100, C.MOVE_CUT, C.MOVE_FLY)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02) -- a field move needs its HM in the bag

    -- Ilex Forest cut tree at (8,25), approached from (8,26).
    warp(C.MAP_ILEX_FOREST, 8, 26)
    face(KEY.UP)
    expect(not step(KEY.UP), "the Ilex Forest cut tree blocks (8,25)")
    interact()
    shot("johto_cut_nobadge")
    expect(dismiss() > 0, "without the badge the tree only shows its hint")
    expect(not step(KEY.UP), "and still blocks")
    setflag(C.FLAG_BADGE01_GET)
    face(KEY.UP); interact()
    shot("johto_cut_prompt")
    hold(KEY.A, 4); wait(60) -- YES
    for _ = 1, 10 do if incontrol() then break end; hold(KEY.A, 4); wait(60) end
    wait(60)
    shot("johto_cut_done")
    expect(step(KEY.UP) and at(C.MAP_ILEX_FOREST, 8, 25), "after Cut the player walks through (" .. where() .. ")")
    warp(C.MAP_AZALEA_TOWN, 15, 10)
    warp(C.MAP_ILEX_FOREST, 8, 26)
    face(KEY.UP)
    expect(step(KEY.UP), "the cut tree stays gone after leaving the forest")

    -- Route 29 headbutt tree at (19,2), from (19,3). First with nobody who knows Headbutt.
    warp(C.MAP_ROUTE_29, 19, 3)
    face(KEY.UP); interact()
    shot("johto_headbutt_nomon")
    expect(dismiss() > 0, "a headbutt tree hints when no party Pokemon knows Headbutt")

    clearflag(C.FLAG_BADGE01_GET)
    givemon(C.SPECIES_GEODUDE, 10, C.MOVE_HEADBUTT)
    local battles, nothing = 0, 0
    local trees = {{19, 3, KEY.UP}, {20, 3, KEY.UP}, {21, 3, KEY.UP}, {18, 2, KEY.RIGHT}}
    for i = 1, 8 do
        local t = trees[(i - 1) % #trees + 1]
        warp(C.MAP_ROUTE_29, t[1], t[2])
        face(t[3]); interact()
        if i == 1 then shot("johto_headbutt_prompt") end
        wait(300) -- the question prints slowly; an early A only finishes the text
        if i == 1 then shot("johto_headbutt_prompt") end
        hold(KEY.A, 4) -- YES
        wait(400) -- "... did a HEADBUTT!", the shake, then "Nope" or a battle
        if i <= 2 then shot("johto_headbutt_after_" .. i) end
        -- Either "Nope. Nothing..." (text) or a wild battle.
        local m0 = map()
        local texts = 0
        for _ = 1, 8 do
            if incontrol() then break end
            hold(KEY.B, 4); wait(30); texts = texts + 1
        end
        if incontrol() and texts > 0 then
            nothing = nothing + 1
        else
            battles = battles + 1
            shot("johto_headbutt_battle_" .. battles)
            expect(fleebattle(), "ran from the headbutt battle (" .. where() .. ")")
            expect(at(C.MAP_ROUTE_29, t[1], t[2]), "and is back beside the tree (" .. where() .. ")")
        end
    end
    log("headbutt: " .. battles .. " battles, " .. nothing .. " nothing")
    expect(battles + nothing == 8, "every headbutt ended in a battle or 'nothing'")
    expect(battles > 0, "at least one headbutt shook out a wild Pokemon (" .. battles .. " battles, " .. nothing .. " nothing)")
end)
