-- Routes 5 and 6: the Saffron gate guards are thirsty. Without the TEA they stop the
-- player at the gate; with it the first guard drinks, the var opens all gates, and the
-- TEA is spent. Both gatehouses are played.
local GATES = {
    -- name, map, entry x, y (the row just above the trigger row), trigger row 5 x
    {"route5", C.MAP_ROUTE5_SOUTH_ENTRANCE, 4, 1, KEY.DOWN},
    {"route6", C.MAP_ROUTE6_NORTH_ENTRANCE, 4, 9, KEY.UP},
}
test(function()
    ka3Start()
    for _, g in ipairs(GATES) do
        local name, gate, ex, ey, dir = table.unpack(g)
        -- shut: walking in stops at the trigger row and the guard says the road is closed
        warp(gate, ex, ey)
        expect(var(C.VAR_KANTO_STORY_SAFFRON_GATES) == 0, name .. ": gates start shut")
        walk(dir, 4)
        wait(60)
        shot("ka3_gate_" .. name .. "_thirsty")
        expect(dismiss() > 0, name .. ": the guard says he is thirsty")
        local _, y = pos()
        expect(y == 6 or y == 4, name .. ": the player is held back at the gate (" .. where() .. ")")
        expect(at(gate), name .. ": still in the gatehouse")
    end

    -- the tea: the first guard to see it drinks, and everyone is let through
    giveitem(C.ITEM_TEA)
    setflag(C.FLAG_KANTO_GOT_TEA)
    for i, g in ipairs(GATES) do
        local name, gate, ex, ey, dir = table.unpack(g)
        warp(gate, ex, ey)
        if i == 1 then
            walk(dir, 4)
            wait(120)
            shot("ka3_gate_" .. name .. "_tea")
            expect(dismiss() > 0, name .. ": the guard drinks the tea")
            expect(var(C.VAR_KANTO_STORY_SAFFRON_GATES) == 1, name .. ": the gates are open")
            expect(keBagCount(C.ITEM_TEA) == 0, name .. ": the tea is spent")
        else
            -- open: nothing stops the walk through to the Saffron door
            go(4, 3)
            walk(dir, 3); wait(150)
            expect(at(C.MAP_SAFFRON_CITY), name .. ": walked through to Saffron (" .. where() .. ")")
        end
    end
    -- and the first gate too, now it is open
    warp(C.MAP_ROUTE5_SOUTH_ENTRANCE, 4, 1)
    walk(KEY.DOWN, 9); wait(150)
    expect(at(C.MAP_SAFFRON_CITY), "route5: open gate lets the player walk through (" .. where() .. ")")
end)
