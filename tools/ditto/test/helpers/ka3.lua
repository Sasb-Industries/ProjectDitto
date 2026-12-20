-- Helpers for area 3's tests (Routes 5-6, Vermilion, S.S. Anne, Route 11). Prefix ka3.

-- A new game with a lead that wins every turn, a Repel, the Kanto starter set and the
-- route's trainers beaten, so that a test can just walk. Pass keepTrainers to leave the
-- trainers (their flags) alone.
function ka3Start(keepTrainers)
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    repel()
    setvar(C.VAR_KANTO_STARTER, 1)
    if not keepTrainers then keBeatKantoTrainers() end
end

-- Walks the path of (x, y) steps given as {{x,y},...} with go(); true if all were reached.
function ka3Via(points)
    for _, p in ipairs(points) do
        if not go(p[1], p[2]) then return false end
    end
    return true
end

-- Presses A (or B when `b`) through text until the player has control, taking a screenshot
-- named `name` after the first press. Returns the number of presses.
function ka3Read(name)
    if name then wait(60); shot(name) end
    return dismiss()
end

-- Sets the trainer flag of a Kanto trainer ("TRAINER_KANTO_..."), so it does not spot the player.
function ka3Beat(name) setflag(ktrFlag(ktrId(name))) end

-- From an open pre-battle message (or a trainer who has just spotted the player): presses A
-- until the battle starts, wins it with the lead's first move, and returns true once the
-- player has control again (or the battle ended and text is waiting: use dismiss() after).
function ka3Fight(limit)
    for _ = 1, (limit or 60) do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(20)
    end
    if not ktrInBattle() then return false end
    wait(120)
    for _ = 1, 400 do
        if not ktrInBattle() then return true end
        hold(KEY.A, 4); wait(16)
    end
    return false
end

-- The party Pokemon level and species of slot i (1-6), read as ktrEnemy() does but from the
-- player's party; nil for an empty slot.
function ka3PartySize()
    local n = 0
    for i = 0, 5 do
        local p = sym("gPlayerParty") + i * 100
        if emu:read32(p) ~= 0 or emu:read32(p + 4) ~= 0 then n = n + 1 end
    end
    return n
end
