-- The railway: ride, save the moment the player arrives, CONTINUE, ride on from there.
MAX_FRAMES = 60 * 60 * 20
local function ride(choice, dest, x, y, tag)
    local px, py = pos()
    local counter = at(C.MAP_GOLDENROD_MAGNET_TRAIN_STATION) and 10 or at(C.MAP_SAFFRON_CITY_RAILWAY_STATION) and 3 or 4
    expect(go(px, counter), "to the counter (" .. where() .. ")")
    face(KEY.UP); interact()
    expect(untilmenu(), "destination menu (" .. where() .. ")")
    for _ = 1, choice do hold(KEY.DOWN, 4); wait(10) end
    hold(KEY.A, 4); wait(60)
    for _ = 1, 30 do
        if at(dest) and hascontrol() then break end
        hold(KEY.A, 4); wait(40)
    end
    wait(60)
    expect(at(dest, x, y), "arrived (" .. where() .. ")")
    kridSaveContinue(tag)
end

test(function()
    newgame()
    setflag(C.FLAG_DITTO_RAILWAY_OPEN)
    setflag(C.FLAG_DITTO_SAID_RAILWAY)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    repel()
    kclkSet(1, 12)
    warp(C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4)
    ride(0, C.MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 11, "krid_rail_goldenrod")
    ride(0, C.MAP_SAFFRON_CITY_RAILWAY_STATION, 4, 4, "krid_rail_saffron")
    ride(1, C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 4, "krid_rail_mauville")
    kclkRelease()
end)
