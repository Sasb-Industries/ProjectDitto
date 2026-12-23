-- Goldenrod's station: in and out by the city door; the attendant blocks the platform and
-- the line is shut until FLAG_DITTO_RAILWAY_OPEN; then it runs to Saffron and Mauville.
local function toattendant()
    local ok = enter(C.MAP_GOLDENROD_CITY, 9, 13, C.MAP_GOLDENROD_MAGNET_TRAIN_STATION)
    expect(ok, "Goldenrod's station door (9,13) leads into the station (" .. where() .. ")")
    step(KEY.UP)
    ok = go(9, 10)
    expect(ok, "walked up to the attendant (" .. where() .. ")")
    face(KEY.UP)
    return ok
end

local function ride(choiceDowns, dest, x, y, name)
    interact()
    wait(150)
    hold(KEY.A, 4); wait(150) -- past the welcome; "Where to?" and the menu
    shot("johto_station_menu_" .. name)
    for _ = 1, choiceDowns do hold(KEY.DOWN, 4); wait(10) end
    hold(KEY.A, 4)
    for _ = 1, 30 do
        if map() == dest then break end
        hold(KEY.B, 4); wait(20)
    end
    waitmap(dest, 300); wait(150)
    shot("johto_station_arrive_" .. name)
    expect(at(dest, x, y), "the ride arrives at (" .. x .. "," .. y .. ") (" .. where() .. ")")
    expect(incontrol(), "and the player has control")
end

test(function()
    newgame()
    -- Out again through the door.
    enter(C.MAP_GOLDENROD_CITY, 9, 13, C.MAP_GOLDENROD_MAGNET_TRAIN_STATION)
    shot("johto_station_inside")
    local out = pushuntilmap(KEY.DOWN, 120) and waitmap(C.MAP_GOLDENROD_CITY, 200)
    wait(90)
    expect(out and at(C.MAP_GOLDENROD_CITY, 9, 14), "walking out returns below the station door (" .. where() .. ")")

    toattendant()
    expect(not step(KEY.UP), "the attendant blocks the way to the platform")
    interact()
    shot("johto_station_shut")
    dismiss()
    expect(at(C.MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 10), "with the line shut the player stays put (" .. where() .. ")")

    setflag(C.FLAG_DITTO_RAILWAY_OPEN)
    setflag(C.FLAG_DITTO_SAID_RAILWAY) -- the first talk's news is kthr_row16's
    face(KEY.UP)
    ride(0, C.MAP_SAFFRON_CITY_RAILWAY_STATION, 4, 4, "saffron")
    toattendant()
    ride(1, C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4, "mauville")
end)
