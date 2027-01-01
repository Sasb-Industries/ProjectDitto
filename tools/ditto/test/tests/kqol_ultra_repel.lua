-- ULTRA REPEL: sold beside MAX REPEL, lasts 500 steps (more than a byte holds), is offered again
-- when it runs out, and every Repel costs a tenth of Emerald's price.
test(function()
    newgame()
    givemon(C.SPECIES_LAPRAS, 50, C.MOVE_SURF)
    local items = sym("gItems")
    for id, price in pairs({[C.ITEM_REPEL] = 35, [C.ITEM_SUPER_REPEL] = 50, [C.ITEM_MAX_REPEL] = 70, [C.ITEM_ULTRA_REPEL] = 100}) do
        expect(emu:read16(items + id * 44 + 16) == price, "item " .. id .. " costs " .. price)
    end

    -- bought from Lavender's clerk
    warp(C.MAP_LAVENDER_TOWN_MART, 4, 6); wait(30)
    expect(keCheckFrom(2, 5, KEY.UP) and not hascontrol(), "talked to the clerk")
    press(KEY.A, 1, 150)
    local list, at = emu:read32(sym("sMartInfo") + 8), nil
    for n = 0, 20 do
        local id = emu:read16(list + n * 2)
        if id == 0 then break end
        if id == C.ITEM_ULTRA_REPEL then at = n end
    end
    expect(at ~= nil, "Lavender sells ULTRA REPEL")
    press(KEY.A, 1, 150) -- BUY
    press(KEY.DOWN, at, 20); wait(40)
    shot("kqol_ultra_repel_mart")
    local money = ktrMoney()
    press(KEY.A, 1, 150); press(KEY.A, 1, 150)
    for _ = 1, 5 do if ktrMoney() ~= money then break end press(KEY.A, 1, 100) end
    expect(ktrMoney() == money - 100, "one costs 100 (" .. money .. " to " .. ktrMoney() .. ")")
    for _ = 1, 16 do if hascontrol() then break end press(KEY.B, 1, 60) end
    expect(kitmCount("items", C.ITEM_ULTRA_REPEL) == 1, "one in the bag")

    -- used from the offer when a Repel runs out
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12); wait(30)
    setvar(C.VAR_REPEL_STEP_COUNT, 1)
    hold(KEY.LEFT, 24); wait(60)
    expect(not hascontrol(), "the Repel runs out and another is offered")
    press(KEY.A, 1, 60) -- "wore off", then the question
    shot("kqol_ultra_repel_again")
    press(KEY.A, 1, 60)
    for _ = 1, 8 do if hascontrol() then break end press(KEY.A, 1, 60) end
    expect(var(C.VAR_REPEL_STEP_COUNT) == 500, "500 steps (" .. var(C.VAR_REPEL_STEP_COUNT) .. ")")
    expect(kitmCount("items", C.ITEM_ULTRA_REPEL) == 0, "and it is used up")
end)
