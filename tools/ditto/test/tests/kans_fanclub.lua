-- Saffron's Trainer Fan Club: the four hidden members come in once Indigo is beaten.
test(function()
    kansReady()
    local M = C.MAP_SAFFRON_CITY_POKEMON_TRAINER_FAN_CLUB
    local spots = {{9, 11}, {7, 12}, {9, 12}, {5, 11}}
    local function count()
        local n = 0
        for _, s in ipairs(spots) do if keObjectAt(s[1], s[2]) then n = n + 1 end end
        return n
    end
    warp(M, 6, 14); wait(30); shot("kans_fans_before")
    expect(count() == 0, "hidden before Indigo (" .. count() .. ")")
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    warp(M, 6, 14); wait(30); shot("kans_fans_after")
    expect(count() == 4, "all four after Indigo (" .. count() .. ")")
    expect(talkto(5, 11), "talked to the black belt"); wait(90); shot("kans_fans_talk")
    expect(kansPlay(), "it ends")
end)
