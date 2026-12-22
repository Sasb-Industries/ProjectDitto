-- Helpers for the Johto area 3 tests (Goldenrod, Day-Care, Sudowoodo): names start with "ja3".
-- They lean on ka2.lua (ka2Fight, ka2ToBattle, ka2Mon), kjt.lua (kjtBeatAll, kjtId),
-- kanto_trainers.lua (ktrFlag, ktrInBattle, ktrMoney) and kclk.lua (kclkSet).

-- A player as the League gate hands them over: a strong lead (Swift never misses), Cut, Surf,
-- Strength and Flash in the party, Hoenn badges 1-5, Kanto badges 1-7, every Johto trainer
-- beaten, a Repel that never runs out and the clock pinned to Monday at noon.
function ja3Ready()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05) -- a field move needs its HM in the bag
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    kantobadges(7)
    repel()
    ktrSetBattleStyle()
    kjtBeatAll()
    kclkSet(1, 12)
end

-- Clears the beaten flag of the named Johto trainers (TRAINER_JOHTO_*), to test that a script sets them.
function ja3Unbeat(...)
    for _, name in ipairs({...}) do clearflag(ktrFlag(kjtId(name))) end
end

function ja3Beaten(name) return flag(ktrFlag(kjtId(name))) end

-- Reads the text a script is showing (what keMessage decodes from gStringVar4), pressing nothing.
function ja3Text() return (keMessage():gsub("\n", " ")) end

-- Presses A until `cond()` is true (up to n presses); returns whether it became true.
function ja3PressUntil(cond, n)
    for _ = 1, (n or 40) do
        if cond() then return true end
        hold(KEY.A, 4); wait(24)
    end
    return cond()
end
