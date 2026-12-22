-- HM10 Rock Climb on Route 23: the rock face across the foot of the badge gate is the only
-- way to Victory Road. Without the HM it only hints; the columns beside the climbable path
-- are plain walls; with HM10, Johto's eighth badge and a Pokemon that can learn it the
-- player climbs up, walks on to Victory Road, and can climb back down. Also from the
-- party menu.
local function useclimb(name)
    interact()
    wait(170)
    if name then shot(name .. "_prompt") end
    press(KEY.A, 1, 10) -- YES
    for i = 1, 30 do
        hold(KEY.B, 4); wait(16) -- "<MON> used ROCK CLIMB!"
        if i == 3 and name then shot(name .. "_mid") end
        if hascontrol() then break end
    end
    wait(20)
end

test(function()
    newgame()
    setvar(C.VAR_KANTO_ROUTE23, 8) -- the badge guards have been passed (tested in kret_route23.lua)
    givemon(C.SPECIES_RHYDON, 60) -- can learn HM10; does not know it
    repel() -- the grass below the rock face would otherwise start wild battles

    -- Without the HM: blocked, with a hint.
    warp(C.MAP_ROUTE23, 13, 67)
    walk(KEY.UP, 4)
    expect(at(C.MAP_ROUTE23, 13, 65), "the rock face stops the player at (13,65) (" .. where() .. ")")
    interact()
    shot("kanto_rock_climb_hint")
    expect(dismiss() > 0, "and pressing A shows the climbable-wall hint")
    -- Running into it does nothing odd.
    hold(KEY.UP | KEY.B, 40); wait(20)
    expect(at(C.MAP_ROUTE23, 13, 65) and hascontrol(), "running into it changes nothing (" .. where() .. ")")

    -- The columns that are not part of the climb are plain walls, even with the HM.
    giveitem(C.ITEM_HM10)
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    for _, x in ipairs({10, 15, 17}) do
        warp(C.MAP_ROUTE23, x, 66)
        walk(KEY.UP, 3)
        local px, py = pos()
        expect(py == 65, "column " .. x .. ": stopped below the rock face (" .. where() .. ")")
        interact()
        expect(dismiss() == 0 and at(C.MAP_ROUTE23, x, 65), "column " .. x .. ": no Rock Climb here (" .. where() .. ")")
    end

    -- Climbing up.
    warp(C.MAP_ROUTE23, 13, 66)
    walk(KEY.UP, 1)
    useclimb("kanto_rock_climb_up")
    shot("kanto_rock_climb_landed")
    expect(at(C.MAP_ROUTE23, 13, 61) and hascontrol(), "climbed up to (13,61) (" .. where() .. ")")
    -- After landing the player walks, talks and uses doors normally.
    expect(walk(KEY.UP, 2) == 2, "and walks on north (" .. where() .. ")")
    expect(go(5, 29), "walked to the Victory Road door (" .. where() .. ")")
    shot("kanto_rock_climb_victory_road_door")
    expect(pushwarp(KEY.UP) and at(C.MAP_KANTO_VICTORY_ROAD_1F) and hascontrol(), "and went into Victory Road (" .. where() .. ")")
    shot("kanto_rock_climb_victory_road")
    pushwarp(KEY.DOWN)
    expect(at(C.MAP_ROUTE23) and hascontrol(), "and back out (" .. where() .. ")")

    -- Climbing down.
    expect(go(14, 61), "walked back to the top of the climb (" .. where() .. ")")
    face(KEY.DOWN)
    useclimb("kanto_rock_climb_down")
    expect(at(C.MAP_ROUTE23, 14, 65) and hascontrol(), "climbed down to (14,65) (" .. where() .. ")")
    repel() -- renewed: the walk to Victory Road used it up
    expect(walk(KEY.DOWN, 1) == 1, "and walks on south (" .. where() .. ")")
    shot("kanto_rock_climb_down_landed")

    -- From the party menu, with a Pokemon that knows the move: START, POKEMON, the
    -- Pokemon, ROCK CLIMB (listed after SUMMARY).
    givemon(C.SPECIES_MACHAMP, 60, C.MOVE_ROCK_CLIMB)
    setflag(C.FLAG_SYS_POKEMON_GET)
    warp(C.MAP_ROUTE23, 13, 66)
    walk(KEY.UP, 1)
    press(KEY.START, 1, 30); press(KEY.A, 1, 60)
    press(KEY.DOWN, 1, 20) -- the Machamp, second in the party
    press(KEY.A, 1, 30); press(KEY.DOWN, 1, 20)
    shot("kanto_rock_climb_party_menu")
    press(KEY.A, 1, 60)
    for _ = 1, 20 do if at(C.MAP_ROUTE23, 13, 61) and hascontrol() then break end wait(30) end
    expect(at(C.MAP_ROUTE23, 13, 61) and hascontrol(), "Rock Climb from the party menu climbs the wall (" .. where() .. ")")

    -- On the Mach Bike: riding into the wall stops; Rock Climb carries player and bike over.
    giveitem(C.ITEM_MACH_BIKE)
    warp(C.MAP_ROUTE23, 13, 67)
    emu:write16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496, C.ITEM_MACH_BIKE) -- register it for SELECT
    press(KEY.SELECT, 1, 60)
    expect(emu:read8(SYM.gPlayerAvatar) & 2 ~= 0, "the player is on the Mach Bike")
    hold(KEY.UP, 60); wait(20)
    expect(at(C.MAP_ROUTE23, 13, 65) and hascontrol(), "riding into the rock face stops at it (" .. where() .. ")")
    useclimb()
    shot("kanto_rock_climb_bike")
    expect(at(C.MAP_ROUTE23, 13, 61) and hascontrol(), "and Rock Climb works on the bike (" .. where() .. ")")
end)
