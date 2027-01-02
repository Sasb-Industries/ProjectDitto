-- Mahogany and its roads: the Rage Candy Bar merchant stops the player at (19,8-9) until the base is
-- cleared, the Mart's secret stairs appear after Lance's scene, the speech house's second line follows
-- the takeover, and Route 43's gate charges a 1000-yen toll.
test(function()
    newgame()
    kjtBeatAll()
    ja6Lead()
    -- the merchant
    setflag(C.FLAG_JOHTO_HIDE_MAHOGANY_TOWN_POKEFAN_M_BLOCKS_GYM)
    warp(C.MAP_MAHOGANY_TOWN, 18, 9)
    emu:setKeys(KEY.RIGHT); wait(40); emu:setKeys(0)
    wait(200); shot("ja6_candy_merchant")
    dismiss(200)
    expect(var(C.VAR_JOHTO_A6_TOWN_SCENE) == 0, "scene still armed (area 7 sets it)")
    -- Lance in the Mart
    setflag(C.FLAG_JOHTO_A6_LANCE_AGREED)
    clearflag(C.FLAG_JOHTO_HIDE_MAHOGANY_MART_LANCE_AND_DRAGONITE)
    setvar(C.VAR_JOHTO_A6_MART_SCENE, 1)
    warp(C.MAP_MAHOGANY_MART_1F, 3, 7)
    wait(300); shot("ja6_mart_stairs")
    dismiss(200)
    expect(var(C.VAR_JOHTO_A6_MART_SCENE) == 0, "Lance's scene ran")
    expect(metatile(7, 3) == C.METATILE_Johto_TradShops_STAIRS, "the secret stairs are drawn at (7,3) (metatile " .. metatile(7, 3) .. ")")
    -- the speech house
    warp(C.MAP_MAHOGANY_RED_GYARADOS_SPEECH_HOUSE, 6, 6)
    face(KEY.UP)
    hold(KEY.A, 4); wait(70); shot("ja6_teacher_before"); dismiss()
    setflag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER)
    hold(KEY.A, 4); wait(70); shot("ja6_teacher_after"); dismiss()
    -- the toll gate
    ja6SetMoney(5000)
    warp(C.MAP_ROUTE_43_GATE, 4, 7)
    wait(200); shot("ja6_toll")
    dismiss(200)
    expect(var(C.VAR_JOHTO_A6_ROUTE43_TOLL) == 1, "the toll scene ran")
end)
