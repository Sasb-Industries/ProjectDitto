-- Celadon 4F sells BLUE SHARD beside the stones, at 200.
test(function()
    kansReady()
    ja6SetMoney(5000)
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_4F, 3, 11)
    expect(go(3, 11), "reached the counter"); face(KEY.DOWN); interact()
    wait(100)
    hold(KEY.A, 4); wait(150)
    hold(KEY.A, 4); wait(150) -- BUY
    press(KEY.DOWN, 7, 16); wait(30)
    shot("klft_shard")
    hold(KEY.A, 4); wait(200)
    hold(KEY.A, 4); wait(240)
    hold(KEY.A, 4); wait(240) -- YES
    hold(KEY.A, 4); wait(120)
    press(KEY.B, 4, 120)
    expect(keBagCount(C.ITEM_BLUE_SHARD) == 1, "one BLUE SHARD")
    expect(ktrMoney() == 4800, "paid 200 (" .. ktrMoney() .. ")")
end)
