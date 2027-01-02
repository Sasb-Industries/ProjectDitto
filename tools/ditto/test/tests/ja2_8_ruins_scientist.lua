-- Ruins of Alph: no scientist before the Inner Chamber's strange presence; once it has been met the scientist
-- waits at (11,15), stops the player at (11,14) or (10,15), walks them to the Research Center and does the
-- Unown Dex scene there; the lab's scientists and the printer's "doesn't work" sign.
test(function()
    ja2Start()
    ja2BeatMost()
    kclkSet(2, 12)
    warp(C.MAP_RUINS_OF_ALPH_OUTSIDE, 10, 17)
    expect(keObjectAt(11, 15) == nil, "no scientist yet")
    step(KEY.UP); step(KEY.UP)
    wait(30)
    expect(hascontrol() and map() == C.MAP_RUINS_OF_ALPH_OUTSIDE, "walking over (10,15) is harmless before the chamber scene")
    setflag(C.FLAG_JOHTO_A2_MADE_UNOWN_APPEAR)
    warp(C.MAP_RUINS_OF_ALPH_OUTSIDE, 10, 17)
    expect(keObjectAt(11, 15) ~= nil, "the scientist waits at (11,15)")
    shot("ja2_8_scientist_waits")
    step(KEY.UP); step(KEY.UP)
    wait(30); shot("ja2_8_scientist_stops")
    local t = ja2ReadAll(4)
    expect(ja2Has(t, "POKé DEX") or ja2Has(t, "DEX"), "the scientist asks to see the POKéDEX (got '" .. t:gsub("\n", " / "):sub(1, 90) .. "')")
    -- the walk: the scientist leads, the player follows; then the lab
    for i = 1, 400 do
        if map() == C.MAP_RUINS_OF_ALPH_RESEARCH_CENTER then break end
        if i == 80 then shot("ja2_8_walk") end
        hold(KEY.A, 4); wait(10)
    end
    expect(map() == C.MAP_RUINS_OF_ALPH_RESEARCH_CENTER, "the player is in the Research Center (" .. where() .. ")")
    wait(120); shot("ja2_8_lab_arrive")
    local lab = ja2ReadAll(24)
    expect(ja2Has(lab, "marked your") and ja2Has(lab, "UNOWN research"), "the Unown Dex scene played (got '" .. lab:gsub("\n", " / "):sub(1, 120) .. "')")
    expect(flag(C.FLAG_JOHTO_A2_GOT_UNOWN_DEX), "the Unown Dex flag is set")
    expect(var(C.VAR_JOHTO_A2_RUINS_SCENE) == 0, "the scene var is clear")
    shot("ja2_8_lab_after")
    expect(keObjectAt(2, 5) ~= nil, "the lab scientist stands at (2,5) afterwards")
    expect(hascontrol(), "control is back")
    -- the scientist does not return outside
    warp(C.MAP_RUINS_OF_ALPH_OUTSIDE, 10, 17)
    expect(keObjectAt(11, 15) == nil, "no scientist outside any more")
    -- the lab's own people
    local a = ja2WarpTalk(C.MAP_RUINS_OF_ALPH_RESEARCH_CENTER, 4, 6, KEY.UP, "ja2_8_sci1")
    expect(ja2Has(a, "wonder how many"), "scientist 1 after the Dex (got '" .. a:gsub("\n", " / ") .. "')")
end)
