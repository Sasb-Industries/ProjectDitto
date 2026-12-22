-- Helpers for the Pokedex data page tests (tests/kdex_*.lua). Names start with "kdex".

local function kdexSb2() return emu:read32(SYM.gSaveBlock2Ptr) end

-- Marks a national number seen (and, if caught, owned) without giving the Pokemon.
function kdexSet(num, caught)
    local bit, byte = 1 << ((num - 1) % 8), (num - 1) // 8
    local function on(base) emu:write8(base + byte, emu:read8(base + byte) | bit) end
    on(kdexSb2() + 0x5C)
    if caught then on(kdexSb2() + 0x28) end
end

-- Opens the Pokedex on national number `num` (the list starts at `first`, the lowest seen)
-- and leaves it on the entry's info screen.
function kdexEntry(num, first)
    emu:write16(sym("sLastSelectedPokemon"), num - first)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(150)          -- POKEDEX
    hold(KEY.A, 4); wait(300)          -- the entry
end

-- From the info screen: the DATA tab, which opens on MOVES.
function kdexData()
    for _ = 1, 3 do press(KEY.RIGHT, 1, 20) end
    hold(KEY.A, 4); wait(120)
end

function kdexOpen(num, first) kdexEntry(num, first); kdexData() end

function kdexClose()
    for _ = 1, 6 do hold(KEY.B, 4); wait(80) end
end

-- The open data screen's state (struct DexData in src/pokedex_data.c), or nil.
function kdexState()
    local p = emu:read32(sym("sDexData"))
    if p == 0 then return nil end
    local s = {page = emu:read8(p + 2), list = emu:read8(p + 3), species = emu:read16(p + 6),
               cursor = emu:read16(p + 8), scroll = emu:read16(p + 10), count = emu:read16(p + 12),
               moves = {}, keys = {}}
    for i = 1, s.count do
        s.moves[i] = emu:read16(p + 14 + (i - 1) * 2)
        s.keys[i] = emu:read16(p + 174 + (i - 1) * 2)
    end
    return s
end

-- Bytes allocated on the heap.
function kdexHeap()
    local head = sym("gHeap")
    local p, used, n = head, 0, 0
    repeat
        if emu:read16(p) ~= 0 then used = used + emu:read32(p + 4) end
        p = emu:read32(p + 12); n = n + 1
    until p == head or n > 2000
    return used
end
