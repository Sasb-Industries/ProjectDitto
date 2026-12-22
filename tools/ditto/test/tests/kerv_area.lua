-- The Pokedex AREA screen, through all three regions, fifty times: no memory left behind.
test(function()
    newgame()
    kmenNationalDex()
    for _, n in ipairs({1, 16, 133}) do kdexSet(n, true) end
    kdexEntry(16, 1)
    local base
    for i = 1, 50 do
        hold(KEY.A, 4); wait(150)
        if i == 1 then shot("kerv_area_first") end
        press(KEY.DOWN, 1, 90); press(KEY.DOWN, 1, 90); press(KEY.DOWN, 1, 90)
        if i == 50 then shot("kerv_area_last") end
        press(KEY.B, 1, 150)
        local used = kdexHeap()
        base = base or used
        if used ~= base then expect(false, "opening " .. i .. ": " .. used .. " bytes, was " .. base) return end
    end
    expect(true, "fifty openings, " .. base .. " bytes")
    kdexClose()
    expect(hascontrol(), "back in the field")
end)
