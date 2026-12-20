-- Snorlax on Routes 12 and 16: asleep and unmoving without the POKe FLUTE, wakes (after a
-- YES) with it, fights as a Lv 44 wild Pokemon (top of the koga stage's wild band), and is gone for good once beaten.
local SNORLAXES = {
    -- name, map, snorlax x, y, hide flag, tile to stand on, key that faces Snorlax
    {"route12", C.MAP_ROUTE12, 14, 70, C.FLAG_KANTO_HIDE_ROUTE_12_SNORLAX, 14, 69, KEY.DOWN},
    {"route16", C.MAP_ROUTE16, 31, 13, C.FLAG_KANTO_HIDE_ROUTE_16_SNORLAX, 32, 13, KEY.LEFT},
}

test(function()
    newgame()
    keBeatKantoTrainers()
    ka5Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    -- no flute: the sleeping line, and Snorlax stays
    for _, s in ipairs(SNORLAXES) do
        local name, m, sx, sy, hide, ax, ay, key = table.unpack(s)
        warp(m, ax, ay)
        expect(keObjectAt(sx, sy) ~= nil and not flag(hide), name .. ": Snorlax is on the road")
        face(key)
        expect(ka5Count(C.ITEM_POKE_FLUTE) == 0, name .. ": no POKe FLUTE yet")
        interact()
        shot("ka5_" .. name .. "_sprawled")
        expect(dismiss() > 0 and hascontrol(), name .. ": it is sprawled out in slumber")
        expect(not ktrInBattle() and not flag(hide), name .. ": no battle, still asleep")
    end
    giveitem(C.ITEM_POKE_FLUTE)
    for _, s in ipairs(SNORLAXES) do
        local name, m, sx, sy, hide, ax, ay, key = table.unpack(s)
        warp(m, ax, ay)
        face(key)
        interact()
        wait(120)
        shot("ka5_" .. name .. "_askflute")
        ka5Answer(false, 60)
        wait(30); dismiss()
        expect(not ktrInBattle() and not flag(hide) and keObjectAt(sx, sy) ~= nil, name .. ": NO leaves it asleep")
        -- YES wakes it
        interact()
        ka5Answer(true, 100)
        wait(60)
        shot("ka5_" .. name .. "_played")
        local began = false
        for _ = 1, 120 do
            if ktrInBattle() then began = true; break end
            hold(KEY.A, 4); wait(25)
        end
        expect(began, name .. ": a wild battle began")
        local sp, lvl = ktrEnemy(1)
        expect(sp == C.SPECIES_SNORLAX and lvl == 44, name .. ": it is Snorlax at Lv 44 (" .. tostring(sp) .. " Lv" .. tostring(lvl) .. ")")
        expect(ktrWinBattle(600), name .. ": won the battle")
        shot("ka5_" .. name .. "_after")
        wait(60)
        local line = dismiss()
        expect(flag(hide), name .. ": the hide flag is set")
        expect(keObjectAt(sx, sy) == nil or keObjectAt(sx, sy).invisible, name .. ": Snorlax is gone from the road")
        expect(hascontrol(), name .. ": player has control (" .. line .. " presses)")
    end
end)
