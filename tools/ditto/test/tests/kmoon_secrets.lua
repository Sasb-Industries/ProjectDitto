-- The three MOONLIGHT secrets, one per region: by day a hint, at night without the move a hint,
-- at night with it the item, once. Screenshots: kmoon_*.png.
local SPOTS = { -- tag, map, player x, y, facing, item, flag
    {"mtmoon", C.MAP_MT_MOON_1F, 45, 3, KEY.UP, C.ITEM_MOON_STONE, C.FLAG_DITTO_MOON_SECRET_KANTO},
    {"ilex", C.MAP_ILEX_FOREST, 2, 18, KEY.RIGHT, C.ITEM_LEFTOVERS, C.FLAG_DITTO_MOON_SECRET_JOHTO},
    {"petalburg", C.MAP_PETALBURG_WOODS, 5, 15, KEY.LEFT, C.ITEM_PP_MAX, C.FLAG_DITTO_MOON_SECRET_HOENN},
}

test(function()
    kmewReady(false, 12)
    for _, s in ipairs(SPOTS) do
        local tag, m, x, y, dir, item, f = table.unpack(s)
        local function go_()
            warp(m, x, y); face(dir); wait(10)
        end
        cmd(7); givemon(C.SPECIES_CLEFABLE, 100, C.MOVE_POUND)
        kclkSet(3, 12); go_(); kmewTalk(); shot("kmoon_" .. tag .. "_day")
        dismiss(); expect(kitmCount("items", item) == 0 and not flag(f), tag .. ": nothing by day")
        kclkSet(3, 23); go_(); kmewTalk(); shot("kmoon_" .. tag .. "_nomove")
        dismiss(); expect(kitmCount("items", item) == 0 and not flag(f), tag .. ": nothing without the move")
        cmd(7); givemon(C.SPECIES_CLEFABLE, 100, C.MOVE_MOONLIGHT)
        go_(); kmewTalk(); shot("kmoon_" .. tag .. "_ask")
        dismiss(); expect(not flag(f), tag .. ": NO leaves it")
        go_(); kmewTalk()
        expect(kmewThrough("kmoon_" .. tag .. "_use"), tag .. ": control back")
        expect(kitmCount("items", item) == 1 and flag(f), tag .. ": the item (" .. kitmCount("items", item) .. ")")
        go_(); interact(); expect(hascontrol(), tag .. ": the marker is gone")
        shot("kmoon_" .. tag .. "_gone")
    end
end)
