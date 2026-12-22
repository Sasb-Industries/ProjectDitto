-- Helpers for Kanto's FireRed people, signs and items (tools/ditto/import_frlg_events.py).
-- Every helper file is loaded into every test, so these all start with "ke".

-- Reads "#define NAME VALUE" lines from a header under include/; returns {NAME = VALUE}
-- (values as strings), or an empty table if the header does not exist.
function keDefines(header, prefix)
    local out = {}
    local f = io.open(OUT .. "/../../include/" .. header)
    if not f then return out end
    for line in f:lines() do
        local name, value = line:match("^#define%s+(" .. prefix .. "[%w_]*)%s+([%w_]+)")
        if name then out[name] = value end
    end
    f:close()
    return out
end

-- Every Kanto trainer id, from constants/opponents_kanto.h (generated with
-- tools/ditto/frlg_trainer_map.py; ids are not contiguous, so they are always read).
function keKantoTrainers()
    local ids = {}
    for name, value in pairs(keDefines("constants/opponents_kanto.h", "TRAINER_KANTO_")) do
        ids[name] = tonumber(value)
    end
    return ids
end

-- Marks every Kanto trainer beaten (ktrFlag() from helpers/kanto_trainers.lua), so that
-- walking tests are not stopped by trainers who spot the player.
function keBeatKantoTrainers()
    for _, id in pairs(keKantoTrainers()) do setflag(ktrFlag(id)) end
end

-- Active object events on the current map: {gid, x, y, slot, invisible, localId}.
function keObjects()
    local out = {}
    local base = sym("gObjectEvents")
    for i = 0, 15 do
        local o = base + i * 0x24
        if emu:read8(o) & 1 == 1 then
            local spriteId = emu:read8(o + 0x23)
            local attr2 = emu:read16(sym("gSprites") + spriteId * 0x44 + 4)
            table.insert(out, {gid = emu:read16(o + 4), x = emu:read16(o + 0x10) - 7, y = emu:read16(o + 0x12) - 7,
                               slot = attr2 >> 12, invisible = emu:read8(o + 1) & 0x20 ~= 0, localId = emu:read8(o + 8)})
        end
    end
    return out
end

-- The object at (x, y) on the current map, not counting the player, or nil.
function keObjectAt(x, y)
    for _, o in ipairs(keObjects()) do
        if o.x == x and o.y == y and o.localId ~= 0xFF then return o end
    end
    return nil
end

-- The graphics id of OBJ_EVENT_GFX_<name>.
function keGfx(name) return hconst("constants/event_objects.h", "OBJ_EVENT_GFX_" .. name) end

-- The palette tag a graphics id's graphics info asks for.
function kePalTag(gid)
    local info = emu:read32(sym("gObjectEventGraphicsInfoPointers") + gid * 4)
    return emu:read16(info + 2)
end

-- Distinct NPC-pool palette tags (slots 2-9) used by visible objects, and whether every tag
-- sits in one slot and every slot holds one tag.
function kePalettes()
    local slotOfTag, tagOfSlot, n, ok = {}, {}, 0, true
    for _, o in ipairs(keObjects()) do
        if o.slot >= 2 and o.slot <= 9 and not o.invisible then
            local tag = kePalTag(o.gid)
            if slotOfTag[tag] == nil then n = n + 1 end
            if (slotOfTag[tag] ~= nil and slotOfTag[tag] ~= o.slot) or (tagOfSlot[o.slot] ~= nil and tagOfSlot[o.slot] ~= tag) then
                ok = false
            end
            slotOfTag[tag], tagOfSlot[o.slot] = o.slot, tag
        end
    end
    return n, ok
end

-- The message box's text as the game printed it: reads gStringVar4 (the expanded
-- message) and decodes the common characters. Returns a Lua string.
local KE_CHARS = {[0x00] = " ", [0xAB] = "!", [0xAC] = "?", [0xAD] = ".", [0xAE] = "-", [0xB0] = "…",
                  [0xB1] = '"', [0xB2] = '"', [0xB3] = "'", [0xB4] = "'", [0xB5] = "(m)", [0xB6] = "(f)", [0xB8] = ",", [0xBA] = "/",
                  [0x1B] = "é", [0x2D] = "&", [0x5C] = "(", [0x5D] = ")", [0xF0] = ":",
                  [0xFE] = "\n", [0xFA] = "\n", [0xFB] = "\n"}
