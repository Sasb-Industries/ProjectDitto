-- The TM shops (design.md, "TMs": one shop per TM). Each hand-scripted clerk is walked up to and
-- sells a TM of his, twice over, so it can be bought again. tools/ditto/check_moves.py --shops
-- checks the lists themselves. Screenshots: build/ditto-test/kmtm_*.png.
local SHOPS = { -- name, map, clerk x, y, items above the TM in the list, the TM
    {"celadon", C.MAP_CELADON_CITY_DEPARTMENT_STORE_2F, 1, 6, 0, C.ITEM_TM03},
    {"saffron", C.MAP_SAFFRON_CITY_MART, 2, 3, 6, C.ITEM_TM29},
    {"lavender", C.MAP_LAVENDER_TOWN_MART, 2, 3, 10, C.ITEM_TM57},
    {"fuchsia", C.MAP_FUCHSIA_CITY_MART, 2, 3, 6, C.ITEM_TM32},
    {"olivine", C.MAP_OLIVINE_MART, 1, 3, 8, C.ITEM_TM23},
    {"lilycove_attack", C.MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F, 7, 6, 0, C.ITEM_TM15},
    {"lilycove_defense", C.MAP_LILYCOVE_CITY_DEPARTMENT_STORE_4F, 9, 6, 0, C.ITEM_TM14},
}

test(function()
    newgame()
    for _, s in ipairs(SHOPS) do
        local name, map, x, y, above, tm = table.unpack(s)
        local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
        emu:write32(sb1 + 0x490, 99999 ~ emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC))
        if name:find("lilycove") then warp(map, 8, 3) else warp(map, x + 2, y + 2) end; wait(60)
        local ok = false
        local ways = {{2, 0, KEY.LEFT}, {0, 2, KEY.UP}, {0, -2, KEY.DOWN}}
        if name:find("lilycove") then ways = {{0, -2, KEY.DOWN}} end
        for _, a in ipairs(ways) do
            if go(x + a[1], y + a[2], {replans = 8}) then face(a[3]); interact(); ok = true; break end
        end
        expect(ok, name .. ": reached the counter")
        wait(100); hold(KEY.A, 4); wait(100) -- "How may I serve you?"
        hold(KEY.A, 4); wait(150)            -- BUY
        for _ = 1, above do hold(KEY.DOWN, 4); wait(20) end
        wait(30); shot("kmtm_" .. name .. "_stock")
        for n = 1, 2 do
            hold(KEY.A, 4); wait(200); hold(KEY.A, 4); wait(300) -- the TM, one of it
            hold(KEY.A, 4); wait(200)                            -- YES
            expect(hmcount(tm) == n, name .. ": bought item " .. tm .. " (" .. hmcount(tm) .. " of " .. n .. ")")
            if n == 2 then shot("kmtm_" .. name .. "_bought") end
            hold(KEY.A, 4); wait(120)
        end
        for _ = 1, 3 do hold(KEY.B, 4); wait(150) end
        advance(40)
    end
end)
