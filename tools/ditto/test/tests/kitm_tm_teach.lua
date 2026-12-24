-- TM51-TM57 teach their moves through the real bag and party menu: each is used on a Pokemon
-- that can learn it (the move is learned and the TM is used up) and refused for one that
-- cannot (Magikarp: the TM stays). Screenshots in build/ditto-test/kitm_tm_*.png.
local CASES = {
    {"mudslap", C.ITEM_TM51, C.SPECIES_SANDSHREW, C.MOVE_MUD_SLAP},
    {"furycutter", C.ITEM_TM52, C.SPECIES_SCYTHER, C.MOVE_FURY_CUTTER},
    {"dynamicpunch", C.ITEM_TM53, C.SPECIES_MACHOP, C.MOVE_DYNAMIC_PUNCH},
    {"icywind", C.ITEM_TM54, C.SPECIES_LAPRAS, C.MOVE_ICY_WIND},
    {"dragonbreath", C.ITEM_TM55, C.SPECIES_DRATINI, C.MOVE_DRAGON_BREATH},
    {"headbutt", C.ITEM_TM56, C.SPECIES_RATTATA, C.MOVE_HEADBUTT},
    {"nightmare", C.ITEM_TM57, C.SPECIES_GASTLY, C.MOVE_NIGHTMARE},
}

test(function()
    newgame()
    for _, c in ipairs(CASES) do giveitem(c[2]) end
    giveitem(C.ITEM_TM01) -- so TM51 is not the first entry
    for _, c in ipairs(CASES) do
        local name, tm, species, move = table.unpack(c)
        cmd(7) -- clear the party
        givemon(species, 5)
        expect(not kitmHasMove(0, move), name .. ": the Pokemon starts without the move")
        kitmUseTM(tm, 1, "kitm_tm_" .. name)
        dismiss()
        expect(kitmHasMove(0, move), name .. ": the move is learned")
        expect(kitmCount("tmhm", tm) == 0, name .. ": the TM is used up")
        kitmCloseBag()
        giveitem(tm)
    end

    -- Refused: Magikarp learns none of them. The TM stays in the bag.
    for _, c in ipairs(CASES) do
        local name, tm, _, move = table.unpack(c)
        cmd(7)
        givemon(C.SPECIES_MAGIKARP, 5)
        kitmUseTM(tm, 1, "kitm_tm_refused_" .. name)
        dismiss()
        expect(not kitmHasMove(0, move), name .. ": Magikarp does not learn it")
        expect(kitmCount("tmhm", tm) == 1, name .. ": the TM stays in the bag")
        kitmCloseBag()
    end
end)
