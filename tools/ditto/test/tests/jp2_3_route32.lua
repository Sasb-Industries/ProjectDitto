-- Route 32: the man at (18,8) stops an unready player every time, not only the first, and walking past him
-- once the Egg is fetched does not switch off the SLOWPOKETAIL salesman further down the route.
test(function()
    ja2Start()
    ja2BeatMost()
    clearflag(C.FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG)
    clearflag(C.FLAG_BADGE_JOHTO_1_GET)
    warp(C.MAP_ROUTE_32, 18, 7)
    for try = 1, 3 do
        step(KEY.DOWN)
        wait(60); ja2Read(nil, 120)
        for _ = 1, 10 do if hascontrol() then break end; hold(KEY.A, 4); wait(60) end
        wait(40)
        local x, y = pos()
        expect(hascontrol() and y <= 7, "try " .. try .. ": sent back north (" .. x .. "," .. y .. ")")
        if try == 2 then shot("jp2_3_second_try") end
        go(18, 7, {replans = 6})
    end
    setflag(C.FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG)
    setflag(C.FLAG_BADGE_JOHTO_1_GET)
    go(18, 7, {replans = 6})
    step(KEY.DOWN); wait(30)
    local _, y = pos()
    expect(y == 8 and hascontrol(), "free to pass once ready (" .. where() .. ")")
    -- walk on to the salesman without leaving the map
    local reached = go(7, 72, {replans = 60})
    if hascontrol() then step(KEY.UP) end
    wait(90); shot("jp2_3_salesman")
    local t = ja2Read(nil, 60)
    expect(ja2Has(t, "SLOWPOKETAIL"), "the salesman still speaks (" .. where() .. ", got '" .. t:gsub("\n", " / ") .. "')")
end)
