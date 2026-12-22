-- Kanto, player chose SQUIRTLE, full party: the BULBASAUR egg goes to the
-- incubator and Charmeleon to the PC.
test(function()
    kstrKantoStart(C.KANTO_STARTER_SQUIRTLE)
    kstrFillParty()
    warp(C.MAP_PALLET_TOWN_PROFESSOR_OAKS_LAB, 5, 5)
    face(KEY.UP)
    kstrAnswer(true, "kstr_ks_egg_offer"); kstrFinish("kstr_ks_egg_pc")
    local egg = kstrAt(kincSlot(1), false)
    expect(kstrCount() == 6 and kincCount() == 1 and egg and egg.egg and egg.species == C.SPECIES_BULBASAUR and not kstrBox(1),
        "BULBASAUR egg in the incubator (" .. tostring(egg and egg.species) .. ")")
    expect(flag(C.FLAG_KANTO_STORY_GOT_RIVAL_EGG), "egg flag")
    go(6, 4); face(KEY.UP)
    kstrAnswer(true, "kstr_ks_oak_offer"); kstrFinish("kstr_ks_oak_pc")
    local third = kstrBox(1)
    expect(third and third.species == C.SPECIES_CHARMELEON and not third.egg, "CHARMELEON in the PC (" .. tostring(third and third.species) .. ")")
    expect(flag(C.FLAG_KANTO_STORY_GOT_THIRD_STARTER) and objat(10, 4) == nil and not kstrBox(2), "once, ball gone")
    shot("kstr_ks_after")
end)
