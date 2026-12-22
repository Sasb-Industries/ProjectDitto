-- Helpers for the S.S. AQUA tests (tests/kship_*.lua). Names start with "kship".

-- A new game past the Hoenn league (or not), one level-100 lead, no wild Pokemon, battle
-- style SET, every Johto trainer beaten.
function kshipReady(champion, weak)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    if champion then setflag(C.FLAG_SYS_GAME_CLEAR) end
    clearparty()
    if weak then givemon(C.SPECIES_MAGIKARP, 2, C.MOVE_SPLASH)
    else givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC) end
    kjtBeatAll()
    repel()
    ktrSetBattleStyle()
    setvar(C.VAR_KANTO_STORY_VERMILION_SCENE, 3) -- the S.S. ANNE has sailed
    setvar(C.VAR_KANTO_SEVII, 4)
end

-- Advances text with A, photographing each page, until a yes/no box, a battle, a map
-- change or control returns. Returns everything that was said.
function kshipRead(prefix, limit)
    local seen, last, m0 = {}, "", map()
    for i = 1, (limit or 40) do
        wait(150)
        local msg = keMessage():gsub("\n", " ")
        if msg ~= last then
            last = msg; seen[#seen + 1] = msg
            if prefix then shot(prefix .. "_" .. #seen) end
        end
        if ktrInBattle() or map() ~= m0 or incontrol() then break end
        if keYesNo() then break end
        hold(KEY.A, 4)
    end
    return table.concat(seen, " / ")
end

-- Is a yes/no box up? (the script is stopped on a menu)
function keYesNo() return menuopen() end

function kshipSaid(all, what) return expect(all:find(what, 1, true) ~= nil, "said '" .. what .. "' (" .. all .. ")") end

-- Settles after a warp: waits until the player has control.
function kshipSettle(n)
    for _ = 1, (n or 40) do
        wait(30)
        if incontrol() then wait(30); return true end
    end
    return false
end

-- Walks to a warp tile and takes it.
function kshipVia(x, y, dest)
    local m0 = map()
    go(x, y)
    if map() == m0 then
        for _, k in ipairs({KEY.DOWN, KEY.UP, KEY.LEFT, KEY.RIGHT}) do
            step(k)
            if map() ~= m0 then break end
        end
    end
    waitmap(dest, 300)
    wait(90)
    return expect(map() == dest, "reached the map by the warp at " .. x .. "," .. y .. "; " .. where())
end

-- From the Olivine quay: walk past the sailor, say yes, and ride the script aboard.
function kshipBoardOlivine(prefix)
    warp(C.MAP_OLIVINE_PORT, 9, 15)
    walk(KEY.LEFT, 2)
    local said = kshipRead(prefix)
    hold(KEY.A, 4)
    said = said .. " / " .. kshipRead(prefix and (prefix .. "b"))
    waitmap(C.MAP_FAST_SHIP_1F, 900)
    kshipSettle()
    return said
end
