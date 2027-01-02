-- The Kabuto puzzle's wall: a player who left before seeing it open (ESCAPE ROPE or DIG set the flag from
-- outside the scene) sees it open once on the next visit, and not again after that.
test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_A2_OPENED_KABUTO_WALL)
    clearflag(C.FLAG_JOHTO_A2_SAW_KABUTO_WALL_OPEN)
    warp(C.MAP_RUINS_OF_ALPH_KABUTO_CHAMBER, 4, 8)
    wait(40); shot("jp2_6_opening")
    for _ = 1, 30 do wait(20); if hascontrol() then break end end
    wait(20); shot("jp2_6_open")
    expect(hascontrol(), "control back")
    expect(flag(C.FLAG_JOHTO_A2_SAW_KABUTO_WALL_OPEN), "seen")
    warp(C.MAP_RUINS_OF_ALPH_KABUTO_CHAMBER, 4, 8)
    wait(40)
    expect(hascontrol(), "no scene the second time")
end)
