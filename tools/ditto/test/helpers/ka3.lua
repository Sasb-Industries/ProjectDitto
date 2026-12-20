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
