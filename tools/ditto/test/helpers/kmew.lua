-- Helpers for the Mew and Moonlight tests (tests/kmew_*.lua, kmoon_*.lua).

-- A party with MOONLIGHT and Surf, the badges and HMs for both; time pinned to `hour`.
function kmewReady(moon, hour)
    newgame()
    setflag(C.FLAG_BADGE05_GET)
    giveitem(C.ITEM_HM03)
    givemon(C.SPECIES_CLEFABLE, 100, moon and C.MOVE_MOONLIGHT or C.MOVE_POUND, C.MOVE_SURF, C.MOVE_STRENGTH, C.MOVE_PROTECT)
    kclkSet(3, hour or 23)
    repel()
end

-- Presses A on what is in front and returns after the first text is up.
function kmewTalk() hold(KEY.A, 4); wait(150) end

-- Presses A through text (and YES boxes) until the player has control again.
function kmewThrough(tag, limit)
    for i = 1, (limit or 30) do
        if hascontrol() then return true end
        if tag then shot(tag .. "_" .. string.format("%02d", i)) end
        hold(KEY.A, 4); wait(150)
    end
    return hascontrol()
end

function kmewBagCount(item)
    local n = 0
    for _, p in ipairs({"items", "balls", "tmhm", "berries", "keyItems"}) do
        local ok, c = pcall(kitmCount, p, item)
        if ok then n = n + c end
    end
    return n
end
