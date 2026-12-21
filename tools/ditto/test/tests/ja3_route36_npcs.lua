-- Route 36's other people: Arthur of Thursday (only on Thursday, one HARD STONE), the Rock Smash man
-- (a FOCUS BAND once Sudowoodo is gone: the player owns Rock Smash), and the Suicune sighting
-- (waits for Route 42's step of VAR_JOHTO_SUICUNE_CHASE, writes the Route 36 step, then it is gone).
test(function()
    ja3Ready()
    -- Arthur
    local function arthur()
        for _, o in ipairs(keObjects()) do
            if not o.invisible and o.gid == keGfx("YOUNGSTER") and o.x >= 45 and o.x <= 47 and o.y >= 5 and o.y <= 7 then return o end
        end
    end
    kclkSet(2, 12) -- Tuesday
    warp(C.MAP_ROUTE_36, 46, 9); wait(40)
    expect(arthur() == nil, "Arthur is not here on a Tuesday")
    kclkSet(4, 12) -- Thursday
    warp(C.MAP_ROUTE_36, 46, 9); wait(40)
    local a = arthur()
    expect(a ~= nil, "Arthur is here on a Thursday")
    local got = false
    for _ = 1, 6 do
        a = arthur()
        if a and talkto(a.x, a.y) and not hascontrol() then got = true; break end
        wait(30)
    end
    expect(got, "talked to Arthur")
    wait(60); shot("ja3_arthur_1")
    for _ = 1, 8 do hold(KEY.A, 4); wait(50) end
    advance(100); shot("ja3_arthur_2")
    expect(hmcount(C.ITEM_HARD_STONE) + keBagCount(C.ITEM_HARD_STONE) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_HARD_STONE), "one HARD STONE")
    -- the Rock Smash man at (44,9) faces left; the player stands at (45,9)
    warp(C.MAP_ROUTE_36, 45, 9); wait(40); face(KEY.LEFT); interact(); wait(60)
    shot("ja3_rocksmash_before"); advance(80)
    expect(keBagCount(C.ITEM_FOCUS_BAND) == 0, "no gift while the tree stands")
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO)
    face(KEY.LEFT); interact(); wait(60)
    for _ = 1, 8 do hold(KEY.A, 4); wait(50) end
    advance(100); shot("ja3_rocksmash_after")
    expect(keBagCount(C.ITEM_FOCUS_BAND) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_ROUTE_36_GIFT), "FOCUS BAND given")
    face(KEY.LEFT); interact(); wait(60); advance(80)
    expect(keBagCount(C.ITEM_FOCUS_BAND) == 1, "only one")
    -- Suicune
    kclkSet(1, 12)
    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO)
    setvar(C.VAR_JOHTO_SUICUNE_CHASE, 0)
    setflag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36)
    warp(C.MAP_ROUTE_36, 21, 9); wait(40)
    expect(keObjectAt(21, 6) == nil, "no Suicune before Route 42's sighting")
    step(KEY.UP); step(KEY.UP); step(KEY.LEFT); step(KEY.UP)
    expect(hascontrol(), "walking over (20,7) with the var at 0 starts nothing (" .. where() .. ")")
    setvar(C.VAR_JOHTO_SUICUNE_CHASE, 3)
    clearflag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36) -- area 6's Route 42 scene does this
    warp(C.MAP_ROUTE_36, 21, 9); wait(40)
    expect(keObjectAt(21, 6) ~= nil, "Suicune stands at (21,6) after Route 42")
    shot("ja3_suicune_stands")
    goavoid(20, 8, {{21, 7}})
    step(KEY.UP); wait(5); shot("ja3_suicune_1")
    wait(40); shot("ja3_suicune_2")
    wait(120); shot("ja3_suicune_3")
    advance(60)
    expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 4 and flag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36), "the Route 36 step is written")
    expect(keObjectAt(21, 6) == nil and hascontrol(), "Suicune is gone and the player has control (" .. where() .. ")")
    warp(C.MAP_ROUTE_36, 21, 9); wait(40)
    expect(keObjectAt(21, 6) == nil, "and it does not come back")
end)
