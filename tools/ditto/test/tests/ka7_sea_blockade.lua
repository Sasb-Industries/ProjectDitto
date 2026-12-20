-- Area 7, the southern half of the Team Rocket sea blockade: Route 19, row y = 12. Boats on the
-- water at x = 7, 8, 16, grunts on the sand at x = 9-12, 14, 15 (13 is the route sign).
-- Nothing gets past from the Fuchsia side; with FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE set (or
-- SILPH_CLEARED, which the map turns into it on entry) the way south is open.
local LINE = {7, 8, 9, 10, 11, 12, 14, 15, 16}

test(function()
    ka7Start()
    setflag(C.FLAG_BADGE_KANTO_1_GET)

    warp(C.MAP_ROUTE19, 11, 11)
    for _, x in ipairs(LINE) do
        expect(objat(x, 12) ~= nil, "blockade object at (" .. x .. ",12)")
    end
    shot("ka7_sea_blockade_1_line")

    -- the sand: try to walk down at each grunt
    for _, x in ipairs({9, 10, 11, 12, 14, 15}) do
        expect(go(x, 11), "reached (" .. x .. ",11) " .. where())
        face(KEY.DOWN); step(KEY.DOWN); step(KEY.DOWN)
        local _, y = pos()
        expect(y <= 11, "cannot pass at x=" .. x .. " " .. where())
    end
    go(11, 11); step(KEY.DOWN); interact()
    shot("ka7_sea_blockade_2_grunt")
    dismiss()

    -- the boat beside the sand at x=8, and the open water at x=7 and x=16
    expect(go(8, 11), "reached (8,11) " .. where())
    step(KEY.DOWN); step(KEY.DOWN) -- turns to face the boat; the boat blocks the step
    expect(not surfon(KEY.DOWN), "cannot start Surf onto the boat at (8,12) " .. where())
    local bx, by = pos()
    expect(by <= 11, "and stays on the sand " .. where())
    shot("ka7_sea_blockade_3_boat")
    expect(surfon(KEY.LEFT), "surfing west of the beach " .. where())
    expect(go(7, 11), "reached (7,11) " .. where())
    face(KEY.DOWN); step(KEY.DOWN); step(KEY.DOWN)
    local _, y = pos()
    expect(y <= 11, "cannot pass at x=7 " .. where())

    -- lifted by the flag: the beach is clear and the way south is open
    setflag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE)
    warp(C.MAP_ROUTE19, 11, 11)
    for _, x in ipairs(LINE) do
        expect(objat(x, 12) == nil, "the blockade is gone at (" .. x .. ",12)")
    end
    expect(go(11, 13), "walked through row 12 " .. where())
    expect(surfon(KEY.DOWN), "surf south of the beach " .. where())
    local _, sy = pos()
    expect(sy >= 13, "south of the blockade " .. where())
    shot("ka7_sea_blockade_4_open")

    -- SILPH_CLEARED alone also opens it: the map lifts the blockade on entry
    clearflag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE)
    setflag(C.FLAG_KANTO_STORY_SILPH_CLEARED)
    warp(C.MAP_ROUTE19, 11, 11)
    expect(flag(C.FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE), "the map set the hide flag")
    expect(objat(10, 12) == nil, "and the grunts are gone")
end)
