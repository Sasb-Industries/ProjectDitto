-- Helpers for the tests of Sasha's 2026-12-21 Kanto answers (tests/kans_*.lua). Names start with "kans".

-- A new game with a strong lead, every Kanto badge and Surf.
function kansReady()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_CUT)
    kantobadges(7)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE05_GET)
    ktrSetBattleStyle()
    repel()
end

-- Presses A, letting text print, until the player has control. False if it never does.
function kansPlay(limit)
    for _ = 1, (limit or 40) do
        if hascontrol() then return true end
        hold(KEY.A, 4); wait(50)
    end
    return false
end

function kansInParty() return (emu:read32(sym("gMain") + 4) & ~1) == (sym("CB2_UpdatePartyMenu") & ~1) end
