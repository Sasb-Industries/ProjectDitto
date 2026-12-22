-- TM58-TM61 (Curse, Zap Cannon, Sweet Scent, Detect) teach through the real bag and party menu
-- and are refused for Magikarp (the TM stays).
local CASES = {
    {"curse", C.ITEM_TM58, C.SPECIES_SNORLAX, C.MOVE_CURSE},
    {"zapcannon", C.ITEM_TM59, C.SPECIES_MAGNEMITE, C.MOVE_ZAP_CANNON},
    {"sweetscent", C.ITEM_TM60, C.SPECIES_CHIKORITA, C.MOVE_SWEET_SCENT},
    {"detect", C.ITEM_TM61, C.SPECIES_MACHOP, C.MOVE_DETECT},
}

test(function()
    newgame()
    giveitem(C.ITEM_TM01)
    for _, c in ipairs(CASES) do giveitem(c[2]) end
    for _, c in ipairs(CASES) do
        local name, tm, species, move = table.unpack(c)
        cmd(7)
        givemon(species, 5)
        expect(not kitmHasMove(0, move), name .. ": the Pokemon starts without the move")
        kitmUseTM(tm, 1, "ktm2_" .. name)
        dismiss()
        expect(kitmHasMove(0, move), name .. ": the move is learned")
        expect(kitmCount("tmhm", tm) == 0, name .. ": the TM is used up")
        kitmCloseBag()
        giveitem(tm)
    end
    for _, c in ipairs(CASES) do
        local name, tm, _, move = table.unpack(c)
        cmd(7)
        givemon(C.SPECIES_MAGIKARP, 5)
        kitmUseTM(tm, 1, "ktm2_refused_" .. name)
        dismiss()
        expect(not kitmHasMove(0, move), name .. ": Magikarp does not learn it")
        expect(kitmCount("tmhm", tm) == 1, name .. ": the TM stays in the bag")
        kitmCloseBag()
    end
end)
