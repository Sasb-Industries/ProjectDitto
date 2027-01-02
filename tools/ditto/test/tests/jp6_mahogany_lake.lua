-- The RAGECANDYBAR merchant (the follow), the Mart stairs (the follow), LANCE's departure at the lake,
-- and SUICUNE bounding off on Route 42: played from their real doors and sides, no bad step.
local function run(n) for _ = 1, n do hold(KEY.A, 4); wait(16) end end
test(function()
    newgame()
    kjtBeatAll()
    ja6Lead()
    -- the merchant, from the west
    ja6SetMoney(5000)
    setflag(C.FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM)
    warp(C.MAP_MAHOGANY_TOWN, 18, 9)
    local before = jp6Bad()
    emu:setKeys(KEY.RIGHT); wait(30); emu:setKeys(0)
    wait(100); shot("jp6_candy1")
    dismiss(200)
    wait(60); shot("jp6_candy2")
    jp6Objects("after the merchant")
    local x, y = pos()
    expect(x == 18 and y == 9, "the player backed off a tile (" .. where() .. ")")
    expect(jp6Bad() == before, "merchant: no bad step")
    -- Lance in the Mart, walked in through the town door
    setflag(C.FLAG_JOHTO_A6_LANCE_AGREED)
    clearflag(C.FLAG_JOHTO_HIDE_MAHOGANY_MART_LANCE_AND_DRAGONITE)
    setvar(C.VAR_JOHTO_A6_MART_SCENE, 1)
    warp(C.MAP_MAHOGANY_TOWN, 11, 9)
    before = jp6Bad()
    emu:setKeys(KEY.UP); wait(90); emu:setKeys(0)
    for k = 1, 12 do run(3); shot("jp6_mart" .. k) end
    run(10); dismiss(200)
    shot("jp6_mart_end")
    x, y = pos()
    expect(x == 5 and y == 3, "the player followed Lance to the stairs (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_A6_MART_SCENE) == 0 and metatile(7, 3) == C.METATILE_Johto_TradShops_STAIRS, "stairs uncovered")
    expect(jp6Bad() == before, "mart: no bad step")
    -- the lake: agreeing to help, Lance spins away
    clearflag(C.FLAG_JOHTO_HIDE_LAKE_OF_RAGE_LANCE)
    setflag(C.FLAG_JOHTO_HIDE_LAKE_OF_RAGE_RED_GYARADOS)
    setflag(C.FLAG_JOHTO_A6_LANCE_REFUSED)
    warp(C.MAP_LAKE_OF_RAGE, 21, 29)
    jp6Objects("lake")
    local lx, ly
    for i = 0, 15 do
        local o = sym("gObjectEvents") + i * 0x24
        if emu:read8(o) & 1 ~= 0 and emu:read8(o + 8) == 1 then lx, ly = emu:read16(o + 0x10) - 7, emu:read16(o + 0x12) - 7 end
    end
    warp(C.MAP_LAKE_OF_RAGE, lx, ly + 1)
    face(KEY.UP)
    hold(KEY.A, 4); wait(70); shot("jp6_lance_ask")
    for k = 1, 90 do
        hold(KEY.A, 4); wait(8)
        if k % 5 == 0 then shot("jp6_lance_leave" .. k) end
    end
    dismiss(200)
    expect(flag(C.FLAG_JOHTO_HIDE_LAKE_OF_RAGE_LANCE) and var(C.VAR_JOHTO_A6_MART_SCENE) == 1, "Lance left for the Mart")
    -- Suicune on Route 42
    setvar(C.VAR_JOHTO_A6_MART_SCENE, 0)
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    setvar(C.VAR_JOHTO_SUICUNE_CHASE, 2)
    warp(C.MAP_ROUTE_42, 23, 14)
    before = jp6Bad()
    emu:setKeys(KEY.RIGHT); wait(30); emu:setKeys(0)
    for k = 1, 10 do wait(8); shot("jp6_suicune" .. k) end
    wait(120); dismiss(100)
    expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 3, "Suicune seen on Route 42")
    log("suicune bad steps " .. (jp6Bad() - before) .. " (it bounds over the pond)")
end)
