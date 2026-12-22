-- Story thread row 16: the first attendant talked to after the line opens says so, once, at any station.
test(function()
    newgame(); repel()
    kthrWatch({running = "running again", toHoenn = "line to HOENN"})
    warp(C.MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 10); face(KEY.UP)
    expect(not kthrTalked("running"), "before it opens: nothing")
    setflag(C.FLAG_DITTO_RAILWAY_OPEN)
    for i, s in ipairs({{C.MAP_GOLDENROD_MAGNET_TRAIN_STATION, 9, 10, "Goldenrod"},
                        {C.MAP_SAFFRON_CITY_RAILWAY_STATION, 4, 3, "Saffron"},
                        {C.MAP_MAUVILLE_CITY_RAILWAY_STATION, 7, 3, "Mauville"}}) do
        clearflag(C.FLAG_DITTO_SAID_RAILWAY); kthrForget("running"); kthrForget("toHoenn")
        warp(s[1], s[2], s[3]); face(KEY.UP)
        interact(); dismiss()
        expect(kthrSaw("running") > 0, s[4] .. ": announced")
        expect((kthrSaw("toHoenn") > 0) == (i < 3), s[4] .. ": 'to HOENN' only away from Hoenn")
        kthrForget("running"); face(KEY.UP); interact(); dismiss()
        expect(kthrSaw("running") == 0, s[4] .. ": once")
    end
end)
