-- Area 1, the Team Rocket sea blockade on Route 21 South, row y = 45: boats at x = 5, 8-11, 14,
-- 15 and grunts on the sandbar at x = 12, 13. Nothing surfs past it; with
-- FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE set the way to Cinnabar is open.
local LINE = {5, 8, 9, 10, 11, 12, 13, 14, 15}

test(function()
    ka1Start()

    -- from the island north of the line, surf up to each blocked tile and try to pass
    warp(C.MAP_ROUTE21_SOUTH, 8, 39)
    expect(surfon(KEY.DOWN), "surfing north of the blockade " .. where())
    for _, x in ipairs(LINE) do
        expect(objat(x, 45) ~= nil, "blockade object at (" .. x .. ",45)")
    end
    shot("ka1_sea_blockade_1_line")
    for _, x in ipairs(LINE) do
        expect(go(x, 44), "reached (" .. x .. ",44) " .. where())
        face(KEY.DOWN); step(KEY.DOWN); step(KEY.DOWN)
        local _, y = pos()
        expect(map() == C.MAP_ROUTE21_SOUTH and y <= 44, "cannot pass at x=" .. x .. " " .. where())
    end
    -- talking to a boat
    go(9, 44); face(KEY.DOWN); interact()
    shot("ka1_sea_blockade_2_boat")
    dismiss()
    expect(go(10, 49) == false, "no way round to the south side " .. where())

    -- lifted: surf through to Cinnabar
    setflag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE)
    warp(C.MAP_ROUTE21_SOUTH, 8, 39)
    expect(surfon(KEY.DOWN), "surfing again " .. where())
    expect(objat(10, 45) == nil, "the blockade is gone")
    expect(go(15, 49), "surfed past row 45 " .. where())
    walk(KEY.DOWN, 3)
    expect(map() == C.MAP_CINNABAR_ISLAND, "reached Cinnabar Island's waters " .. where())
    shot("ka1_sea_blockade_3_cinnabar")
end)
