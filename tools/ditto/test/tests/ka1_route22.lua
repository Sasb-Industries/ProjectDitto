-- Area 1, Route 22: the early rival battle after the Pokédex upgrade (once only), and the
-- north entrance guard who lets the player through only with the Boulder Badge.
test(function()
    ka1Start()
    setvar(C.VAR_KANTO_STARTER, C.KANTO_STARTER_BULBASAUR)
    setflag(C.FLAG_KANTO_STORY_GOT_STARTER)

    -- before the Pokédex upgrade the trigger stays quiet
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 5)
    warp(C.MAP_ROUTE22, 35, 5)
    go(32, 5)
    expect(at(C.MAP_ROUTE22, 32, 5), "no rival before the parcel is delivered " .. where())

    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 6)
    warp(C.MAP_ROUTE22, 35, 5)
    go(34, 5)
    expect(ka1StepIntoScene(KEY.LEFT), "the early rival trigger fired")
    local fought = false
    for _ = 1, 300 do
        if ktrInBattle() then fought = true; shot("ka1_route22_1_battle"); break end
        hold(KEY.A, 4); wait(16)
    end
    expect(fought, "the rival battle started")
    ka1Advance(400)
    shot("ka1_route22_2_after")
    local trainer = ktrId("TRAINER_KANTO_RIVAL_ROUTE22_EARLY_CHARMANDER")
    expect(flag(ktrFlag(trainer)), "beat TRAINER_KANTO_RIVAL_ROUTE22_EARLY_CHARMANDER (player chose Bulbasaur)")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 7, "scene 7 after the Route 22 rival")
    expect(objat(25, 5) == nil and objat(25, 4) == nil, "the rival walked off")
    go(31, 5)
    expect(at(C.MAP_ROUTE22, 31, 5), "the trigger does not fire again " .. where())

    -- north entrance: no Boulder Badge, pushed back
    warp(C.MAP_ROUTE22_NORTH_ENTRANCE, 7, 8)
    go(7, 3)
    expect(ka1StepIntoScene(KEY.UP), "the guard stops the player")
    shot("ka1_route22_3_guard")
    ka1Advance()
    expect(at(C.MAP_ROUTE22_NORTH_ENTRANCE, 7, 3), "pushed back to (7,3) " .. where())
    expect(not flag(C.FLAG_KANTO_STORY_BOULDER_GUARD_OK), "guard has not seen the badge")

    -- with the badge he lets the player through
    setflag(C.FLAG_BADGE_KANTO_1_GET)
    expect(ka1StepIntoScene(KEY.UP), "the guard checks the badge")
    ka1Advance()
    expect(flag(C.FLAG_KANTO_STORY_BOULDER_GUARD_OK), "guard has seen the BOULDERBADGE")
    expect(at(C.MAP_ROUTE22_NORTH_ENTRANCE, 7, 2), "player stays at (7,2) " .. where())
    pushwarp(KEY.UP)
    expect(map() == C.MAP_ROUTE23, "through to Route 23 " .. where())
    shot("ka1_route22_4_route23")
end)
