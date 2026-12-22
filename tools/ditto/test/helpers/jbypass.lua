-- Helpers for the Johto bypass-proof tests (jbypass_*.lua). Names start with "jb".
-- They lean on kbGo / kbExit / kbCut (helpers/kbypass.lua) and the ke* helpers.

-- A player as the Johto skeleton hands them over at the League gate, but before any Johto
-- story flag: Hoenn badges 1-5, Kanto badges 1-7, no Johto badge; HM01-07 in the bag; a
-- level-100 lead that knows Cut, Surf, Rock Smash and Strength and a second one with Flash and
-- Waterfall; a Repel that never runs out; every Johto and Kanto trainer marked beaten.
function jbStart()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_CUT, C.MOVE_SURF, C.MOVE_ROCK_SMASH, C.MOVE_STRENGTH)
    givemon(C.SPECIES_MEW, 100, C.MOVE_FLASH, C.MOVE_WATERFALL)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag
    ktrSetBattleStyle()
    repel()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    kantobadges(7)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07)
    kjtBeatAll()
    keBeatKantoTrainers()
end

-- True if every Johto badge flag is still clear (the test's own precondition).
function jbNoJohtoBadges()
    local n = 0
    for _, f in ipairs({C.FLAG_BADGE_JOHTO_1_GET, C.FLAG_BADGE_JOHTO_2_GET, C.FLAG_BADGE_JOHTO_3_GET, C.FLAG_BADGE_JOHTO_4_GET,
                        C.FLAG_BADGE_JOHTO_5_GET, C.FLAG_BADGE_JOHTO_6_GET, C.FLAG_BADGE_JOHTO_7_GET, C.FLAG_BADGE_JOHTO_8_GET}) do
        if flag(f) then n = n + 1 end
    end
    return n == 0
end

-- Smashes the rock at (tx, ty) from the tile (sx, sy) facing `dir` (go there first with the
-- waypoints in `via`, if any). True if the rock object is gone afterwards.
function jbSmashFrom(via, sx, sy, dir, tx, ty)
    if via and not jbVia(via) then return false end
    if not kbGo(sx, sy, {replans = 20}) then return false end
    face(dir)
    if keObjectAt(tx, ty) == nil then return true end
    keCut() -- same prompt: A, YES, messages
    wait(60)
    return keObjectAt(tx, ty) == nil
end

-- Logs the map and tile, then saves a screenshot.
function jbShot(name)
    log(name .. ": " .. where())
    shot(name)
end

-- Crosses a map connection: walks to (x, y) at the map's edge and pushes `dir` until the map
-- is `dest`. True if it got there with control.
function jbCross(x, y, dir, dest)
    if not kbGo(x, y, {replans = 60}) then return false end
    for _ = 1, 4 do
        if at(dest) then break end
        if pushuntilmap(dir, 60) then break end
    end
    wait(40)
    return at(dest) and hascontrol()
end

-- Walks a list of waypoints ({x, y}, ...) with kbGo, stopping at the first one that cannot be
-- reached or that changes the map. Use it to keep the walker off warp tiles that kbGo does not
-- know about (it plans straight across them). True if the last waypoint was reached.
function jbVia(points)
    local m0 = map()
    for _, p in ipairs(points) do
        -- (one retry: a wandering NPC can stand in the way for a moment, and kbGo remembers the bump)
        local ok = kbGo(p[1], p[2], {replans = 40, quiet = true})
        if not ok and map() == m0 then wait(90); ok = kbGo(p[1], p[2], {replans = 40}) end
        if not ok or map() ~= m0 then
            log("jbVia: stopped before (" .. p[1] .. "," .. p[2] .. ") at " .. where())
            return false
        end
    end
    return true
end

-- Logs the current map as text, one row per line: # wall, . floor, ~ water, N/S/E/W cliff edges
-- that block that edge (MB_IMPASSABLE_*), n/s/e/w hops, @ the player, o an object. For working
-- out a route; the tests themselves do not call it.
function jbDump(x0, y0, x1, y1)
    local w = emu:read32(SYM.gBackupMapLayout)
    local g = emu:read32(SYM.gBackupMapLayout + 8)
    local px, py = pos()
    local objs = {}
    for _, o in ipairs(keObjects()) do objs[o.x .. "," .. o.y] = true end
    local kinds = {[0x30] = "E", [0x31] = "W", [0x32] = "N", [0x33] = "S", [0x34] = "1", [0x35] = "2", [0x36] = "3", [0x37] = "4", [0x38] = "e", [0x39] = "w", [0x3a] = "n", [0x3b] = "s"}
    for y = y0, y1 do
        local row = {}
        for x = x0, x1 do
            local v = emu:read16(g + 2 * ((y + 7) * w + x + 7))
            local c = ((v >> 10) & 3 ~= 0) and "#" or ((v >> 12) == 1 and "~" or ".")
            local b = kbBehavior(x, y)
            if kinds[b] then c = kinds[b] elseif b == 0x65 or b == 0x62 or b == 0x63 or b == 0x64 or b == 0x60 or b == 0x61 then c = "D" end
            if b == 0x05 then c = "P" elseif b == 0x20 then c = "I" elseif b == 0x26 or b == 0x27 then c = "i" end
            if objs[x .. "," .. y] then c = "o" end
            if x == px and y == py then c = "@" end
            row[#row + 1] = c
        end
        log(string.format("%2d %s", y, table.concat(row)))
    end
end
