-- Tim's trade in Olivine City: a KRABBY for VOLTY (once). A wrong Pokemon is refused.
test(function()
    ja5Ready()
    clearparty()
    givemon(C.SPECIES_PIDGEY, 20)
    warp(C.MAP_OLIVINE_TIMS_HOUSE, 2, 5); wait(30)
    local gid = keGfx("KANTO_FISHER")
    local function talk()
        local o = keFindGfx(gid)
        return o and talkto(o.x, o.y)
    end
    expect(talk(), "talked to Tim")
    wait(30); shot("ja5_trade_offer")
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end   -- through the offer; YES
    wait(150); shot("ja5_trade_menu")
    hold(KEY.A, 8); wait(40); shot("ja5_trade_pidgey_a"); hold(KEY.A, 8); wait(100)   -- pick the PIDGEY
    shot("ja5_trade_wrong")
    expect(ja5Count(C.ITEM_NONE) >= 0, "carried on")
    for _ = 1, 20 do if hascontrol() then break end; hold(KEY.B, 4); wait(30) end
    local sp = ka4PartyMon(1)
    expect(sp == C.SPECIES_PIDGEY, "a PIDGEY is not accepted (party species " .. tostring(sp) .. ")")

    clearparty()
    givemon(C.SPECIES_KRABBY, 22)
    givemon(C.SPECIES_PIDGEY, 20)
    expect(talk(), "talked to Tim again")
    wait(30)
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end
    wait(150)
    hold(KEY.A, 8); wait(40); shot("ja5_trade_krabby_a"); hold(KEY.A, 8); wait(100)
    shot("ja5_trade_krabby_picked")
    for i = 1, 200 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(30)
        if i == 40 then shot("ja5_trade_scene") end
    end
    wait(30); shot("ja5_trade_done")
    local sp2, lv2 = ka4PartyMon(1)
    expect(sp2 == C.SPECIES_VOLTORB, "a VOLTORB joined the party (" .. tostring(sp2) .. " Lv " .. tostring(lv2) .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_TIM_TRADE_DONE), "the trade is marked done")
end)
