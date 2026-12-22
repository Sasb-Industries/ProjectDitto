-- Helpers for the area 1 (New Bark to Violet) tests: tests/ja1_*.lua. Names start with "ja1".

-- A player as the League gate hands them over (jbStart: Hoenn badges 1-5, Kanto badges 1-7, the six
-- arrival field moves, a level-100 lead, every trainer marked beaten), with the clock pinned to a
-- Tuesday noon so timed NPCs and wild tables are the same on every run.
function ja1Start(weekday, hour)
    jbStart()
    kclkSet(weekday or 2, hour or 12)
end

-- Presses A until the player has control and no battle is running (text boxes, yes/no boxes answered
-- YES, battles fought with the first move). Saves a screenshot every `every` presses as
-- <prefix>_<n> when a prefix is given. Returns the number of presses; fails after `limit`.
function ja1Mash(prefix, limit, every)
    local n = 0
    while ktrInBattle() or not hascontrol() do
        hold(KEY.A, 4); wait(16)
        n = n + 1
        if prefix and n % (every or 6) == 1 then shot(prefix .. "_" .. n) end
        if n > (limit or 400) then error("never got control back; " .. where()) end
    end
    wait(20)
    return n
end

-- The lead-party species of slot i (1 = first) and its level.
function ja1Mon(i)
    local sp, lv = ka1PartySpecies(i)
    return sp or 0, lv or 0
end

function ja1PartyCount() return emu:read8(sym("gPlayerPartyCount")) end

-- How many of an item the bag holds, in any pocket (kitm helpers know the current pocket sizes).
function ja1Count(item)
    local n = 0
    for name, _ in pairs(KITM_POCKET) do n = n + kitmCount(name, item) end
    return n
end

-- Presses A (letting text print) until the party menu is open, or fails after `limit` presses.
function ja1UntilPartyMenu(limit)
    local cb = sym("CB2_UpdatePartyMenu") & ~1
    for _ = 1, (limit or 12) do
        if (emu:read32(SYM.gMain + 4) & ~1) == cb then wait(30); return true end
        hold(KEY.A, 4); wait(70)
    end
    return (emu:read32(SYM.gMain + 4) & ~1) == cb
end
