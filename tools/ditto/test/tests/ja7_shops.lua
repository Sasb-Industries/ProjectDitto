-- The Underground's days: Bargain (Monday morning), haircut brothers, Bitter (weekends).
test(function()
    ja3Ready()
    local U = C.MAP_GOLDENROD_UNDERGROUND
    local function shown()
        return not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRAMPS), not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER),
            not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER), not flag(C.FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRANNY)
    end
    local function day(d, h) kclkSet(d, h); warp(U, 9, 17); local g, o, y, gr = shown(); return (g and 1 or 0) .. (o and 1 or 0) .. (y and 1 or 0) .. (gr and 1 or 0) end
    expect(day(0, 12) == "0011", "Sunday")
    expect(day(1, 8) == "1000", "Monday morning")
    expect(day(1, 14) == "0000", "Monday afternoon")
    expect(day(2, 12) == "0100", "Tuesday")
    expect(day(3, 12) == "0010", "Wednesday")
    expect(day(4, 12) == "0100", "Thursday")
    expect(day(5, 12) == "0010", "Friday")
    expect(day(6, 12) == "0101", "Saturday")
    -- Saturday: the older brother, then the bitter shop
    ja6SetMoney(10000)
    kclkSet(6, 12)
    ja7Talk(U, 8, 14, KEY.LEFT)
    shot("ja7_haircut_offer")
    ja6Mash(4); wait(60)
    shot("ja7_haircut_choose")
    ja6Mash(2); wait(120); ja7Mash(30); wait(60)
    shot("ja7_haircut_done")
    expect(flag(C.FLAG_DITTO_GOT_HAIRCUT_TODAY) and ktrMoney() == 9500, "paid 500 (" .. ktrMoney() .. ")")
    ja7Talk(U, 8, 21, KEY.LEFT); wait(60); shot("ja7_bitter"); press(KEY.B, 6, 60); wait(60)
    -- Monday morning: the bargain shop
    kclkSet(1, 8)
    ja7Talk(U, 8, 11, KEY.LEFT)
    ja7Mash(60); wait(60)
    shot("ja7_bargain")
    expect(flag(C.FLAG_DITTO_BARGAIN_SHOP_CLOSED), "bought something")
    expect(ka1BagCount(C.ITEM_NUGGET) == 1, "a NUGGET")
    log("money " .. ktrMoney())
end)
