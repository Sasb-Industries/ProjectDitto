-- Helpers for the 16-box tests (tests/kbox_*.lua). Names start with "kbox".

KBOX_STORAGE_SIZE = 0x96A4 -- sizeof(struct PokemonStorage)
local KBOX_NAMES = 0x9604  -- boxNames
local KBOX_PAPERS = 0x9694 -- boxWallpapers

local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
local function fn(name) return sym(name) & ~1 end
function kboxStorage() return emu:read32(sym("gPokemonStoragePtr")) end

-- Address of a box slot (box 1-16, slot 0-29).
function kboxSlot(box, slot) return kboxStorage() + 4 + ((box - 1) * 30 + slot) * 80 end
function kboxAt(box, slot) return kstrAt(kboxSlot(box, slot), false) end

function kboxName(box)
    local s = {}
    for i = 0, 8 do s[#s + 1] = emu:read8(kboxStorage() + KBOX_NAMES + (box - 1) * 9 + i) end
    return table.concat(s, ",")
end
function kboxPaper(box) return emu:read8(kboxStorage() + KBOX_PAPERS + box - 1) end

-- The whole of PC storage as a byte string (every box, name and wallpaper).
function kboxImage()
    local p, t = kboxStorage(), {}
    for i = 0, KBOX_STORAGE_SIZE - 1, 4 do t[#t + 1] = string.pack("<I4", emu:read32(p + i)) end
    return table.concat(t)
end

function kboxDiff(a, b)
    if a == b then return nil end
    for i = 1, #a do if a:byte(i) ~= b:byte(i) then return i - 1 end end
    return #a
end

-- Waits for gMain.callback2 to become the named function.
function kboxUntil(name, limit)
    local want = fn(name)
    for _ = 1, (limit or 900) do
        if cb2() == want then return true end
        wait(1)
    end
    return false
end

-- Saves through the START menu of a new game with Pokemon (SAVE is the fourth entry).
function kboxSave(tag)
    hold(KEY.START, 4); wait(40)
    for _ = 1, 3 do press(KEY.DOWN, 1, 12) end
    if emu:read8(sym("sStartMenuCursorPos")) ~= 3 then
        press(KEY.DOWN, (3 - emu:read8(sym("sStartMenuCursorPos"))) % 6, 12)
    end
    hold(KEY.A, 4); wait(240)          -- "save the game?" YES/NO
    hold(KEY.A, 4); wait(360)          -- YES
    if tag then shot(tag .. "_asked") end
    hold(KEY.A, 4); wait(600)          -- "overwrite?" YES, if a save exists
    if tag then shot(tag .. "_done") end
    dismiss()
end

-- The counter of each save copy (nil when the copy has no sectors).
function kboxCounter(copy)
    local _, f = kboxFind(copy, 0)
    return f and f.counter
end

-- Resets the machine and continues from the main menu. The flash survives the reset.
function kboxReload(tag, errorBox)
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset()
    wait(60)
    local reached = false
    for _ = 1, 40 do
        if cb2() == fn("CB2_MainMenu") then reached = true; break end
        hold(KEY.START, 4); wait(40)
    end
    expect(reached, "the main menu opens after the reset")
    wait(120)
    if tag then shot(tag) end
    if errorBox then
        wait(200)
        shot(tag .. "_message")
        hold(KEY.A, 4); wait(150)
        shot(tag .. "_menu")
    end
    hold(KEY.A, 4)
    expect(kboxUntil("CB2_Overworld", 1200), "CONTINUE loads into the overworld")
    local n = 0
    while not hascontrol() do
        wait(10); n = n + 1
        if n > 120 then break end
    end
    wait(30)
end

-- Flash access from outside the game, by the chip's own command protocol. Never while the game
-- is saving: switching the bank then would send its write to the wrong sector.
local function cmdFlash(c) emu:write8(0x0E005555, 0xAA); emu:write8(0x0E002AAA, 0x55); emu:write8(0x0E005555, c) end
local function bank(n) cmdFlash(0xB0); emu:write8(0x0E000000, n); wait(1) end
function kboxFlashRead(sector, off, len)
    bank(sector // 16)
    local base, t = 0x0E000000 + (sector % 16) * 0x1000 + off, {}
    for i = 0, len - 1 do t[#t + 1] = string.char(emu:read8(base + i)) end
    bank(0)
    return table.concat(t)
end
function kboxFlashByte(sector, off) return kboxFlashRead(sector, off, 1):byte() end
-- Programs one byte (bits can only go from 1 to 0, which is enough to damage data).
function kboxFlashProgram(sector, off, v)
    bank(sector // 16)
    cmdFlash(0xA0)
    emu:write8(0x0E000000 + (sector % 16) * 0x1000 + off, v)
    wait(5)
    bank(0)
end
-- Footer of a sector: id, checksum, signature, counter.
function kboxFooter(sector)
    local f = kboxFlashRead(sector, 0xFF4, 12)
    local id, sum, sig, counter = string.unpack("<I2I2I4I4", f)
    return {id = id, sum = sum, sig = sig, counter = counter}
end
-- The sector of save copy `copy` (0 or 1) holding chunk `id`.
function kboxFind(copy, id)
    for s = copy * 15, copy * 15 + 14 do
        local f = kboxFooter(s)
        if f.sig == 0x08012025 and f.id == id then return s, f end
    end
end
