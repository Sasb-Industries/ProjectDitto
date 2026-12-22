-- Helpers for the Hoenn end-to-end playthrough (tests/he2e_*.lua). Names start with "he2e".
-- Walking and routing are helpers/ke2e.lua's; this adds Hoenn's own save-state chain and checks.
-- Run the whole series with `run.py he2e`.

function he2eSave(n)
    wait(30)
    local ok = emu:saveStateFile(OUT .. "/he2e_" .. n .. ".ss", 31)
    expect(ok, "saved the end state of part " .. n .. " (emulated frame " .. emu:currentFrame() .. ")")
end

function he2eLoad(n)
    MAX_FRAMES = 60 * 60 * 120
    ke2eActive = true
    local path = OUT .. "/he2e_" .. n .. ".ss"
    local f = io.open(path, "rb")
    if not f then error("no end state from part " .. n .. " (" .. path .. "); run the he2e files in order") end
    f:close()
    emu:loadStateFile(path, 31)
    wait(30)
    ktrSetBattleStyle()
end

function he2eShot(name) shot("he2e_" .. name) end

-- The badge flags held, as a string "12345" (Hoenn) for logging.
function he2eBadges()
    local s = ""
    for i = 1, 8 do
        if flag(C.FLAG_BADGE01_GET + i - 1) then s = s .. i end
    end
    return s
end

-- The respawn point (SaveBlock1 lastHealLocation: mapGroup, mapNum, x, y).
function he2eRespawn()
    local sb = emu:read32(SYM.gSaveBlock1Ptr) + 0x1C
    local x = emu:read16(sb + 4)
    local y = emu:read16(sb + 6)
    return (emu:read8(sb) << 8) | emu:read8(sb + 1), x, y
end

-- Party as "species:level ..." for the log.
function he2eParty()
    local t = {}
    for i = 1, ka1PartyCount() do
        local sp, lv = ka1PartySpecies(i)
        t[#t + 1] = tostring(sp) .. ":" .. tostring(lv)
    end
    return table.concat(t, " ")
end

-- Logs the state checked at the end of each part.
function he2eState(tag)
    local m, x, y = he2eRespawn()
    log(string.format("%s: badges %s, party %s, at %s, respawn map %d.%d (%d,%d)",
        tag, he2eBadges(), he2eParty(), where(), m >> 8, m & 0xFF, x, y))
end

-- ke2eAdvance, but naming screens (a nickname, answered YES by A) keep their default name.
function he2eRun(limit)
    local n = 0
    while true do
        if ka1InNaming() then
            wait(60); hold(KEY.START, 4); wait(20); hold(KEY.A, 4); wait(200)
        elseif ke2eControl() then
            wait(60)
            if ke2eControl() and not ka1InNaming() then return n end
        else
            hold(KEY.A, 4); wait(16)
        end
        n = n + 1
        if n > (limit or 900) then shot("he2e_stuck"); error("scene never ended; " .. where()) end
    end
end
