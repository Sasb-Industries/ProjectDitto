-- Pacifidlog's watcher says where sightings still to be seen happen. Screenshots: kmew_watcher_*.png.
local function talk(tag)
    warp(C.MAP_PACIFIDLOG_TOWN_HOUSE5, 9, 5); face(KEY.UP); interact()
    for i = 1, 8 do
        if hascontrol() then return i end
        wait(150); shot(tag .. "_" .. i); hold(KEY.A, 4)
    end
end

test(function()
    newgame()
    talk("kmew_watcher_none")
    setflag(C.FLAG_DITTO_MEW_SEEN_KANTO); setflag(C.FLAG_DITTO_MEW_SEEN_JOHTO); setflag(C.FLAG_DITTO_MEW_SEEN_HOENN)
    talk("kmew_watcher_all")
    setflag(C.FLAG_DITTO_MIRAGE_SOLID)
    talk("kmew_watcher_solid")
    expect(hascontrol(), "done")
end)
