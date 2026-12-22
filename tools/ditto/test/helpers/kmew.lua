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

function kmewMew()
    for _, o in ipairs(keObjects()) do
        if o.gid == keGfx("MEW") then return o end
    end
    return nil
end

-- From the arrival at FARAWAY ISLAND's dock into the grass.
function kmewToInterior()
    expect(goany(22, 8), "up to the forest; " .. where())
    pushwarp(KEY.UP)
    expect(at(C.MAP_FARAWAY_ISLAND_INTERIOR), "in the forest; " .. where())
    for _ = 1, 100 do if hascontrol() then break end wait(10) end
    wait(30)
end

-- Plays Emerald's hide-and-seek until Mew's battle starts.
function kmewChase(tag)
    for try = 1, 80 do
        if ktrInBattle() then return true end
        local m = kmewMew()
        if not m then return false end
        local x, y = pos()
        if math.abs(x - m.x) + math.abs(y - m.y) == 1 then
            face(m.x > x and KEY.RIGHT or m.x < x and KEY.LEFT or m.y > y and KEY.DOWN or KEY.UP)
            shot(tag .. "_found")
            hold(KEY.A, 4)
            for _ = 1, 100 do wait(10); if ktrInBattle() then return true end end
        else
            local d = ({{0, 1}, {-1, 0}, {1, 0}, {0, -1}})[try % 4 + 1]
            if not go(m.x + d[1], m.y + d[2], {replans = 6}) then
                step(({KEY.UP, KEY.LEFT, KEY.DOWN, KEY.RIGHT})[try % 4 + 1])
            end
        end
    end
    return ktrInBattle()
end
