-- Species only seen: MOVES is withheld, EVOLUTION and TYPES are shown. An unseen family member
-- is a silhouette until it is seen. Going from species to species and back, and the Hoenn mode.
test(function()
    newgame()
    kmenNationalDex()
    kdexSet(1, true)
    kdexSet(92, false)  -- Gastly, seen only
    kdexSet(93, true)   -- Haunter; Gengar is unseen
    kdexEntry(92, 1); kdexData()
    local st = kdexState()
    expect(st ~= nil and st.species == C.SPECIES_GASTLY and st.count == 0, "Gastly, seen only: no move list")
    press(KEY.A, 1, 12); press(KEY.DOWN, 1, 12)
    expect(kdexState().list == 0 and kdexState().count == 0, "seen only: the lists stay shut")
    shot("kdex_seen_moves")
    press(KEY.RIGHT, 1, 30); shot("kdex_seen_evolution")
    press(KEY.RIGHT, 1, 30); shot("kdex_seen_types")
    press(KEY.B, 1, 150)
    -- on the info screen, DOWN goes to the next species seen; its pages follow it
    press(KEY.DOWN, 1, 200)
    hold(KEY.A, 4); wait(120)          -- the bar is still on DATA
    st = kdexState()
    expect(st ~= nil and st.species == C.SPECIES_HAUNTER and st.count > 0, "DOWN: Haunter's pages, with moves")
    shot("kdex_next_moves")
    press(KEY.RIGHT, 1, 30); shot("kdex_next_evolution")
    press(KEY.B, 1, 150)
    press(KEY.UP, 1, 200)
    hold(KEY.A, 4); wait(120)
    expect(kdexState() and kdexState().species == C.SPECIES_GASTLY, "UP: back to Gastly")
    press(KEY.B, 1, 150)
    -- the other info screen pages still work after the data pages
    press(KEY.LEFT, 1, 20); hold(KEY.A, 4); wait(150); shot("kdex_cancel_or_size")
    kdexClose()
    expect(hascontrol(), "back in the field")
end)
