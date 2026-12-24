-- The player can reorder a Pokemon's moves, as in Emerald: in battle SELECT in the FIGHT menu, and
-- on the SUMMARY's BATTLE MOVES page A, a move, A, the slot to swap with. Both last.
local function moves()
    cmd(17, 0)
    local t = {}
    for i = 1, 4 do t[i] = emu:read16(MB + 8 + i * 2) end
    return t
end
local function swapped(a, b, what)
    expect(b[1] == a[2] and b[2] == a[1] and b[3] == a[3] and b[4] == a[4],
        what .. " (" .. table.concat(a, " ") .. " -> " .. table.concat(b, " ") .. ")")
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    SYM_BCF = sym("gBattlerControllerFuncs")
    givemon(C.SPECIES_LAPRAS, 60) -- four moves of its own
    local before = moves()
    cmd(14, C.SPECIES_MAGIKARP, 2, 0)
    expect(kitmWaitBattleMenu(), "menu")
    hold(KEY.A, 4); wait(40) -- FIGHT
    hold(KEY.SELECT, 4); wait(30); shot("kqol_move_order_battle")
    press(KEY.RIGHT, 1, 16); hold(KEY.SELECT, 4); wait(40); shot("kqol_move_order_battle_done")
    hold(KEY.B, 4); wait(40)
    fleebattle()
    local after = moves()
    swapped(before, after, "swapped in battle, and it lasts")

    kqolSummary(0)
    press(KEY.RIGHT, 2, 60)                      -- BATTLE MOVES
    hold(KEY.A, 4); wait(60); hold(KEY.A, 4); wait(40)
    press(KEY.DOWN, 1, 20); shot("kqol_move_order_summary")
    hold(KEY.A, 4); wait(60); shot("kqol_move_order_summary_done")
    for _ = 1, 8 do hold(KEY.B, 4); wait(60) end
    swapped(after, moves(), "swapped on the summary")
end)
