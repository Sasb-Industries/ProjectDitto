-- Mania does not take SHUCKIE back if nothing else in the party could battle (Crystal's
-- CheckCurPartyMonFainted): the player would walk on with no usable Pokemon.
test(function()
    ja5Ready()
    clearparty()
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
    for _ = 1, 4 do hold(KEY.A, 4); wait(30) end
    pressUntilControl()
    expect(ka4PartyMon(1) == C.SPECIES_SHUCKLE, "SHUCKIE is the only Pokemon")
    clearflag(C.FLAG_DITTO_GOT_SHUCKIE_TODAY)
    expect(talk(), "talked to Mania the next day")
    for _ = 1, 3 do hold(KEY.A, 4); wait(30) end
    hold(KEY.A, 4); wait(150)           -- YES
    hold(KEY.A, 8); wait(100)           -- SHUCKIE
    shot("kerv_shuckie_return")
    pressUntilControl()
    expect(ka4PartyMon(1) == C.SPECIES_SHUCKLE and not flag(C.FLAG_JOHTO_STORY_MANIA_DONE), "SHUCKIE stays")
end)
