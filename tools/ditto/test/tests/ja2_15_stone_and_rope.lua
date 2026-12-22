-- A held WATER STONE opens the Omanyte wall; an ESCAPE ROPE used in the Kabuto chamber marks its wall.
test(function()
    ja2Start()
    ja2BeatMost()
    giveitem(C.ITEM_WATER_STONE)
    hold(KEY.START, 4); wait(40)
    hold(KEY.DOWN, 4); wait(16); hold(KEY.A, 4); wait(120)       -- BAG
    hold(KEY.A, 4); wait(60)                                     -- the stone
    hold(KEY.RIGHT, 4); wait(16); hold(KEY.A, 4); wait(120)      -- GIVE
    hold(KEY.A, 4); wait(150)                                    -- the lead
    shot("ja2_15_given")
    for _ = 1, 8 do hold(KEY.B, 4); wait(60) end
    expect(hascontrol(), "back in the field (" .. where() .. ")")
    expect(ja2Count(C.ITEM_WATER_STONE) == 0, "the stone is held, not in the bag")
    warp(C.MAP_RUINS_OF_ALPH_OMANYTE_CHAMBER, 4, 4)
    wait(240)
    expect(flag(C.FLAG_JOHTO_A2_OPENED_OMANYTE_WALL), "held stone opens the wall")

    giveitem(C.ITEM_ESCAPE_ROPE)
    warp(C.MAP_RUINS_OF_ALPH_OUTSIDE, 12, 18)
    warp(C.MAP_RUINS_OF_ALPH_KABUTO_CHAMBER, 4, 8)
    wait(60)
    expect(not flag(C.FLAG_JOHTO_A2_OPENED_KABUTO_WALL), "shut before")
    emu:write16(emu:read32(sym("gSaveBlock1Ptr")) + 0x496, C.ITEM_ESCAPE_ROPE)
    hold(KEY.SELECT, 4); wait(120); shot("ja2_15_rope")
    hold(KEY.A, 4); wait(400)
    expect(flag(C.FLAG_JOHTO_A2_OPENED_KABUTO_WALL), "rope marks the wall (" .. where() .. ")")
    expect(not at(C.MAP_RUINS_OF_ALPH_KABUTO_CHAMBER), "and left the chamber")
end)
