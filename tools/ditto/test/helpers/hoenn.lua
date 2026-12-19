-- Helpers for the Hoenn and sea-link tests (tests/hoenn_*.lua, tests/sealink_*.lua).

-- Looks up a ROM symbol that run.py does not pass in SYM, by running nm on the ELF
-- (OUT is build/ditto-test inside the repo).
local symCache = {}
function sym(name)
    if SYM[name] then return SYM[name] end
    if symCache[name] then return symCache[name] end
    local nm = (os.getenv("DEVKITARM") or "/opt/devkitpro/devkitARM") .. "/bin/arm-none-eabi-nm"
    local f = io.popen(nm .. " " .. OUT .. "/../../pokeemerald_modern.elf")
    for line in f:lines() do
        local addr, n = line:match("^(%x+) %a (%S+)$")
        if n then symCache[n] = tonumber(addr, 16) end
    end
    f:close()
    if not symCache[name] then error("no symbol " .. name) end
    return symCache[name]
end

-- The live map grid entry at a map tile: metatile id, collision, elevation.
function tile(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    local v = emu:read16(grid + 2 * ((y + 7) * w + (x + 7)))
    return v & 0x3FF, (v >> 10) & 3, v >> 12
end

-- The player's facing direction as a KEY value (read from the player object).
function facing()
    -- gObjectEvents[gPlayerAvatar.objectEventId].facingDirection, low nibble of byte 0x18.
    local id = emu:read8(SYM.gPlayerAvatar + 5)
    local d = emu:read8(sym("gObjectEvents") + id * 0x24 + 0x18) & 0xF
    return ({[1] = KEY.DOWN, [2] = KEY.UP, [3] = KEY.LEFT, [4] = KEY.RIGHT})[d]
end

-- True while the overworld is running (not a battle, menu or fade-out screen).
local overworldCb2 = nil
function overworld()
    local cb2 = emu:read32(SYM.gMain + 4)
    if overworldCb2 == nil then overworldCb2 = cb2 end
    return cb2 == overworldCb2
end

-- Keeps wild Pokemon away: a Repel that lasts far longer than any test. The lead
-- Pokemon's level decides what it blocks, so lead with a strong one.
function repel() setvar(C.VAR_REPEL_STEP_COUNT, 9999) end

-- A party that can use every Hoenn field move: Gyarados (Surf, Waterfall, Dive, Rock
-- Smash) and Tropius (Cut, Fly, Strength, Flash), both level 50.
function fieldparty()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_ROCK_SMASH)
    givemon(C.SPECIES_TROPIUS, 50, C.MOVE_CUT, C.MOVE_FLY, C.MOVE_STRENGTH, C.MOVE_FLASH)
end

-- Answers YES at an open yes/no box and keeps pressing A until the player has control,
-- or until cond() is true. Returns whether cond() became true (or true without one).
function confirm(cond, limit)
    for _ = 1, (limit or 15) do
        if cond and cond() then return true end
        hold(KEY.A, 4); wait(40)
    end
    if cond then return cond() end
    return true
end

-- Standing on land, faces dir and starts surfing (answers YES). Returns surfing().
function startSurf(dir)
    if facing() ~= dir then face(dir) end
    interact()
    confirm(surfing, 12)
    wait(60)
    dismiss()
    return surfing()
end

-- Steps in a direction until the map changes, up to n steps. Returns true if it did.
function cross(dir, n)
    local m0 = map()
    for _ = 1, (n or 3) do
        if not step(dir) then return false end
        if map() ~= m0 then wait(30); return true end
    end
    return false
end

-- Waits until the map changes (a warp) and the fade-in is over. Returns true if it did.
function waitmap(m0, frames)
    for _ = 1, (frames or 600) do
        if map() ~= m0 then wait(90); return true end
        wait(1)
    end
    return false
end

-- Talks to whatever is in front, then advances text with A (answering YES to any
-- question) until the player has control. Use dismiss() to answer NO instead.
function talkYes(limit)
    interact()
    return advance(limit)
end

-- Advances open text with A (answering YES to any question) until the player has control.
function advance(limit)
    local n = 0
    while true do
        for i = 1, 6 do emu:write16(SYM.gDittoTest + 8 + (i - 1) * 2, 0) end
        emu:write32(SYM.gDittoTest, 0xD1770E57)
        emu:write16(SYM.gDittoTest + 4, 8)
        local taken = false
        for _ = 1, 20 do
            wait(1)
            if emu:read16(SYM.gDittoTest + 4) == 0 then taken = true; break end
        end
        if taken then return n end
        emu:write16(SYM.gDittoTest + 4, 0)
        hold(KEY.A, 4); wait(16)
        n = n + 1
        if n > (limit or 80) then error("text never closed; " .. where()) end
    end
end

-- Has the player got control right now (no script, no menu, in the overworld)?
function control()
    return overworld() and (function()
        for i = 1, 6 do emu:write16(SYM.gDittoTest + 8 + (i - 1) * 2, 0) end
        emu:write32(SYM.gDittoTest, 0xD1770E57)
        emu:write16(SYM.gDittoTest + 4, 8)
        for _ = 1, 20 do
            wait(1)
            if emu:read16(SYM.gDittoTest + 4) == 0 then return true end
        end
        emu:write16(SYM.gDittoTest + 4, 0)
        return false
    end)()
end

-- Marks trainers as already beaten so they do not stop the player, e.g.
-- beaten("TRAINER_DOUGLAS", "TRAINER_KYLA"). Ids come from constants/opponents.h.
local trainerIds = nil
function beaten(...)
    if not trainerIds then
        trainerIds = {}
        local f = io.open(OUT .. "/../../include/constants/opponents.h")
        for line in f:lines() do
            local n, v = line:match("^#define (TRAINER_[%w_]+)%s+(%d+)")
            if n then trainerIds[n] = tonumber(v) end
        end
        f:close()
    end
    for _, name in ipairs({...}) do
        if not trainerIds[name] then error("no trainer " .. name) end
        setflag(0x500 + trainerIds[name])
    end
end

-- Is the running script (or one it was called from, e.g. through msgbox) inside the
-- script labelled `label`? The label's extent runs to the next symbol in the ROM, so
-- this matches only the label's own commands, not scripts it jumps to.
local sortedSyms = nil
function inscript(label)
    local start = sym(label)
    if not sortedSyms then
        sortedSyms = {}
        for _, a in pairs(symCache) do sortedSyms[#sortedSyms + 1] = a end
        table.sort(sortedSyms)
    end
    local stop = start + 0x1000
    for _, a in ipairs(sortedSyms) do if a > start then stop = a; break end end
    local ctx = sym("sGlobalScriptContext")
    local p = emu:read32(ctx + 8)
    if p >= start and p < stop then return true end
    -- A return address may point just past the label's last command (a call at its end).
    for i = 0, emu:read8(ctx) - 1 do
        p = emu:read32(ctx + 12 + 4 * i)
        if p > start and p <= stop then return true end
    end
    return false
end

-- Empties the party.
function clearparty() cmd(7) end

-- Is the script stopped, waiting on a menu (multichoice, yes/no box) to close?
function menuopen()
    return emu:read8(sym("sGlobalScriptContextStatus")) == 1
end

-- Presses A until a script menu is open (or `limit` presses). Returns menuopen().
function untilmenu(limit)
    for _ = 1, (limit or 25) do
        wait(30)
        -- a yes/no box ignores input for its first few frames
        if menuopen() then wait(10); return true end
        hold(KEY.A, 4)
    end
    wait(30)
    return menuopen()
end
