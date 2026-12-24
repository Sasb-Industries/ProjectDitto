-- RALTS has more than CONFUSION early: MAGICAL LEAF at 14, and PSYBEAM at 20 as KIRLIA.
local function learns(slot, level, move, name)
    giveitem(C.ITEM_RARE_CANDY, 1) -- one at a time: the menu stays open and would use the next
    kevoUse(C.ITEM_RARE_CANDY)
    kevoPick(slot + 1)
    kevoFinish("kleg_mv_ralts_" .. level, 80)
    cmd(17, slot)
    local knows = false
    for i = 1, 4 do if emu:read16(MB + 8 + i * 2) == move then knows = true end end
    local m = kitmMon(slot)
    expect(m.level == level and knows, "level " .. m.level .. ", learned " .. name)
end
test(function()
    newgame()
    givemon(C.SPECIES_RALTS, 13)
    givemon(C.SPECIES_KIRLIA, 19)
    learns(0, 14, C.MOVE_MAGICAL_LEAF, "MAGICAL LEAF")
    learns(1, 20, C.MOVE_PSYBEAM, "PSYBEAM")
end)
