-- Cerulean's burgled house: the grunt behind it gives TM28 after the battle (his trigger tiles
-- at (33,5) and (33,7), or talking to him), and then leaves. The policeman and the girl with
-- the SLOWBRO move to block the way until Bill's S.S. TICKET.
test(function()
    ka2Ready()
    ka2SetMoney(1000)
    -- The blockers
    -- (objects far from the camera are not spawned, so look at each place from nearby)
    warp(C.MAP_CERULEAN_CITY, 31, 14)
    expect(keObjectAt(30, 12) ~= nil and keObjectAt(31, 12) == nil, "the policeman stands in front of the robbed house's door")
    shot("ka2_cerulean_policeman_blocking")
    warp(C.MAP_CERULEAN_CITY, 27, 28)
    expect(keObjectAt(26, 31) ~= nil and keObjectAt(27, 31) ~= nil, "the girl and her SLOWBRO block the south road")
    shot("ka2_cerulean_slowbro_blocking")
    setflag(C.FLAG_KANTO_GOT_SS_TICKET)
    warp(C.MAP_CERULEAN_CITY, 31, 14)
    expect(keObjectAt(31, 12) ~= nil and keObjectAt(30, 12) == nil, "with the ticket he is back beside the door")
    warp(C.MAP_CERULEAN_CITY, 27, 28)
    expect(keObjectAt(26, 31) == nil and keObjectAt(32, 29) ~= nil, "and the SLOWBRO has left the road")
    shot("ka2_cerulean_slowbro_gone")
    clearflag(C.FLAG_KANTO_GOT_SS_TICKET)

    -- The grunt
    warp(C.MAP_CERULEAN_CITY, 36, 11)
    expect(keObjectAt(33, 6) ~= nil, "the grunt is behind the house")
    expect(hmcount(C.ITEM_TM28) == 0, "no TM28 yet")
    local ok = go(34, 7)
    expect(ok, "walked round the east side to behind the house (" .. where() .. ")")
    walk(KEY.LEFT, 1)
    wait(30)
    expect(not hascontrol(), "the grunt's trigger took control (" .. where() .. ")")
    shot("ka2_grunt_trigger")
    local inbattle = false
    for _ = 1, 40 do
        if ktrInBattle() then inbattle = true; break end
        hold(KEY.A, 4); wait(30)
    end
    expect(inbattle, "the battle started")
    shot("ka2_grunt_battle")
    expect(ka2Fight(10), "won")
    advance()
    shot("ka2_grunt_after")
    expect(hmcount(C.ITEM_TM28) == 1, "got TM28")
    expect(flag(C.FLAG_KANTO_GOT_TM28_FROM_ROCKET) and var(C.VAR_KANTO_SCENE_CERULEAN_ROCKET) == 1, "the flags are set")
    expect(keObjectAt(33, 6) == nil, "the grunt is gone")
    walk(KEY.UP, 1); walk(KEY.DOWN, 2)
    expect(hascontrol() and not ktrInBattle(), "the trigger does not fire again")
end)
