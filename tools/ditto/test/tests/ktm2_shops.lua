-- One TM bought at every shop that TM58-TM61 or the move out of Lilycove changed.
-- tools/ditto/check_moves.py --shops checks that each TM is in exactly one list.
local SHOPS = { -- name, map, clerk x, y, the TM
    {"pewter", C.MAP_PEWTER_CITY_MART, 2, 3, C.ITEM_TM17},
    {"cerulean", C.MAP_CERULEAN_CITY_MART, 2, 3, C.ITEM_TM40},
    {"vermilion", C.MAP_VERMILION_CITY_MART, 2, 3, C.ITEM_TM33},
    {"fuchsia", C.MAP_FUCHSIA_CITY_MART, 2, 3, C.ITEM_TM20},
    {"cinnabar", C.MAP_CINNABAR_ISLAND_MART, 2, 3, C.ITEM_TM37},
    {"saffron", C.MAP_SAFFRON_CITY_MART, 2, 3, C.ITEM_TM61},
    {"violet", C.MAP_VIOLET_MART, 1, 3, C.ITEM_TM60},
    {"azalea", C.MAP_AZALEA_MART, 1, 3, C.ITEM_TM19},
    {"ecruteak", C.MAP_ECRUTEAK_MART, 1, 3, C.ITEM_TM58},
    {"blackthorn", C.MAP_BLACKTHORN_MART, 1, 3, C.ITEM_TM59},
    {"lilycove_left", C.MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F, 7, 6, C.ITEM_TM15},
    {"lilycove_right", C.MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F, 9, 6, C.ITEM_TM14},
}

test(function()
    newgame()
    for _, s in ipairs(SHOPS) do
        local name, map, x, y, tm = table.unpack(s)
        ktm2Money(99999)
        local lily = name:find("lilycove")
        if lily then warp(map, 8, 3) else warp(map, x + 2, y + 2) end; wait(60)
        local ok = false
        local ways = {{2, 0, KEY.LEFT}, {0, 2, KEY.UP}, {0, -2, KEY.DOWN}}
        if lily then ways = {{0, -2, KEY.DOWN}} end
        for _, a in ipairs(ways) do
            if go(x + a[1], y + a[2], {replans = 8}) then face(a[3]); interact(); ok = true; break end
        end
        expect(ok, name .. ": reached the counter")
        wait(100); hold(KEY.A, 4); wait(100) -- "How may I serve you?"
        hold(KEY.A, 4); wait(150)            -- BUY
        local above = ktm2ShopPlace(tm)
        if not expect(above, name .. ": sells item " .. tm) then return end
        for _ = 1, above do hold(KEY.DOWN, 4); wait(20) end
        wait(30); shot("ktm2_shop_" .. name)
        hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(300)
        hold(KEY.A, 4); wait(200)            -- YES
        expect(hmcount(tm) == 1, name .. ": bought item " .. tm .. " (" .. hmcount(tm) .. ")")
        hold(KEY.A, 4); wait(120)
        for _ = 1, 3 do hold(KEY.B, 4); wait(150) end
        advance(40)
    end
end)
