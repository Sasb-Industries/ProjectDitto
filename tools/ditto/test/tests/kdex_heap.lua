-- Fifty openings of the data pages and the chart leave no memory behind.
test(function()
    newgame()
    kmenNationalDex()
    for _, n in ipairs({1, 133, 151, 265}) do kdexSet(n, true) end
    local field = kdexHeap()
    kdexEntry(133, 1)
    local info
    for i = 1, 50 do
        if i == 1 then kdexData() else hold(KEY.A, 4); wait(120) end
        if not expect(kdexState() ~= nil, "opening " .. i) then return end
        press(KEY.RIGHT, 1, 12); press(KEY.RIGHT, 1, 12); press(KEY.RIGHT, 1, 40) -- through all four pages
        press(KEY.SELECT, 1, 12); press(KEY.B, 1, 12)
        press(KEY.B, 1, 130)
        info = info or kdexHeap()
        expect(kdexHeap() == info and kdexState() == nil, "opening " .. i .. ": " .. kdexHeap() .. " bytes, as before " .. info)
    end
    shot("kdex_heap_info")
    kdexClose()
    expect(hascontrol(), "back in the field")
    expect(kdexHeap() <= field, "the field's heap is as it was (" .. kdexHeap() .. " / " .. field .. ")")
end)
