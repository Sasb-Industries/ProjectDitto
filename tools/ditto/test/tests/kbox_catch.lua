-- A catch with a full party and 15 full boxes goes to box 16; with all 16 full the ball is kept.
local function fill(boxes, empty)
    local p = sym("gPlayerParty")
    local words = {}
    for w = 0, 19 do words[w] = empty and 0 or emu:read32(p + w * 4) end
    for b = 1, boxes do
        for s = 0, 29 do
            for w = 0, 19 do emu:write32(kboxSlot(b, s) + w * 4, words[w]) end
        end
    end
end

local function battle()
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_WYNAUT, 5, 0)
    expect(kitmWaitBattleMenu(), "the battle menu is up")
end

local function throwBall(tag)
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20); hold(KEY.A, 4); wait(90)   -- BAG
    press(KEY.RIGHT, 1, 24)                             -- the balls pocket
    hold(KEY.A, 4); wait(40); hold(KEY.A, 4); wait(60)
    for i = 1, 60 do
        if i > 6 and not ktrInBattle() and hascontrol() then break end
        wait(60)
        if i <= 16 then shot(tag .. "_" .. i) end
        hold(KEY.B, 4); wait(20)
    end
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    for _ = 1, 6 do givemon(C.SPECIES_SNORLAX, 60) end
    giveitem(C.ITEM_MASTER_BALL, 2)
    fill(15)
    expect(not kboxAt(16, 0) and kboxAt(15, 29) ~= nil, "15 boxes full, box 16 empty")
    battle()
    throwBall("kbox_catch_1")
    wait(120); dismiss()
    local m = kboxAt(16, 0)
    expect(m and m.species == C.SPECIES_WYNAUT, "the catch is in box 16, slot 1")
    expect(kitmCount("balls", C.ITEM_MASTER_BALL) == 1, "one ball used")

    fill(16)
    battle()
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20); hold(KEY.A, 4); wait(90)
    press(KEY.RIGHT, 1, 24)
    hold(KEY.A, 4); wait(40); hold(KEY.A, 4); wait(150)
    shot("kbox_catch_2_full")
    expect(kitmCount("balls", C.ITEM_MASTER_BALL) == 1, "with all 16 boxes full the ball is kept")
end)