function keMessage()
    local p = sym("gStringVar4")
    local s = {}
    for i = 0, 999 do
        local c = emu:read8(p + i)
        if c == 0xFF then break end
        if c >= 0xBB and c <= 0xD4 then s[#s + 1] = string.char(65 + c - 0xBB)
        elseif c >= 0xD5 and c <= 0xEE then s[#s + 1] = string.char(97 + c - 0xD5)
        elseif c >= 0xA1 and c <= 0xAA then s[#s + 1] = string.char(48 + c - 0xA1)
        elseif KE_CHARS[c] then s[#s + 1] = KE_CHARS[c]
        elseif c == 0xFC or c == 0xFD then s[#s + 1] = "{" .. string.format("%02X", c) .. "}"
        else s[#s + 1] = string.format("<%02X>", c) end
    end
    return table.concat(s)
end

-- True if a decoded message is not empty and has no unexpanded placeholder ({PLAYER}
-- and the like are expanded before printing, so an FD code left over is garbage) and
-- no byte keMessage cannot read.
function keCleanText(s)
    return s ~= "" and not s:find("{FD}") and not s:find("<%x%x>")
end

-- The first visible object with graphics id `gid` on the current map, or nil.
function keFindGfx(gid)
    for _, o in ipairs(keObjects()) do
        if o.gid == gid and not o.invisible then return o end
    end
    return nil
end

-- Talks to the object with graphics id `gid`, wherever it has wandered to: walks beside it,
-- faces it and presses A, and tries again if it moved away first. Returns true once a
-- message is open (the player has lost control), leaving it open for dismiss().
function keTalkToGfx(gid, tries)
    for _ = 1, (tries or 8) do
        local o = keFindGfx(gid)
        if o and talkto(o.x, o.y) and not hascontrol() then return true end
        wait(30)
    end
    return false
end

-- Cuts the tree in front of the player (a party Pokemon must know Cut and the Cut badge
-- must be set): A, YES, and the messages. Returns true once the player has control again.
function keCut()
    interact(); wait(30)
    hold(KEY.A, 4); wait(60) -- YES
    for _ = 1, 10 do if hascontrol() then break end hold(KEY.A, 4); wait(60) end
    wait(30)
    return hascontrol()
end

-- How many of an item the bag holds, over the Items, Poke Balls and Berries pockets
-- (quantities are XORed with the low half of SaveBlock2's encryption key).
function keBagCount(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for _, p in ipairs({{0x560, 30}, {0x69C, 19}, {0x7F8, 46}}) do
        for i = 0, p[2] - 1 do
            local a = sb1 + p[1] + i * 4
            if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
        end
    end
    return n
end

-- The live map grid value at (x, y) on the current map: collision in bits 10-11,
-- elevation in bits 12-15. nil off the map.
function keTile(x, y)
    local w = emu:read32(SYM.gBackupMapLayout)
    local h = emu:read32(SYM.gBackupMapLayout + 4)
    local grid = emu:read32(SYM.gBackupMapLayout + 8)
    local vx, vy = x + 7, y + 7
    if vx < 0 or vy < 0 or vx >= w or vy >= h then return nil end
    return emu:read16(grid + 2 * (vy * w + vx))
end

-- Walks to (x, y), turns to face `dir` and presses A: for signs and hidden items.
function keCheckFrom(x, y, dir)
    if not go(x, y) then return false end
    face(dir); interact()
    return true
end

-- HP and max HP of the party Pokemon in slot `slot` (1-6).
function keHp(slot)
    local p = sym("gPlayerParty") + (slot - 1) * 100
    return emu:read16(p + 86), emu:read16(p + 88)
end
function keSetHp(slot, hp) emu:write16(sym("gPlayerParty") + (slot - 1) * 100 + 86, hp) end
