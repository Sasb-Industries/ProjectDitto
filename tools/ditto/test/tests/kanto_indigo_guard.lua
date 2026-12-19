-- Indigo Plateau's placeholder league guard: refuses without all eight Kanto badges,
-- then without Johto's eighth, and with everything sets FLAG_DITTO_INDIGO_CLEARED.
-- He stands in front of the door to the league rooms, which stays shut.
local function talk(name)
    interact()
    shot("kanto_indigo_" .. name)
    return dismiss()
end

test(function()
    newgame()
    expect(enterdoor(C.MAP_INDIGO_PLATEAU_EXTERIOR, 11, 6, C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F), "entered the Indigo Plateau building (" .. where() .. ")")
    expect(go(4, 3), "walked to the guard (" .. where() .. ")")
    face(KEY.UP)
    kantobadges(7)
    expect(talk("need_kanto") > 0 and not flag(C.FLAG_DITTO_INDIGO_CLEARED), "seven Kanto badges: refused")
    setflag(C.FLAG_BADGE_KANTO_8_GET)
    expect(talk("need_johto") > 0 and not flag(C.FLAG_DITTO_INDIGO_CLEARED), "eight Kanto badges, no Johto 8: refused")
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    expect(talk("cleared") > 0 and flag(C.FLAG_DITTO_INDIGO_CLEARED), "every badge: FLAG_DITTO_INDIGO_CLEARED is set")
    expect(talk("again") > 0 and hascontrol(), "a later talk only congratulates")
    expect(not step(KEY.UP) and at(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3), "the guard still blocks the league door (" .. where() .. ")")
end)
