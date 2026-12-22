-- Helpers for the Sevii story tests (tests/ksst_*.lua). Names start with "ksst".

-- Advances text with A (YES to any question) until the player has control, saving a screenshot every
-- `every` presses as ksst_<name>_NN. Returns the number of presses.
function ksstRun(name, every, limit)
    local n, shots = 0, 0
    wait(60)
    -- a scene that warps gives control for a moment between maps: ask again after a second
    while not (hascontrol() and (function() wait(90); return hascontrol() end)()) do
        if n % (every or 5) == 0 then
            shots = shots + 1
            shot(string.format("ksst_%s_%02d", name, shots))
        end
        hold(KEY.A, 4); wait(40)
        n = n + 1
        if n > (limit or 250) then error("text never closed; " .. where()) end
    end
    return n
end

function ksstSevii() return var(C.VAR_KANTO_SEVII) end
function ksstBikers() return var(C.VAR_KANTO_SEVII_BIKERS) end

-- A new game with a level 100 lead that wins everything, and Kanto's first `badges` badges.
function ksstStart(badges)
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_PSYCHIC, C.MOVE_PSYCHIC, C.MOVE_PSYCHIC)
    kantobadges(badges)
    repel()
    ktrSetBattleStyle()
end

-- Talks to the sailor in an island harbor (standing at (8,5)) and picks entry `n` (0-based) of the menu.
function ksstSail(n, name)
    face(KEY.DOWN)
    hold(KEY.A, 4)
    wait(240) -- "Where do you want to sail?" prints, then the menu opens
    if name then shot("ksst_" .. name) end
    for _ = 1, n do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4)
    wait(60)
    ksstRun("sail", 100)
    wait(60)
end

-- How many of a key item the bag holds (SaveBlock1 0x5D8, 53 slots).
function ksstKey(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local n = 0
    for i = 0, 52 do
        if emu:read16(sb1 + 0x5D8 + i * 4) == item then n = n + 1 end
    end
    return n
end
