-- Route 12's Fishing House: the record chart is blank; a MAGIKARP shown to the brother is measured,
-- earns one NET BALL and fills the chart; a second showing gives no second ball.
local function show(name)
    expect(talkto(4, 4), "talking to the brother")
    wait(150); shot(name .. "_ask")
    for _ = 1, 4 do hold(KEY.A, 4); wait(100) end
    shot(name .. "_reply")
    for _ = 1, 12 do hold(KEY.A, 4); wait(80) end
    dismiss(300)
end

test(function()
    newgame()
    setflag(C.FLAG_KANTO_GOT_SUPER_ROD)
    givemon(C.SPECIES_MAGIKARP, 20, C.MOVE_SPLASH)
    warp(C.MAP_ROUTE12_FISHING_HOUSE, 9, 2)
    face(KEY.UP); interact(); wait(120); shot("kend_chart_blank"); dismiss(100)
    expect(not flag(C.FLAG_KANTO_STORY_MAGIKARP_RECORD), "no record yet")
    show("kend_magikarp_first")
    expect(flag(C.FLAG_KANTO_STORY_MAGIKARP_RECORD), "the record flag is set")
    expect(var(C.VAR_KANTO_MAGIKARP_SIZE_RECORD) ~= 0, "the record var is set")
    expect(ka5Count(C.ITEM_NET_BALL) == 1, "one NET BALL (" .. ka5Count(C.ITEM_NET_BALL) .. ")")
    show("kend_magikarp_again")
    expect(ka5Count(C.ITEM_NET_BALL) == 1, "no second NET BALL for the same fish")
    warp(C.MAP_ROUTE12_FISHING_HOUSE, 9, 2)
    face(KEY.UP); interact(); wait(200); shot("kend_chart_record"); dismiss(100)
end)
