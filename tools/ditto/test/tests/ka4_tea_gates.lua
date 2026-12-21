-- The Saffron gates on Routes 7 and 8: the thirsty guard turns the player back until he
-- is given TEA from the Celadon tea lady; once a guard has had it, the gates stay open
-- (VAR_KANTO_STORY_SAFFRON_GATES, shared with the Route 5 and 6 gates).
test(function()
    newgame()
    repel()
    -- Route 7 gate, no tea: turned back
    warp(C.MAP_ROUTE7_EAST_ENTRANCE, 2, 5)
    expect(go(5, 5), "gate 7: walked to before the guard's line (" .. where() .. ")")
    step(KEY.RIGHT)
    wait(40)
    expect(not hascontrol(), "gate 7: the guard stops the player")
    shot("ka4_gate_no_tea")
    dismiss()
    wait(40)
    expect(at(C.MAP_ROUTE7_EAST_ENTRANCE, 5, 5), "gate 7: pushed back west (" .. where() .. ")")

    -- Route 8 gate from the Route 8 side, no tea: turned back
    warp(C.MAP_ROUTE8_WEST_ENTRANCE, 10, 5)
    expect(go(7, 5), "gate 8: walked to before the guard's line (" .. where() .. ")")
    step(KEY.LEFT)
    wait(40)
    dismiss()
    wait(40)
    expect(at(C.MAP_ROUTE8_WEST_ENTRANCE, 7, 5), "gate 8: pushed back east (" .. where() .. ")")

    -- the tea lady
    warp(C.MAP_CELADON_CITY_CONDOMINIUMS_1F, 4, 12)
    expect(talkto(2, 9), "reached the tea lady (" .. where() .. ")")
    shot("ka4_tea_lady")
    advance()
    expect(ka4Count(C.ITEM_TEA) == 1 and flag(C.FLAG_KANTO_GOT_TEA), "the tea lady gives TEA")
    talkto(2, 9)
    dismiss()
    expect(ka4Count(C.ITEM_TEA) == 1, "no second TEA")

    -- Route 7 gate with tea: the guard drinks it and lets the player through
    warp(C.MAP_ROUTE7_EAST_ENTRANCE, 2, 5)
    expect(go(5, 5), "gate 7 with tea: walked to the guard's line (" .. where() .. ")")
    step(KEY.RIGHT)
    wait(40)
    shot("ka4_gate_tea")
    dismiss()
    wait(30)
    expect(ka4Count(C.ITEM_TEA) == 0, "the guard took the TEA")
    expect(var(C.VAR_KANTO_STORY_SAFFRON_GATES) == 1, "all four Saffron gates are open (the shared var)")
    expect(go(10, 5), "gate 7: walked through to the Saffron side (" .. where() .. ")")
    warp(C.MAP_ROUTE7_EAST_ENTRANCE, 2, 6)
    expect(go(10, 6) and hascontrol(), "gate 7: still open on a later visit (" .. where() .. ")")

    -- Route 8 gate: open too, no second drink
    warp(C.MAP_ROUTE8_WEST_ENTRANCE, 10, 5)
    expect(go(2, 5) and hascontrol(), "gate 8: open as well (" .. where() .. ")")
end)
