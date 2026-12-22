-- Sorting in a battle's bag: the item picked is the one shown.
local function give()
    giveitem(C.ITEM_REPEL, 2); giveitem(C.ITEM_NUGGET, 1); giveitem(C.ITEM_ANTIDOTE, 9); giveitem(C.ITEM_POTION, 3)
end
local function sortByName()
    press(KEY.START, 1, 40); press(KEY.RIGHT, 1, 12); press(KEY.A, 1, 60)
end
local NAMED = table.concat({C.ITEM_ANTIDOTE, C.ITEM_NUGGET, C.ITEM_POTION, C.ITEM_REPEL}, ",")

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIDGEY, 30)
    give()

    -- in battle: sort, then throw away nothing and use the POTION shown third
    cmd(14, C.SPECIES_MAGIKARP, 2, 0)
    for _ = 1, 60 do if ktrInBattle() then break end wait(10) end
    wait(300); press(KEY.A, 2, 120) -- through the intro to the action menu
    wait(120)
    press(KEY.RIGHT, 1, 16); press(KEY.A, 1, 120) -- BAG
    shot("kbag_modes_battle_bag")
    sortByName()
    shot("kbag_modes_battle_sorted")
    expect(kbagOrder("items") == NAMED, "sorted in battle: " .. kbagOrder("items"))
    press(KEY.DOWN, 2, 12); press(KEY.A, 1, 60) -- the third entry
    shot("kbag_modes_battle_picked")
    expect(emu:read16(sym("gSpecialVar_ItemId")) == C.ITEM_POTION, "the third entry is the POTION")
end)
