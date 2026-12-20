-- The railway's Mauville end: the station door, the attendant before and after the line
-- opens, Route 135 opening it on the way home, and rides to Goldenrod and Saffron.

-- Talks to the attendant (the player stands below the counter, facing up) and picks
-- menu entry `choice` (0 or 1). Returns once the player has control again.
local function ride(choice)
    interact()
    expect(untilmenu(), "the attendant opens the destination menu")
    shot("hoenn_rail_menu_" .. choice)
    for _ = 1, choice do hold(KEY.DOWN, 4); wait(10) end
    hold(KEY.A, 4); wait(30)
    advance()
end

test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF)

    -- The door at Mauville (37,15).
    warp(C.MAP_MAUVILLE_CITY, 37, 16)
    shot("hoenn_rail_01_mauville_door")
    local m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_MAUVILLE_CITY_RAILWAY_STATION), "Mauville's door at (37,15) leads into the station (" .. where() .. ")")
    shot("hoenn_rail_02_station")
    local x, y = pos()
    log("arrived in the station at " .. where())

    -- Before the line opens.
    expect(go(7, 4), "walk to the counter (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("hoenn_rail_03_not_running")
    for _ = 1, 10 do
        if inscript("DittoRailway_EventScript_NotRunning") then break end
        hold(KEY.B, 4); wait(20)
    end
    expect(inscript("DittoRailway_EventScript_NotRunning"), "the attendant says the line is not running")
    dismiss()

    -- And back out to Mauville.
    expect(go(x, y), "walk back to the door mat (" .. where() .. ")")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_MAUVILLE_CITY, 37, 16), "the mat leads back out below the door at (37,16) (" .. where() .. ")")

    -- Route 135 without the eighth Johto badge opens nothing.
    setflag(C.FLAG_BADGE05_GET)
    warp(C.MAP_ROUTE135, 5, 15)
    expect(not flag(C.FLAG_DITTO_RAILWAY_OPEN) and not flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "Route 135 without Johto's eighth badge opens nothing")

    -- The eighth Johto badge alone is not enough: the railway waits for Indigo.
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_TIDAL_HOLLOW_EAST, 16, 20)
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_ROUTE135), "out onto Route 135 before Indigo (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_RAILWAY_OPEN) and not flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "before Indigo, Route 135 opens nothing")

    -- With Indigo beaten too, walking out of Tidal Hollow onto Route 135 opens the railway.
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    warp(C.MAP_TIDAL_HOLLOW_EAST, 16, 20)
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_ROUTE135), "out onto Route 135 (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_RAILWAY_OPEN), "with the badge, Route 135 sets FLAG_DITTO_RAILWAY_OPEN")
    expect(flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "and FLAG_DITTO_RETURNED_TO_HOENN")

    -- Ride to Goldenrod.
    warp(C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4)
    face(KEY.UP)
    ride(0)
    shot("hoenn_rail_04_goldenrod")
    expect(at(C.MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 11), "riding to Goldenrod arrives at (9,11) (" .. where() .. ")")
    expect(control(), "with the player in control")
    local moved = step(KEY.DOWN) or step(KEY.LEFT) or step(KEY.RIGHT) or step(KEY.UP)
    expect(moved, "and able to walk (" .. where() .. ")")

    -- Ride to Saffron.
    warp(C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4)
    face(KEY.UP)
    ride(1)
    shot("hoenn_rail_05_saffron")
    expect(at(C.MAP_SAFFRON_CITY_RAILWAY_STATION, 4, 4), "riding to Saffron arrives at (4,4) (" .. where() .. ")")
    expect(control(), "with the player in control")
    moved = step(KEY.DOWN) or step(KEY.LEFT) or step(KEY.RIGHT) or step(KEY.UP)
    expect(moved, "and able to walk (" .. where() .. ")")

    -- Cancelling with B.
    warp(C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4)
    face(KEY.UP)
    interact()
    untilmenu()
    hold(KEY.B, 4); wait(30)
    dismiss()
    expect(at(C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4) and control(), "B at the menu cancels and keeps the player in the station (" .. where() .. ")")
end)
