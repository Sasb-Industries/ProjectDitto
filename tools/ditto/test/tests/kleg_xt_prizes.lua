-- The LILYCOVE MUSEUM's curator gives a Pokemon for each contest painting, once; a full party sends it to the PC.
test(function()
    kextStart()
    setvar(C.VAR_LILYCOVE_MUSEUM_2F_STATE, 1)
    local prizes = {{"COOL", C.FLAG_COOL_PAINTING_MADE, C.FLAG_DITTO_PRIZE_COOL, C.SPECIES_SLAKING}, {"BEAUTY", C.FLAG_BEAUTY_PAINTING_MADE, C.FLAG_DITTO_PRIZE_BEAUTY, C.SPECIES_MILOTIC}, {"CUTE", C.FLAG_CUTE_PAINTING_MADE, C.FLAG_DITTO_PRIZE_CUTE, C.SPECIES_DELCATTY},
        {"SMART", C.FLAG_SMART_PAINTING_MADE, C.FLAG_DITTO_PRIZE_SMART, C.SPECIES_GARDEVOIR}, {"TOUGH", C.FLAG_TOUGH_PAINTING_MADE, C.FLAG_DITTO_PRIZE_TOUGH, C.SPECIES_AGGRON}}
    for i, p in ipairs(prizes) do
        cmd(7); givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
        if i == 5 then for _ = 1, 5 do givemon(C.SPECIES_MAGIKARP, 5) end end
        setflag(p[2])
        local n = ja1PartyCount()
        expect(kextTalk(C.MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_2F, 1, 10, 8), "reached the curator")
        shot("kleg_xt_prize_" .. p[1])
        for k = 1, 90 do if hascontrol() then break end; hold(KEY.B, 4); wait(40) end
        expect(hascontrol(), p[1] .. ": the talk ends")
        expect(flag(p[3]), p[1] .. ": given")
        if i < 5 then
            local sp, lv = ja1Mon(n + 1)
            expect(sp == p[4] and lv == 80, p[1] .. ": species " .. tostring(sp) .. " level " .. tostring(lv))
        else expect(ja1PartyCount() == 6, "a full party stays at six") end
    end
    local n = ja1PartyCount()
    kextTalk(C.MAP_LILYCOVE_CITY_LILYCOVE_MUSEUM_2F, 1, 10, 8)
    for k = 1, 90 do if hascontrol() then break end; hold(KEY.B, 4); wait(40) end
    expect(ja1PartyCount() == n, "nothing is given twice")
end)
