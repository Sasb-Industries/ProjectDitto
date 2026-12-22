-- Helpers for the Johto area 9 tests (tests/ja9_*.lua: Tin Tower, Whirl Islands, the legendaries).
-- Every helper file is loaded into every test, so every name here starts with "ja9". They lean on
-- kitm.lua (kitmWaitBattleMenu, kitmCount, kitmMon), ka5.lua (ka5Lead), kanto_trainers.lua and
-- kjt.lua.

function ja9Ready()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    ka5Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    kjtBeatAll()
    repel()
    kclkSet(1, 12)
end

-- Presses A (dialogue) until a wild battle starts, then waits for the action menu.
function ja9ToBattle()
    SYM_BCF = sym("gBattlerControllerFuncs")
    for _ = 1, 40 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(40)
    end
    expect(ktrInBattle(), "a battle began")
    expect(kitmWaitBattleMenu(), "the action menu is up")
end

function ja9Outcome() return emu:read8(sym("gBattleOutcome")) end

-- From the action menu: RUN. Waits for the battle to end; returns false if it did not.
function ja9Run()
    press(KEY.DOWN, 1, 12); press(KEY.RIGHT, 1, 12)
    hold(KEY.A, 4)
    for _ = 1, 40 do
        wait(20)
        if not ktrInBattle() then return true end
        hold(KEY.A, 4)
    end
    return false
end

-- From the action menu: throws the MASTER BALL (giveitem it first), then waits out the battle.
function ja9Catch()
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20)
    hold(KEY.A, 4); wait(90)
    press(KEY.RIGHT, 1, 24)
    hold(KEY.A, 4); wait(40)
    hold(KEY.A, 4); wait(60)
    for _ = 1, 120 do
        if not ktrInBattle() then break end
        hold(KEY.B, 4); wait(30) -- B: no nickname, and it pages the text
    end
end

-- Waits for the field, pressing B through any text left.
function ja9BackToField()
    for _ = 1, 60 do
        if not ktrInBattle() and hascontrol() then return true end
        hold(KEY.B, 4); wait(30)
    end
    return false
end
