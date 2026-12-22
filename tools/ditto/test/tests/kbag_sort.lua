-- START sorts the open bag pocket by type, name or amount. TMs and berries have no sort,
-- the registered item stays registered, items can still be moved by hand, and the order
-- survives a save and reload.
local function sortBy(choice) -- 0 TYPE, 1 NAME, 2 AMOUNT, on the 2x2 menu
    press(KEY.START, 1, 40)
    if choice == 1 then press(KEY.RIGHT, 1, 12) elseif choice == 2 then press(KEY.DOWN, 1, 12) end
    press(KEY.A, 1, 50)
end
local function order(...) return table.concat({...}, ",") end

test(function()
    newgame()
    givemon(C.SPECIES_PIKACHU, 20)
    giveitem(C.ITEM_REPEL, 2); giveitem(C.ITEM_NUGGET, 1); giveitem(C.ITEM_ANTIDOTE, 9); giveitem(C.ITEM_POTION, 3)
    giveitem(C.ITEM_MACH_BIKE, 1); giveitem(C.ITEM_OLD_ROD, 1); giveitem(C.ITEM_COIN_CASE, 1)
    giveitem(C.ITEM_TM01, 1); giveitem(C.ITEM_ORAN_BERRY, 2)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write16(sb1 + 0x496, C.ITEM_OLD_ROD) -- registered

    kitmOpenBag(false)
    shot("kbag_sort_start")
    press(KEY.START, 1, 40)
    shot("kbag_sort_menu")
    press(KEY.B, 1, 40)
    shot("kbag_sort_cancelled")
    expect(kbagOrder("items") == order(C.ITEM_REPEL, C.ITEM_NUGGET, C.ITEM_ANTIDOTE, C.ITEM_POTION), "B changes nothing")

    sortBy(1)
    shot("kbag_sort_name")
    expect(kbagOrder("items") == order(C.ITEM_ANTIDOTE, C.ITEM_NUGGET, C.ITEM_POTION, C.ITEM_REPEL), "by name: " .. kbagOrder("items"))
    sortBy(2)
    shot("kbag_sort_amount")
    expect(kbagOrder("items") == order(C.ITEM_ANTIDOTE, C.ITEM_POTION, C.ITEM_REPEL, C.ITEM_NUGGET), "by amount: " .. kbagOrder("items"))
    expect(kitmCount("items", C.ITEM_ANTIDOTE) == 9 and kitmCount("items", C.ITEM_NUGGET) == 1, "quantities travel with their items")
    sortBy(0)
    shot("kbag_sort_type")
    expect(kbagOrder("items") == order(C.ITEM_POTION, C.ITEM_ANTIDOTE, C.ITEM_REPEL, C.ITEM_NUGGET), "by type: " .. kbagOrder("items"))

    -- moving by hand still works: SELECT on the first entry, down two, SELECT
    press(KEY.SELECT, 1, 30); press(KEY.DOWN, 2, 12); press(KEY.SELECT, 1, 40)
    expect(kbagOrder("items") == order(C.ITEM_ANTIDOTE, C.ITEM_POTION, C.ITEM_REPEL, C.ITEM_NUGGET), "moved by hand: " .. kbagOrder("items"))

    press(KEY.RIGHT, 1, 40); shot("kbag_sort_balls_empty")
    press(KEY.RIGHT, 1, 40); shot("kbag_sort_tm_no_hint")
    local tm = kbagOrder("tmhm")
    press(KEY.START, 1, 40); shot("kbag_sort_tm_start")
    expect(kbagOrder("tmhm") == tm, "START does nothing to TMs")
    press(KEY.RIGHT, 1, 40); shot("kbag_sort_berries_no_hint")
    press(KEY.RIGHT, 1, 40)
    press(KEY.START, 1, 40); shot("kbag_sort_key_menu")
    press(KEY.RIGHT, 1, 12); press(KEY.A, 1, 50)
    shot("kbag_sort_key_name")
    expect(kbagOrder("key") == order(C.ITEM_COIN_CASE, C.ITEM_MACH_BIKE, C.ITEM_OLD_ROD), "key items by name: " .. kbagOrder("key"))
    expect(emu:read16(sb1 + 0x496) == C.ITEM_OLD_ROD, "OLD ROD is still registered")
    kitmCloseBag()

    ja9bSaveContinue()
    expect(kbagOrder("items") == order(C.ITEM_ANTIDOTE, C.ITEM_POTION, C.ITEM_REPEL, C.ITEM_NUGGET), "order kept after reload: " .. kbagOrder("items"))
    expect(kbagOrder("key") == order(C.ITEM_COIN_CASE, C.ITEM_MACH_BIKE, C.ITEM_OLD_ROD), "key order kept")
end)
