-- Area 4: the Dance Theater: the old man refuses until all five KIMONO GIRLS are beaten (real battles),
-- then gives a SHELL BELL once.
test(function()
    ja4Ready()
    clearparty()   -- an Eevee family: Flamethrower and Psychic meet immunities, Earthquake does not
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_EARTHQUAKE)
    for _, g in ipairs({"NAOKO", "SAYO", "ZUKI", "KUNI", "MIKI"}) do
        clearflag(ktrFlag(kjtId("TRAINER_JOHTO_KIMONO_GIRL_" .. g)))
    end
    warp(C.MAP_DANCE_THEATER, 7, 11); face(KEY.UP)
    local t = ja4Talk("ja4_dance_man_before")
    expect(ja4Has(t, "give you a gift"), "he asks for the girls to be beaten (" .. t .. ")")
    expect(ja4Count(C.ITEM_SHELL_BELL) == 0, "no gift yet")

    local girls = {{0, 2}, {2, 1}, {6, 2}, {9, 1}, {11, 2}}
    for i, g in ipairs(girls) do
        warp(C.MAP_DANCE_THEATER, g[1], g[2] + 1); face(KEY.UP)
        hold(KEY.A, 4)
        if i == 1 then wait(120); shot("ja4_dance_girl_speech") end
        expect(ka2ToBattle(300), "girl " .. i .. " battles")
        expect(ktrWinBattle(900), "girl " .. i .. " beaten")
        advance(20)
        if i == 4 then
            warp(C.MAP_DANCE_THEATER, 7, 11); face(KEY.UP)
            t = ja4Talk()
            expect(ja4Count(C.ITEM_SHELL_BELL) == 0, "no gift with one girl left")
        end
    end
    warp(C.MAP_DANCE_THEATER, 7, 11); face(KEY.UP)
    t = ja4Talk("ja4_dance_man_gift")
    expect(ja4Has(t, "SHELL BELL"), "the gift speech (" .. t .. ")")
    expect(ja4Count(C.ITEM_SHELL_BELL) == 1 and flag(C.FLAG_JOHTO_STORY_GOT_SURF_SUBSTITUTE), "SHELL BELL given")
    t = ja4Talk("ja4_dance_man_after")
    expect(ja4Has(t, "as elegant as") and ja4Count(C.ITEM_SHELL_BELL) == 1, "only once (" .. t .. ")")
end)
