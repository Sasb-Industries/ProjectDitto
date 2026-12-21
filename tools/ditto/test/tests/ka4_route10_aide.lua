-- Route 10 Pokemon Center: Oak's aide wants twenty species caught before giving the
-- EVERSTONE; with fewer, he says how many are missing and gives nothing.
test(function()
    newgame()
    warp(C.MAP_ROUTE10_POKEMON_CENTER_1F, 3, 6)
    expect(talkto(12, 5), "reached the aide (" .. where() .. ")")
    shot("ka4_route10_aide_talk")
    local asked = untilmenu(60)
    shot("ka4_route10_aide_question")
    expect(asked, "he asks whether the player has caught twenty")
    hold(KEY.A, 4); wait(30) -- YES
    shot("ka4_route10_aide")
    dismiss()
    expect(ka4Count(C.ITEM_EVERSTONE) == 0 and not flag(C.FLAG_KANTO_GOT_EVERSTONE_FROM_OAKS_AIDE),
           "no EVERSTONE with too few caught")
end)
