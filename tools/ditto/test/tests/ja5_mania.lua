-- Mania's Shuckle: given once (Lv 65, OT MANIA), kept for the day, taken back on a later day if the
-- player offers the right Pokemon, refused for a wrong one.
test(function()
    ja5Ready()
    clearparty()
    givemon(C.SPECIES_PIDGEY, 20)
    warp(C.MAP_MANIAS_HOUSE, 2, 6); wait(30)
    local gid = keGfx("KANTO_ROCKER")
    local function talk()
        for _ = 1, 6 do
            local o = keFindGfx(gid)
            if o and talkto(o.x, o.y) and not hascontrol() then return true end
            wait(30)
        end
        return false
    end
    local function pressUntilControl(n)
        for _ = 1, n or 40 do if hascontrol() then break end; hold(KEY.A, 4); wait(30) end
    end
    expect(talk(), "talked to Mania")
    wait(30); shot("ja5_mania_ask")
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end -- through the story to the YES/NO
    shot("ja5_mania_yesno")
    pressUntilControl()
    wait(30); shot("ja5_mania_given")
    local sp, lv = ka4PartyMon(2)
    expect(sp == C.SPECIES_SHUCKLE and lv == 65, "SHUCKLE Lv 65 joined the party (" .. tostring(sp) .. " Lv " .. tostring(lv) .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_SHUCKLE) and flag(C.FLAG_DITTO_GOT_SHUCKIE_TODAY), "the given flags are set")

    -- the same day: he only says to take care of it
    expect(talk(), "talked to Mania the same day")
    pressUntilControl()
    expect(ka4PartyMon(2) == C.SPECIES_SHUCKLE, "SHUCKLE still in the party")

    -- a later day: asking for it back; the Pidgey is the wrong one
    clearflag(C.FLAG_DITTO_GOT_SHUCKIE_TODAY)
    expect(talk(), "talked to Mania the next day")
    for _ = 1, 3 do hold(KEY.A, 4); wait(30) end
    hold(KEY.A, 4); wait(150)           -- YES
    shot("ja5_mania_pick")
    hold(KEY.A, 8); wait(100)           -- the PIDGEY in slot 1
    shot("ja5_mania_wrong")
    pressUntilControl()
    expect(ka4PartyMon(2) == C.SPECIES_SHUCKLE and not flag(C.FLAG_JOHTO_STORY_MANIA_DONE), "a PIDGEY is not accepted")
end)
