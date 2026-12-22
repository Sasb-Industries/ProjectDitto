-- Vermilion City's pier: the sailor checks for the S.S. TICKET on the way down to the ship
-- (and again each time the player comes back up), and says the ship has sailed once it has.
-- Oak's aide appears after Lt. Surge, speaks once, and leaves.
test(function()
    ka3Start()
    -- no ticket: the sailor stops the player and sends them back up the pier
    warp(C.MAP_VERMILION_CITY, 22, 31)
    walk(KEY.DOWN, 3)
    wait(60)
    shot("ka3_pier_1_ticket_check")
    expect(dismiss() > 0, "the sailor asks for a ticket and turns the player away")
    local x, y = pos()
    expect(at(C.MAP_VERMILION_CITY) and y == 32, "pushed back up the pier (" .. where() .. ")")
    expect(var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 0, "the ticket var is still 0")

    -- with the ticket flag (as Bill's cottage sets it), or the item alone
    setflag(C.FLAG_KANTO_GOT_SS_TICKET)
    warp(C.MAP_VERMILION_CITY, 22, 31)
    walk(KEY.DOWN, 2)
    wait(60)
    shot("ka3_pier_2_ticket_shown")
    expect(dismiss() > 0 and var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 1, "the ticket is shown and the way down is open")
    walk(KEY.DOWN, 2); wait(120)
    expect(at(C.MAP_SSANNE_EXTERIOR), "the pier leads onto the ship's deck (" .. where() .. ")")
    shot("ka3_pier_3_exterior")

    -- coming back up resets the check
    warp(C.MAP_VERMILION_CITY, 22, 34)
    walk(KEY.UP, 3)
    expect(var(C.VAR_KANTO_STORY_VERMILION_TICKET) == 0, "walking back up the pier resets the check")

    -- the ship has sailed
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 3)
    warp(C.MAP_VERMILION_CITY, 23, 31)
    walk(KEY.DOWN, 3)
    wait(60)
    shot("ka3_pier_4_sailed")
    expect(dismiss() > 0 and not at(C.MAP_SSANNE_EXTERIOR), "after sailing the sailor stops the player (" .. where() .. ")")

    -- Oak's aide: hidden until Lt. Surge is beaten, one talk, then gone on the next visit
    expect(flag(C.FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE), "the aide starts hidden")
    clearflag(C.FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE)
    warp(C.MAP_VERMILION_CITY, 25, 9)
    wait(60)
    expect(talkto(25, 7) or keTalkToGfx(keGfx("KANTO_SCIENTIST")), "reached the aide (" .. where() .. ")")
    wait(30); shot("ka3_aide")
    expect(dismiss() > 0 and flag(C.FLAG_KANTO_STORY_VERMILION_AIDE_TALKED), "the aide speaks and is marked as talked to")
    warp(C.MAP_VERMILION_CITY_HOUSE1, 4, 8)
    warp(C.MAP_VERMILION_CITY, 25, 9)
    wait(30)
    expect(flag(C.FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE), "after leaving and coming back the aide is gone")
end)
