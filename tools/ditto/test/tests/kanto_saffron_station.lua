-- Saffron's railway station: in through the new door at (18,14), the attendant says the
-- line is not running yet, and out through the south exit mat at (4,9).
test(function()
    newgame()
    expect(enterdoor(C.MAP_SAFFRON_CITY, 18, 14, C.MAP_SAFFRON_CITY_RAILWAY_STATION), "the door at (18,14) leads into the station (" .. where() .. ")")
    shot("kanto_saffron_station_inside")
    expect(talkto(4, 2), "walked to the attendant (" .. where() .. ")")
    wait(60)
    shot("kanto_saffron_station_attendant")
    expect(dismiss() > 0 and not flag(C.FLAG_DITTO_RAILWAY_OPEN), "the attendant speaks; the railway is not open")
    expect(go(4, 9) and pushwarp(KEY.DOWN), "walked out over the exit mat (" .. where() .. ")")
    expect(at(C.MAP_SAFFRON_CITY, 18, 15) and hascontrol(), "back in Saffron below the station door (" .. where() .. ")")
    shot("kanto_saffron_station_outside")
end)
