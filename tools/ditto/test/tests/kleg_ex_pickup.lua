-- PICKUP finds items from Legacy's table, by the finder's level band.
MAX_FRAMES = 60 * 60 * 60

test(function()
    newgame()
    local function set(...) local s = {} for _, v in ipairs({...}) do s[v] = true end return s end
    local bands = {
        {level = 5, items = set(C.ITEM_POTION, C.ITEM_SUPER_POTION, C.ITEM_GREAT_BALL, C.ITEM_SUPER_REPEL, C.ITEM_ETHER,
            C.ITEM_FULL_HEAL, C.ITEM_ULTRA_BALL, C.ITEM_HYPER_POTION, C.ITEM_RARE_CANDY, C.ITEM_FULL_RESTORE, C.ITEM_NUGGET)},
        {level = 55, items = set(C.ITEM_FULL_HEAL, C.ITEM_ULTRA_BALL, C.ITEM_HYPER_POTION, C.ITEM_RARE_CANDY, C.ITEM_NUGGET,
            C.ITEM_PP_UP, C.ITEM_HP_UP, C.ITEM_PROTEIN, C.ITEM_IRON, C.ITEM_WHITE_HERB, C.ITEM_TM35)},
    }
    for _, band in ipairs(bands) do
        cmd(7)
        for _ = 1, 6 do givemon(C.SPECIES_ZIGZAGOON, band.level) end
        local found = 0
        for round = 1, 14 do
            SYM_BCF = sym("gBattlerControllerFuncs")
            cmd(14, C.SPECIES_MAGIKARP, 2, 0)
            expect(kitmWaitBattleMenu(), "battle menu")
            expect(kbaiEnd(), "battle ended")
            found = 0
            for slot = 0, 5 do
                local item = klegData(slot, 12)
                if item ~= 0 then
                    found = found + 1
                    expect(band.items[item], "level " .. band.level .. " found item " .. item)
                end
            end
            if found >= 3 then break end
        end
        log("level " .. band.level .. ": " .. found .. " found")
        expect(found >= 1, "level " .. band.level .. " picked something up")
        for slot = 0, 5 do log("  holds " .. klegData(slot, 12)) end
    end
end)
