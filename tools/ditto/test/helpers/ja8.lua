-- Helpers for the Johto area 8 tests (Ice Path, Blackthorn, Dragon's Den). Names start with "ja8".

-- A player late in Johto: a strong lead, Surf, Strength and Flash, Johto badges 1-7, Kanto's
-- seven, every Johto trainer beaten, a Repel that never runs out and the clock pinned.
function ja8Ready(weekday, hour)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_ICE_BEAM, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05) -- a field move needs its HM in the bag
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET,
                        C.FLAG_BADGE_JOHTO_1_GET, C.FLAG_BADGE_JOHTO_2_GET, C.FLAG_BADGE_JOHTO_3_GET, C.FLAG_BADGE_JOHTO_4_GET,
                        C.FLAG_BADGE_JOHTO_5_GET, C.FLAG_BADGE_JOHTO_6_GET, C.FLAG_BADGE_JOHTO_7_GET}) do
        setflag(f)
    end
    kantobadges(7)
    repel()
    ktrSetBattleStyle()
    kjtBeatAll()
    kclkSet(weekday or 1, hour or 12)
end

local ja8_keys = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}

-- Plays a solver route: an upper-case letter is a walking step, a lower-case letter a boulder push
-- (the player stays put). Stops and returns false at the first failure.
function ja8Route(route, label)
    setflag(C.FLAG_SYS_USE_STRENGTH)
    local m0 = map()
    local ex, ey = pos()
    for i = 1, #route do
        local c = route:sub(i, i)
        if c == c:upper() then
            local d = ({U = {0, -1}, D = {0, 1}, L = {-1, 0}, R = {1, 0}})[c]
            ex, ey = ex + d[1], ey + d[2]
        end
        if c == c:upper() then
            if not step(ja8_keys[c]) then expect(false, label .. ": step " .. i .. " (" .. c .. ") did not move, " .. where()); return false end
        else
            hold(ja8_keys[c:upper()], 12); wait(70)
        end
        local x, y = pos()
        if x ~= ex or y ~= ey then
            expect(false, label .. ": after step " .. i .. " (" .. c .. ") expected (" .. ex .. "," .. ey .. ") but " .. where())
            return false
        end
        -- a message ("The boulder fell through.") may be up
        if not hascontrol() then advance(20) end
        if map() ~= m0 then expect(false, label .. ": the map changed at step " .. i); return false end
    end
    return true
end

-- Runs A until the player has control, answering multichoice boxes by their first entry.
function ja8Mash(limit)
    for _ = 1, (limit or 100) do
        if hascontrol() and not ktrInBattle() then return true end
        hold(KEY.A, 4); wait(24)
    end
    return hascontrol()
end

-- True while a multichoice box is taking input.
function ja8MenuOpen()
    local fn = sym("Task_HandleMultichoiceInput") | 1
    for i = 0, 15 do
        local t = sym("gTasks") + i * 40
        if emu:read8(t + 4) ~= 0 and emu:read32(t) == fn then return true end
    end
    return false
end
