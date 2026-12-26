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
function overworld()
    return (emu:read32(SYM.gMain + 4) & ~1) == (sym("CB2_Overworld") & ~1)
end

-- Keeps wild Pokemon away: a Repel that lasts far longer than any test. The lead
-- Pokemon's level decides what it blocks, so lead with a strong one.
function repel() setvar(C.VAR_REPEL_STEP_COUNT, 9999) end

-- A party that can use every Hoenn field move: Gyarados (Surf, Waterfall, Dive, Rock
-- Smash) and Tropius (Cut, Fly, Strength, Flash), both level 50.
function fieldparty()
    -- The HM items too: a field move needs its HM in the bag (Project Ditto).
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07); giveitem(C.ITEM_HM08)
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
function leftmap(m0, frames)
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
-- beaten("TRAINER_DOUGLAS", "TRAINER_KYLA"). Ids come from constants/opponents*.h.
-- Ids from 864 up keep their beaten flags in a second range (TRAINER_FLAG).
local trainerIds = nil
function beaten(...)
    if not trainerIds then
        trainerIds = {}
        for _, h in ipairs({"opponents", "opponents_kanto", "opponents_johto"}) do
            for line in io.lines(OUT .. "/../../include/constants/" .. h .. ".h") do
                local n, v = line:match("^#define (TRAINERS?_[%w_]+)%s+(%d+)")
                if n then trainerIds[n] = tonumber(v) end
            end
        end
        -- the hand-made ones are written (TRAINERS_JOHTO_END + n)
        for line in io.lines(OUT .. "/../../include/constants/opponents.h") do
            local n, v = line:match("^#define (TRAINER_DITTO_[%w_]+)%s+%(TRAINERS_JOHTO_END %+ (%d+)%)")
            if n then trainerIds[n] = trainerIds.TRAINERS_JOHTO_END + tonumber(v) end
        end
    end
    for _, name in ipairs({...}) do
        if not trainerIds[name] then error("no trainer " .. name) end
        local id = trainerIds[name]
        setflag(id < 864 and 0x500 + id or 0x960 + id - 864)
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

-- The graphics id of the active object standing at a map tile, or nil.
function objat(x, y)
    local base = sym("gObjectEvents")
    for i = 0, 15 do
        local o = base + i * 0x24
        if emu:read8(o) & 1 == 1 then
            local ox, oy = emu:read16(o + 0x10) - 7, emu:read16(o + 0x12) - 7
            if ox == x and oy == y then return emu:read16(o + 4) end -- graphicsId (u16 at 0x04)
        end
    end
    return nil
end

-- Uses a field move from the party menu: START > POKEMON, the Pokemon in `slot`
-- (0-based), then its field move number `index` (0-based, in move order; the action
-- list starts with SUMMARY, then the field moves). Needs FLAG_SYS_POKEMON_GET and no Pokedex. Returns with the
-- menu's result on screen: back in the field, or a message in the party menu.
function partymove(slot, index)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(100)
    for _ = 1, slot do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(50)
    for _ = 1, index + 1 do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(90)
end

-- Backs out of any menus with B until the player has control in the field.
function leavemenus()
    for _ = 1, 15 do
        if control() then return true end
        hold(KEY.B, 4); wait(40)
    end
    return control()
end

-- A plain numeric #define from a header run.py does not read, e.g.
-- hconst("constants/event_objects.h", "OBJ_EVENT_GFX_PUSHABLE_BOULDER").
function hconst(header, name)
    local f = io.open(OUT .. "/../../include/" .. header)
    for line in f:lines() do
        local v = line:match("^#define " .. name .. "%s+(%w+)")
        if v then f:close(); return tonumber(v) end
    end
    f:close()
    error("no " .. name .. " in " .. header)
end
