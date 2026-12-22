-- Sorting on the PC's DEPOSIT list: the item deposited is the one shown.
local function give()
    giveitem(C.ITEM_REPEL, 2); giveitem(C.ITEM_NUGGET, 1); giveitem(C.ITEM_ANTIDOTE, 9); giveitem(C.ITEM_POTION, 3)
end
local function sortByName()
    press(KEY.START, 1, 40); press(KEY.RIGHT, 1, 12); press(KEY.A, 1, 60)
end
local NAMED = table.concat({C.ITEM_ANTIDOTE, C.ITEM_NUGGET, C.ITEM_POTION, C.ITEM_REPEL}, ",")

test(function()
    newgame()
    -- the bedroom PC's DEPOSIT list
    give()
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 0, 2)
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    press(KEY.A, 1, 100)          -- past "booted up the PC"
    shot("kbag_modes_pc_menu")
    press(KEY.A, 1, 90)           -- ITEM STORAGE
    press(KEY.DOWN, 1, 20); press(KEY.A, 1, 150) -- DEPOSIT (under WITHDRAW)
    shot("kbag_modes_deposit")
    sortByName()
    shot("kbag_modes_deposit_sorted")
    expect(kbagOrder("items") == NAMED, "sorted while depositing: " .. kbagOrder("items"))
    local before = kbagPCCount(C.ITEM_NUGGET)
    press(KEY.DOWN, 1, 20); press(KEY.A, 1, 150); press(KEY.A, 1, 150)
    shot("kbag_modes_deposit_done")
    expect(kbagPCCount(C.ITEM_NUGGET) == before + 1 and kitmCount("items", C.ITEM_NUGGET) == 0, "deposited the NUGGET")
end)
