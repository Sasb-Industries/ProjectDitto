-- Celadon's 4F sells the MOON STONE and SUN STONE, 2100 each.
local function buy(downs, name)
    warp(C.MAP_CELADON_CITY_DEPARTMENT_STORE_4F, 3, 11)
    expect(go(3, 11), "reached the counter"); face(KEY.DOWN); interact()
    wait(100)
    hold(KEY.A, 4); wait(150)
    hold(KEY.A, 4); wait(150) -- BUY
    press(KEY.DOWN, downs, 16); wait(30)
    shot(name)
    hold(KEY.A, 4); wait(200)
    hold(KEY.A, 4); wait(240)
    hold(KEY.A, 4); wait(240) -- YES
    hold(KEY.A, 4); wait(120)
    press(KEY.B, 4, 120)
end

test(function()
    kansReady()
    ja6SetMoney(5000)
    buy(8, "kan3_moon")
    expect(ka1BagCount(C.ITEM_MOON_STONE) == 1, "one MOON STONE")
    expect(ktrMoney() == 2900, "paid 2100 (" .. ktrMoney() .. ")")
    buy(9, "kan3_sun")
    expect(ka1BagCount(C.ITEM_SUN_STONE) == 1, "one SUN STONE")
    expect(ktrMoney() == 800, "paid 2100 (" .. ktrMoney() .. ")")
end)
