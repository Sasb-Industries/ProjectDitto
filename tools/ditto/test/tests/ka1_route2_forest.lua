-- Area 1, Route 1's free Potion, then Route 2 and Viridian Forest: walk from Viridian's north road through the forest to
-- Pewter (the forest's bug catchers are marked beaten, so this checks the way, not the battles),
-- then fight one of them for real.
test(function()
    ka1Start()
    setvar(C.VAR_KANTO_STARTER, C.KANTO_STARTER_CHARMANDER)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 7)
    for _, t in ipairs({"RICK", "DOUG", "SAMMY", "ANTHONY", "CHARLIE"}) do
        setflag(ktrFlag(ktrId("TRAINER_KANTO_BUG_CATCHER_" .. t)))
    end

    -- on the way: Route 1's Poke Mart clerk gives one free Potion
    warp(C.MAP_ROUTE1, 6, 29)
    face(KEY.UP); interact(); ka1Advance()
    local potions = ka1BagCount(C.ITEM_POTION)
    expect(potions >= 1 and flag(C.FLAG_KANTO_STORY_GOT_ROUTE1_POTION), "Route 1 clerk's free POTION")
    face(KEY.UP); interact(); ka1Advance()
    expect(ka1BagCount(C.ITEM_POTION) == potions, "only one sample")

    warp(C.MAP_VIRIDIAN_CITY, 22, 8)
    walk(KEY.UP, 10)
    expect(map() == C.MAP_ROUTE2, "Viridian's north road leads to Route 2 " .. where())
    expect(go(6, 52), "reached the forest's south gatehouse door " .. where())
    expect(pushwarp(KEY.UP) and map() == C.MAP_ROUTE2_VIRIDIAN_FOREST_SOUTH_ENTRANCE, "into the south gatehouse " .. where())
    expect(go(7, 2), "crossed the south gatehouse " .. where())
    expect(pushwarp(KEY.UP) and map() == C.MAP_VIRIDIAN_FOREST, "into Viridian Forest " .. where())
    shot("ka1_route2_forest_1_forest")
    expect(go(5, 10), "walked through Viridian Forest " .. where())
    expect(pushwarp(KEY.UP) and map() == C.MAP_ROUTE2_VIRIDIAN_FOREST_NORTH_ENTRANCE, "into the north gatehouse " .. where())
    expect(go(7, 2), "crossed the north gatehouse " .. where())
    expect(pushwarp(KEY.UP) and map() == C.MAP_ROUTE2, "out onto Route 2 north " .. where())
    expect(go(9, 1), "walked up Route 2 " .. where())
    walk(KEY.UP, 4)
    expect(map() == C.MAP_PEWTER_CITY, "reached Pewter City " .. where())
    shot("ka1_route2_forest_2_pewter")

    -- one bug catcher for real
    clearflag(ktrFlag(ktrId("TRAINER_KANTO_BUG_CATCHER_RICK")))
    warp(C.MAP_VIRIDIAN_FOREST, 49, 44)
    go(48, 45); face(KEY.LEFT)
    interact()
    local fought = false
    for _ = 1, 100 do
        if ktrInBattle() then fought = true; break end
        hold(KEY.A, 4); wait(16)
    end
    expect(fought, "Bug Catcher Rick battles")
    expect(ktrWinBattle(400), "won the battle")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_BUG_CATCHER_RICK"))), "Rick beaten")
end)
