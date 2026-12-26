-- SECRET POWER is HM12: with the HM and the second badge, a Pokemon that could learn it opens a
-- SECRET BASE without knowing the move. A save that was given it as a TM and used it up has the HM.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_ZIGZAGOON, 30, C.MOVE_TACKLE)
    repel()
    local HM12 = C.ITEM_TM43 or C.ITEM_TM01 + 42
    local function ask(tag)
        warp(C.MAP_ROUTE111, 33, 35); wait(60); face(KEY.UP); wait(20); log(tag .. " " .. where() .. " facing " .. facing() .. " control " .. tostring(hascontrol())); interact(); wait(200)
        shot("kpla_base_" .. tag)
        return keMessage()
    end
    setflag(C.FLAG_BADGE02_GET)
    expect(not ask("no_hm"):find("SECRET POWER", 1, true), "without the HM nothing is offered: " .. keMessage()); dismiss()

    setflag(C.FLAG_RECEIVED_SECRET_POWER)
    kmytSaveAndReload()
    expect(kitmCount("tmhm", HM12) == 1, "an old save that used the TM up has HM12 (" .. kitmCount("tmhm", HM12) .. ")")
    clearflag(C.FLAG_BADGE02_GET)
    expect(not ask("no_badge"):find("SECRET POWER", 1, true), "without the badge nothing is offered"); dismiss()
    setflag(C.FLAG_BADGE02_GET)
    ask("offer")
    local m = map()
    for _ = 1, 25 do hold(KEY.A, 4); wait(80); if map() ~= m then break end end
    wait(200); shot("kpla_base_inside")
    expect(map() ~= m, "Zigzagoon, who does not know it, opened a SECRET BASE (" .. where() .. ")")
end)
