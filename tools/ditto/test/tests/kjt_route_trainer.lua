-- A Johto route trainer (tools/ditto/import_crystal_trainers.py, import_crystal_events.py):
-- Route 30's Bug Catcher Don spots the player, his encounter song plays (Crystal's), the battle
-- has his generated party in the "arrival" stage band, winning shows his beaten text, sets his
-- trainer flag and pays prize money, and he never battles again (talking to him repeats his
-- after-battle text; Emerald shows that text only on a second talk, as FireRed does).
test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()
    local id = kjtId("TRAINER_JOHTO_BUG_CATCHER_DON")
    local flagId = ktrFlag(id)
    expect(not flag(flagId), "Don is not beaten yet")
    local money0 = ktrMoney()

    -- Don stands at (1,7) facing down, sight 3: (1,10) is the last tile in his view. (Crystal's Joey
    -- is hidden until a story scene that does not exist yet.)
    warp(C.MAP_ROUTE_30, 3, 12)
    expect(go(1, 11), "walked to (1,11) without being spotted (" .. where() .. ")")
    expect(not ktrInBattle(), "no battle yet")
    step(KEY.UP)
    -- the "!" and his encounter song: Crystal's youngster song
    expect(kmusWaitFor(C.MUS_GSC_YOUNGSTER_ENCOUNTER, 200), "his encounter song is MUS_GSC_YOUNGSTER_ENCOUNTER (playing id "
        .. tostring(kmusPlaying()) .. ")")
    shot("kjt_route_1_spotted")
    expect(kjtToBattle(900), "the trainer walked up and the battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    wait(150); shot("kjt_route_2_intro")
    wait(130); shot("kjt_route_3_challenge")
    local data = kjtCheckParty("TRAINER_JOHTO_BUG_CATCHER_DON", 47, 55)
    expect(data.name == "DON" and data.class == "TRAINER_CLASS_BUG_CATCHER", "Don is a BUG CATCHER named DON")
    wait(60); hold(KEY.A, 4); wait(100); shot("kjt_route_4_sent_out")
    expect(kmusWaitFor(C.MUS_GSC_JOHTO_TRAINER_BATTLE, 400), "battle song is MUS_GSC_JOHTO_TRAINER_BATTLE (playing id "
        .. tostring(kmusPlaying()) .. ")")

    -- win, watching the messages that follow the battle
    local seen, shots = {}, 0
    for _ = 1, 500 do
        if not ktrInBattle() then
            local m = keMessage()
            if m ~= "" and not seen[m] then
                seen[m] = true; shots = shots + 1
                wait(30); shot("kjt_route_5_after_text_" .. shots)
            end
            -- control only counts once his beaten text has been shown (the post-battle script runs on)
            if next(seen) and hascontrol() then break end
        end
        hold(KEY.A, 4); wait(16)
    end
    expect(hascontrol() and not ktrInBattle(), "won and got control back (" .. where() .. ")")
    local all = ""
    for m in pairs(seen) do all = all .. m .. "|" end
    expect(all:find("Argh! You're too strong", 1, true), "his beaten text was shown (saw: " .. all:gsub("\n", " ") .. ")")
    shot("kjt_route_6_after")
    expect(flag(flagId), "trainer flag is set")
    local last = data.party[#data.party].lvl
    expect(ktrMoney() - money0 == 4 * last * 4, string.format("prize money 4 x %d x 4 (Emerald's BUG CATCHER), got %d", last, ktrMoney() - money0))

    -- no rematch: walking through his view again does nothing
    step(KEY.DOWN); step(KEY.UP); wait(60)
    expect(not ktrInBattle() and hascontrol(), "walking back into his view starts no battle (" .. where() .. ")")
    -- and talking to him says his after-battle line, with no battle
    face(KEY.UP); interact(); wait(60)
    expect(not ktrInBattle(), "talking to him starts no battle")
    expect(keMessage():find("POK", 1, true) ~= nil, "talking to him repeats his after-battle text")
    shot("kjt_route_7_talk")
end)
