-- A healing item used from the bag leaves the party open for the next use.
test(function()
    newgame()
    givemon(C.SPECIES_GYARADOS, 50)
    givemon(C.SPECIES_PIKACHU, 50)
    giveitem(C.ITEM_POTION, 3)
    local function hp(slot) return emu:read16(sym("gPlayerParty") + slot * 100 + 0x56) end
    local function setHp(slot, v) emu:write16(sym("gPlayerParty") + slot * 100 + 0x56, v) end
    setHp(0, 10); setHp(1, 10)
    kitmOpenBag(false)
    hold(KEY.A, 4); wait(40)             -- the Potion's menu
    hold(KEY.A, 4); wait(120)            -- USE: the party
    hold(KEY.A, 4); wait(200)            -- Gyarados
    shot("kqol_heal_first")
    hold(KEY.A, 4); wait(60)
    shot("kqol_heal_again")
    expect(hp(0) == 30 and not overworld(), "healed and still choosing (" .. hp(0) .. ")")
    press(KEY.DOWN, 1, 20)
    hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(60)
    expect(hp(1) == 30, "the second Potion heals Pikachu (" .. hp(1) .. ")")
    hold(KEY.B, 4); wait(120)
    shot("kqol_heal_backed_out")
    expect(kitmCount("items", C.ITEM_POTION) == 1, "B returns to the bag with one Potion left")
    -- the last one closes back to the bag by itself
    wait(60); hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(200)
    hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(150)
    shot("kqol_heal_last")
    expect(kitmCount("items", C.ITEM_POTION) == 0 and hp(0) == 50, "the last Potion is used (" .. hp(0) .. ")")
    leavemenus()
    expect(control(), "back in the field")
end)
