-- Area 7, Seafoam Islands' first-visit crossing: both doors on Route 20 lead in, 1F's chambers
-- connect by stairs and holes down to B1F (tools/ditto/check_kanto_sea.py proves the two doors
-- are joined through the cave). Route 20 resets the boulders on entry: those on 1F show, those
-- on the floors below are hidden.
test(function()
    ka7Start(1)
    warp(C.MAP_ROUTE20, 72, 15)
    local m = map()
    step(KEY.UP)
    expect(leftmap(m) and map() == C.MAP_SEAFOAM_ISLANDS_1F, "the east door leads into Seafoam 1F " .. where())
    shot("ka7_seafoam_1_east_door")
    -- 1F is split by cave walls: the way across is down the hole at (28,19), along B1F to the
    -- stairs at (10,6), and up again on the west side.
    step(KEY.UP)
    local m1 = map()
    expect(goany(28, 19) == true or map() == C.MAP_SEAFOAM_ISLANDS_B1F, "walked onto the hole at (28,19) " .. where())
    for _ = 1, 100 do if map() == C.MAP_SEAFOAM_ISLANDS_B1F then break end wait(1) end
    wait(60)
    expect(map() == C.MAP_SEAFOAM_ISLANDS_B1F, "the hole drops to B1F " .. where())
    shot("ka7_seafoam_2_b1f")

    -- the west door, too, and the stairs between the 1F chambers
    warp(C.MAP_ROUTE20, 60, 9)
    m = map(); step(KEY.UP)
    expect(leftmap(m) and map() == C.MAP_SEAFOAM_ISLANDS_1F, "the west door leads into Seafoam 1F " .. where())
    shot("ka7_seafoam_3_west_door")
    step(KEY.UP)
    expect(goany(10, 7), "walked from the west door up the stairs to the north-west chamber " .. where())
    m = map(); step(KEY.UP)
    expect(leftmap(m) and map() == C.MAP_SEAFOAM_ISLANDS_B1F, "and down the hole at (10,6) to B1F " .. where())

    -- the floors below show no stray boulders
    warp(C.MAP_SEAFOAM_ISLANDS_B1F, 20, 10)
    expect(objat(22, 8) == nil and objat(30, 8) == nil, "no boulders on B1F " .. where())
    warp(C.MAP_SEAFOAM_ISLANDS_B3F, 20, 10)
    expect(objat(23, 8) == nil and objat(24, 8) == nil, "no boulders at B3F's current " .. where())
    expect(objat(12, 16) ~= nil, "the B3F boulders for the lower current show (12,16)")
end)
