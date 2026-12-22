-- Johto's authored morning, day and night palettes follow the pinned clock. Look at the
-- screenshots kclk_route29_{morning,day,night}.png.
test(function()
    newgame()
    local PLTT = sym("gPlttBufferUnfaded")
    local function snapshot()
        local t = {}
        for i = 0, 15 * 16 - 1 do t[#t + 1] = emu:read16(PLTT + 2 * i) end
        return table.concat(t, ",")
    end
    local snaps = {}
    for _, p in ipairs({{"morning", 6}, {"day", 12}, {"night", 22}}) do
        warp(C.MAP_ROUTE_29, 30, 10)
        kclkSet(3, p[2])
        wait(200) -- the overworld checks the clock about once a second
        snaps[p[1]] = snapshot()
        shot("kclk_route29_" .. p[1])
    end
    expect(snaps.morning ~= snaps.day, "morning palettes differ from day")
    expect(snaps.night ~= snaps.day, "night palettes differ from day")
    expect(snaps.morning ~= snaps.night, "morning palettes differ from night")
    -- changing the hour while standing still reloads the palettes
    kclkSet(3, 12); wait(200)
    local before = snapshot()
    kclkSet(3, 22); wait(200)
    expect(snapshot() ~= before, "palettes changed in place when the hour moved from day to night")
    kclkRelease()
end)
