-- The ferry: Vermilion with and without a ticket, before and after the S.S. Anne has sailed, stops 4-7
-- only once Celio has the RUBY, and the way home from an island.
test(function()
    ksstStart(7)
    setvar(C.VAR_KANTO_SEVII, 5)
    giveitem(C.ITEM_TRI_PASS)

    -- One Island -> Vermilion mid-quest
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY, 23, 32), "home to Vermilion before the quest ends (" .. where() .. ")")
    shot("ksst_vermilion_arrive")

    -- No S.S. TICKET: the checkpoint offers the Seagallop; NO walks back up
    step(KEY.DOWN)
    wait(100)
    shot("ksst_vermilion_offer")
    dismiss()
    local _, y = pos()
    expect(y == 32, "declined, walked back up (" .. where() .. ")")

    -- Yes, then Three Island (the list is ONE, TWO, THREE)
    step(KEY.DOWN)
    wait(200)
    for i = 1, 4 do
        shot("ksst_vermilion_step" .. i)
        hold(KEY.A, 4); wait(240)
        if i == 3 then break end
    end
    hold(KEY.A, 4); wait(240) -- YES; the destinations open
    shot("ksst_vermilion_menu")
    for _ = 1, 2 do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
    ksstRun("vsail", 4)
    expect(at(C.MAP_THREE_ISLAND_HARBOR), "sailed to Three Island (" .. where() .. ")")

    -- The ship gone, the same
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 3)
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY), "back to Vermilion (" .. where() .. ")")
    step(KEY.DOWN)
    wait(200)
    for _ = 1, 4 do if menuopen() then break end wait(30) end
    hold(KEY.DOWN, 4); wait(16)
    shot("ksst_vermilion_gone_menu")
    hold(KEY.A, 4); wait(60)
    ksstRun("gsail", 4)
    expect(at(C.MAP_TWO_ISLAND_HARBOR), "sailed to Two Island with the S.S. Anne gone (" .. where() .. ")")

    -- With the RUBY handed over: page one with MORE, then 4-7, and back from Four Island
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_DITTO_SEVII_4567_OPEN)
    face(KEY.DOWN); hold(KEY.A, 4); wait(240)
    shot("ksst_indigo_page1")
    for _ = 1, 4 do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
    shot("ksst_indigo_page2")
    hold(KEY.A, 4); wait(60)
    ksstRun("four", 100)
    expect(at(C.MAP_FOUR_ISLAND_HARBOR), "sailed to Four Island (" .. where() .. ")")
    ksstSail(0)
    expect(at(C.MAP_VERMILION_CITY), "and home from Four Island (" .. where() .. ")")
end)
