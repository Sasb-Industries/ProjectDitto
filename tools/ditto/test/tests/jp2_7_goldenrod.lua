-- Goldenrod: the Game Corner welcomes the player as itself, prizes show their price, and the bike shop
-- knows a player who already has a HOENN BIKE.
test(function()
    ja3Ready()
    giveitem(C.ITEM_COIN_CASE)
    ka4SetMoney(20000)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 4, 5); wait(30)
    expect(go(3, 4), "to the coin counter (" .. where() .. ")")
    face(KEY.UP); interact(); wait(60)
    local t = keMessage()
    shot("jp2_7_coins")
    expect(ja2Has(t, "GOLDENROD") or ja2Has(t, "COINS"), "own welcome (got '" .. t:gsub("\n", " / ") .. "')")
    expect(not ja2Has(t, "ROCKET"), "no ROCKET GAME CORNER")
    expect(ka4Pick(0), "offers coins")
    advance()
    expect(ka4Coins() == 50, "bought 50 (" .. ka4Coins() .. ")")
    ka4SetCoins(150)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 18, 5); wait(30); expect(go(18, 4), "prize counter")
    face(KEY.UP); interact(); wait(60)
    local offer = ""
    for i = 1, 6 do
        offer = keMessage()
        if offer:find("coins?", 1, true) then break end
        hold(KEY.A, 4); wait(120)
    end
    shot("jp2_7_price")
    expect(ja2Has(offer, "coins?") and offer:find("%d") ~= nil, "price shown (got '" .. offer:gsub("\n", " / ") .. "')")
    for _ = 1, 10 do hold(KEY.B, 4); wait(60); if hascontrol() then break end end

    giveitem(C.ITEM_MACH_BIKE)
    warp(C.MAP_GOLDENROD_BIKE_SHOP, 5, 5); wait(40)
    expect(go(5, 2), "to the counter (" .. where() .. ")"); face(KEY.RIGHT); interact()
    local b = ja2ReadAll(8)
    shot("jp2_7_bike")
    expect(ja2Has(b, "HOENN"), "knows the HOENN BIKE (got '" .. b:gsub("\n", " / ") .. "')")
end)
