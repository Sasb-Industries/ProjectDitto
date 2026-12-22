-- Indigo Plateau's league guard: refuses without all eight Kanto badges, then without Johto's
-- eighth; with everything he steps aside and the door leads to Lorelei. FLAG_DITTO_INDIGO_CLEARED
-- comes only from winning the league (kret_league.lua).
local function talk(name)
    interact()
    shot("kanto_indigo_" .. name)
    return dismiss()
end

test(function()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    expect(enterdoor(C.MAP_INDIGO_PLATEAU_EXTERIOR, 11, 6, C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F), "entered the Indigo Plateau building (" .. where() .. ")")
    expect(go(4, 3), "walked to the guard (" .. where() .. ")")
    face(KEY.UP)
    kantobadges(7)
    expect(talk("need_kanto") > 0 and not flag(C.FLAG_DITTO_INDIGO_CLEARED), "seven Kanto badges: refused")
    expect(not step(KEY.UP), "and in the way")
    setflag(C.FLAG_BADGE_KANTO_8_GET)
    expect(talk("need_johto") > 0 and not step(KEY.UP), "eight Kanto badges, no Johto 8: refused")
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3)
    expect(objat(4, 2) == nil and objat(5, 2) ~= nil, "every badge: he has stepped aside")
    expect(go(4, 2) and pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM), "the way to Lorelei is open (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_INDIGO_CLEARED), "not cleared by the guard")
end)
