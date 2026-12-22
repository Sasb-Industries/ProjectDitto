-- A Pokemon caught with a full party keeps Kurt's ball in the PC box, and the ball survives a
-- real save, reset and CONTINUE (both box and party).
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end

test(function()
    newgame()
    -- Party Pokemon first: catch one with a Heavy Ball.
    givemon(C.SPECIES_PIKACHU, 30)
    giveitem(C.ITEM_HEAVY_BALL)
    kitmThrowBall("kmen_box_party", C.SPECIES_RATTATA, 5, false)
    dismiss(120); wait(60)
    expect(kitmMon(1).ball == C.ITEM_HEAVY_BALL, "the party Pokemon is in a Heavy Ball (" .. kitmMon(1).ball .. ")")
    -- Fill the party, then catch a second one with a Moon Ball: it goes to the PC.
    for _ = 1, 4 do givemon(C.SPECIES_PIKACHU, 30) end
    expect(emu:read8(SYM.gPlayerPartyCount) == 6, "the party is full")
    giveitem(C.ITEM_MOON_BALL)
    kitmThrowBall("kmen_box_pc", C.SPECIES_ZUBAT, 5, false)
    dismiss(400); wait(120)
    local kurt, rest = kmenBoxKurtBall(0)
    expect(kurt == 3 and rest == 0, "the boxed Zubat holds the Moon Ball (" .. tostring(kurt) .. ", " .. tostring(rest) .. ")")

    hold(KEY.START, 4); wait(40)
    press(KEY.DOWN, 2)
    hold(KEY.A, 4); wait(240)
    hold(KEY.A, 4); wait(400)
    shot("kmen_box_saved")
    dismiss()
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset(); wait(60)
    for _ = 1, 40 do
        if cb2() == (sym("CB2_MainMenu") & ~1) then break end
        hold(KEY.START, 4); wait(40)
    end
    wait(90)
    hold(KEY.A, 4); wait(600)
    local n = 0
    while not hascontrol() and n < 120 do wait(10); n = n + 1 end
    shot("kmen_box_continued")
    kurt = kmenBoxKurtBall(0)
    expect(kurt == 3, "after CONTINUE the boxed Zubat still holds the Moon Ball (" .. tostring(kurt) .. ")")
    expect(kitmMon(1).ball == C.ITEM_HEAVY_BALL, "after CONTINUE the party Pokemon is still in a Heavy Ball (" .. kitmMon(1).ball .. ")")
end)
