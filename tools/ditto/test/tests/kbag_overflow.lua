-- With no room in the BAG, an item ball, a hidden item, a berry tree and a purchase go to
-- the item PC with a message; with the PC full too, the item stays where it is. The PC
-- keeps them through a save and reload.
local function has(t, s) return t:find(s, 1, true) ~= nil end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_PIDGEY, 10)
    repel()
    kbagFillItems()
    expect(#kitmSlots("items") == 30, "the Items pocket is full")

    -- item ball
    warp(C.MAP_ROUTE104, 5, 9)
    face(KEY.UP)
    local t = kbagRead("kbag_over_ball")
    expect(has(t, "sent to your PC"), "item ball message: " .. t)
    expect(kbagPCCount(C.ITEM_POTION) == 2 and flag(C.FLAG_ITEM_ROUTE_104_POTION), "the POTION is in the PC and the ball is gone")

    -- hidden item
    warp(C.MAP_ROUTE104, 7, 7)
    face(KEY.UP)
    t = kbagRead("kbag_over_hidden")
    expect(has(t, "sent to your PC"), "hidden item message: " .. t)
    expect(kbagPCCount(C.ITEM_SUPER_POTION) == 1 and flag(C.FLAG_HIDDEN_ITEM_ROUTE_104_SUPER_POTION), "the SUPER POTION is in the PC")

    -- berry tree, with 999 of that berry already held
    giveitem(C.ITEM_ORAN_BERRY, 999)
    warp(C.MAP_ROUTE102, 24, 3)
    face(KEY.UP)
    hold(KEY.A, 4)
    local seen = {}
    for page = 1, 9 do
        wait(170); shot("kbag_over_berry_" .. page)
        seen[#seen + 1] = keMessage()
        if hascontrol() then break end
        hold(KEY.A, 4); wait(20)
        if hascontrol() then break end
    end
    t = table.concat(seen, " / "):gsub("\n", " ")
    expect(has(t, "sent to your PC"), "berry message: " .. t)
    expect(kbagPCCount(C.ITEM_ORAN_BERRY) > 0 and kitmCount("berries", C.ITEM_ORAN_BERRY) == 999, "the berries are in the PC (" .. kbagPCCount(C.ITEM_ORAN_BERRY) .. ")")

    -- a purchase
    warp(C.MAP_PEWTER_CITY_MART, 4, 6)
    expect(keCheckFrom(2, 5, KEY.UP) and not hascontrol(), "talked to the clerk")
    press(KEY.A, 1, 90); press(KEY.A, 1, 120)
    press(KEY.DOWN, 2, 30)          -- SUPER POTION
    press(KEY.A, 1, 90)             -- how many
    press(KEY.A, 1, 120)            -- one; asks to confirm
    local money = ktrMoney()
    for _ = 1, 6 do                 -- through the question and YES, until the money moves
        if ktrMoney() ~= money then break end
        press(KEY.A, 1, 100)
    end
    wait(60); shot("kbag_over_shop")
    expect(ktrMoney() == money - 700, "paid for it")
    expect(kbagPCCount(C.ITEM_SUPER_POTION) == 2, "the bought SUPER POTION is in the PC")
    press(KEY.A, 1, 60); press(KEY.B, 1, 120)
    for _ = 1, 20 do if hascontrol() then break end press(KEY.B, 1, 40) end

    ja9bSaveContinue()
    expect(kbagPCCount(C.ITEM_POTION) == 2 and kbagPCCount(C.ITEM_SUPER_POTION) == 2, "the PC kept them after a reload")

    -- bag and PC both full: the ball stays
    kbagFillPC(C.ITEM_NUGGET)
    warp(C.MAP_VIRIDIAN_FOREST, 21, 35)
    face(KEY.UP)
    t = kbagRead("kbag_over_both_full")
    expect(not flag(C.FLAG_KANTO_ITEM_VIRIDIAN_FOREST_POTION), "the item ball is still there: " .. t)
    expect(has(t, "full"), "and the game says the BAG is full")
end)
