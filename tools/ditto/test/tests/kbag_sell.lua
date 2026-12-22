-- Sorting on a mart's SELL list: the item sold is the one shown.
local function give()
    giveitem(C.ITEM_REPEL, 2); giveitem(C.ITEM_NUGGET, 1); giveitem(C.ITEM_ANTIDOTE, 9); giveitem(C.ITEM_POTION, 3)
end
local function sortByName()
    press(KEY.START, 1, 40); press(KEY.RIGHT, 1, 12); press(KEY.A, 1, 60)
end
local NAMED = table.concat({C.ITEM_ANTIDOTE, C.ITEM_NUGGET, C.ITEM_POTION, C.ITEM_REPEL}, ",")

test(function()
    -- a mart's SELL list
    newgame()
    give()
    warp(C.MAP_PEWTER_CITY_MART, 4, 6)
    expect(keCheckFrom(2, 5, KEY.UP) and not hascontrol(), "talked to the clerk")
    press(KEY.A, 1, 90)
    press(KEY.DOWN, 1, 20); press(KEY.A, 1, 150) -- SELL
    sortByName()
    shot("kbag_modes_sell_sorted")
    expect(kbagOrder("items") == NAMED, "sorted while selling: " .. kbagOrder("items"))
    local money = ktrMoney()
    press(KEY.DOWN, 1, 20)                        -- NUGGET
    press(KEY.A, 1, 150); press(KEY.A, 1, 150)    -- "I can pay", YES
    shot("kbag_modes_sell_done")
    for _ = 1, 4 do if ktrMoney() ~= money then break end press(KEY.A, 1, 100) end
    expect(ktrMoney() == money + 5000 and kitmCount("items", C.ITEM_NUGGET) == 0, "sold the NUGGET (" .. ktrMoney() .. ")")
end)
