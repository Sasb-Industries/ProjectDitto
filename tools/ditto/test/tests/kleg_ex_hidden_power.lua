-- HIDDEN POWER shows its real type on the summary screen and in the battle move box.
MAX_FRAMES = 60 * 60 * 40

local NAMES = {[0] = "NORMAL", "FIGHT", "FLYING", "POISON", "GROUND", "ROCK", "BUG", "GHOST", "STEEL",
    "???", "FIRE", "WATER", "GRASS", "ELECTR", "PSYCHC", "ICE", "DRAGON", "DARK"}

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEW, 50, C.MOVE_HIDDEN_POWER, C.MOVE_TACKLE, C.MOVE_SURF, C.MOVE_PSYCHIC)
    local ivs = {39, 40, 41, 42, 43, 44}
    local bits = 0
    for i, f in ipairs(ivs) do bits = bits | ((klegData(0, f) & 1) << (i - 1)) end
    local t = (15 * bits) // 63 + 1 -- 15 types can be rolled (no Normal, ??? or Fairy)
    if t >= 9 then t = t + 1 end
    log("HIDDEN POWER should be " .. NAMES[t])

    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(120)      -- POKEMON
    hold(KEY.A, 4); wait(60)       -- the Pokemon's menu
    hold(KEY.A, 4); wait(150)      -- SUMMARY
    press(KEY.RIGHT, 2, 60); wait(60)
    shot("kleg_ex_hp_summary_" .. NAMES[t])
    hold(KEY.A, 4); wait(60)       -- move detail
    shot("kleg_ex_hp_detail_" .. NAMES[t])
    for _ = 1, 5 do hold(KEY.B, 4); wait(80) end

    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_MAGIKARP, 5, 0)
    expect(kitmWaitBattleMenu(), "battle menu")
    emu:write8(sym("gMoveSelectionCursor"), 0)
    emu:write8(sym("gActionSelectionCursor"), 0)
    hold(KEY.A, 4); wait(60)
    shot("kleg_ex_hp_battle_" .. NAMES[t])
end)
