-- The STARGAZER's and the STAR CHART's lines once all seven are granted, and once JIRACHI is met.
test(function()
    kwishReady()
    kwishAllDone()
    warp(C.MAP_RUSTBORO_CITY, 26, 41)
    local function chart(tag, party, label)
        kitmOpenBag(party); kitmGoPocket(4)
        hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(200)
        hold(KEY.A, 4); wait(150)
        expect(inscript(label), tag .. ": its line is up")
        shot(tag)
        for _ = 1, 8 do hold(KEY.A, 4); wait(100); if menuopen() then break end end
        for _ = 1, 12 do hold(KEY.B, 4); wait(80); if hascontrol() then break end end
        expect(hascontrol(), tag .. ": closes")
    end
    face(KEY.UP); interact(); wait(120); shot("kwish_gazer_alldone")
    advance(60)
    chart("kwish_chart_alldone", true, "DittoWish_EventScript_UseChart")
    setflag(C.FLAG_JOHTO_WISH_CAUGHT_JIRACHI)
    face(KEY.UP); interact(); wait(120); shot("kwish_gazer_after")
    advance(60)
    chart("kwish_chart_met", false, "DittoWish_EventScript_ChartMet")
end)
