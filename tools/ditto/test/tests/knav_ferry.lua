-- The SEAGALLOP offers NAVEL ROCK only once INDIGO is beaten, SUICUNE's battle is over and the fisherman's
-- rumour is heard: from VERMILION and ONE ISLAND, with and without islands 4-7. Its sailor takes the player back.
local function atVermilion()
    warp(C.MAP_VERMILION_CITY, 23, 33)
    face(KEY.RIGHT)
end
local function atOne()
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    face(KEY.DOWN)
end
local function size(at_, want, label)
    at_(); knavAsk()
    expect(knavMenuSize() == want, label .. ": " .. want .. " entries (" .. knavMenuSize() .. ")")
    shot("knav_menu_" .. label)
    press(KEY.B, 1, 30); knavSettle()
end

test(function()
    knavReady()
    -- The fisherman has nothing to tell until the sailors would go: INDIGO and SUICUNE's battle, both.
    local function quiet(label)
        interact(); wait(120); shot("knav_fisher_nobites")
        knavSettle()
        expect(not flag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR), "no rumour with " .. label)
    end
    clearflag(C.FLAG_DITTO_INDIGO_CLEARED); clearflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE)
    clearflag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR); setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)
    warp(C.MAP_VERMILION_CITY, 27, 29)
    face(KEY.UP); quiet("neither")
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE); quiet("SUICUNE only")
    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE); setflag(C.FLAG_DITTO_INDIGO_CLEARED); quiet("INDIGO only")
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE)
    interact(); wait(200); shot("knav_fisher_rumour1")
    for i = 2, 4 do hold(KEY.A, 4); wait(200); shot("knav_fisher_rumour" .. i) end
    knavSettle()
    expect(flag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR), "rumour heard")
    -- and on ONE ISLAND
    clearflag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR)
    warp(C.MAP_ONE_ISLAND_HARBOR, 11, 5)
    face(KEY.DOWN); interact(); wait(200); shot("knav_fisher_oneisland")
    knavSettle()
    expect(flag(C.FLAG_DITTO_HEARD_NAVEL_RUMOUR), "rumour heard on One Island")

    local conditions = {
        {"indigo", C.FLAG_DITTO_INDIGO_CLEARED},
        {"suicune", C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE},
        {"rumour", C.FLAG_DITTO_HEARD_NAVEL_RUMOUR},
    }
    for _, four in ipairs({false, true}) do
        if four then setflag(C.FLAG_DITTO_SEVII_4567_OPEN) else clearflag(C.FLAG_DITTO_SEVII_4567_OPEN) end
        local base = four and 6 or 4
        local tag = four and "4567" or "123"
        for _, missing in ipairs(conditions) do
            knavOpen(); clearflag(missing[2])
            size(atVermilion, base, "v_" .. tag .. "_no_" .. missing[1])
            size(atOne, base, "o_" .. tag .. "_no_" .. missing[1])
        end
        knavOpen()
        size(atVermilion, base + 1, "v_" .. tag .. "_open")
        size(atOne, base + 1, "o_" .. tag .. "_open")
    end

    -- Sail there from both ports, in both menus, and back.
    local navelIndex = {[false] = 3, [true] = 4}
    for _, four in ipairs({false, true}) do
        if four then setflag(C.FLAG_DITTO_SEVII_4567_OPEN) else clearflag(C.FLAG_DITTO_SEVII_4567_OPEN) end
        for _, port in ipairs({atVermilion, atOne}) do
            knavOpen()
            port(); knavAsk(); knavPick(navelIndex[four]); knavSettle()
            expect(at(C.MAP_KANTO_NAVEL_ROCK_HARBOR), "sailed to Navel Rock (" .. where() .. ")")
            shot("knav_harbor")
            face(KEY.DOWN); knavAsk(); knavPick(0); knavSettle()
            expect(at(C.MAP_VERMILION_CITY, 23, 32), "and back to Vermilion (" .. where() .. ")")
        end
    end
    -- page two's BACK still returns to page one
    knavOpen(); atVermilion(); knavAsk(); knavPick(5); wait(60)
    expect(knavMenuSize() == 6, "page two (" .. knavMenuSize() .. ")")
    knavPick(4); wait(90)
    expect(knavMenuSize() == 7, "BACK to page one with NAVEL ROCK (" .. knavMenuSize() .. ")")
    shot("knav_menu_back")
    press(KEY.B, 1, 30); knavSettle()
end)
