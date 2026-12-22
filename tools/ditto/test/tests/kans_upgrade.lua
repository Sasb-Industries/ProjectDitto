-- Celadon's 4F sells the UP-GRADE beside the stones, at 2100.
test(function()
    kansReady()
    ja6SetMoney(5000)
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_4F, 3, 11)
    expect(go(3, 11), "reached the counter"); face(KEY.DOWN); interact()
    wait(100); shot("kans_shop_greeting")
    hold(KEY.A, 4); wait(150) -- "Welcome!" closes, the menu opens
    hold(KEY.A, 4); wait(150) -- BUY
    press(KEY.DOWN, 6, 16); wait(30)
    shot("kans_shop_list")
    hold(KEY.A, 4); wait(200); shot("kans_shop_quantity")
    hold(KEY.A, 4); wait(240); shot("kans_shop_confirm")
    hold(KEY.A, 4); wait(240); shot("kans_shop_bought") -- YES
    hold(KEY.A, 4); wait(120)
    press(KEY.B, 4, 120)
    expect(ka1BagCount(C.ITEM_UP_GRADE) == 1, "one UP-GRADE (" .. ka1BagCount(C.ITEM_UP_GRADE) .. ")")
    expect(ktrMoney() == 2900, "paid 2100 (" .. ktrMoney() .. ")")
end)
