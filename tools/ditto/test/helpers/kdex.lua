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

-- The PLACES page's list (struct PlaceList in src/pokedex_data.c), or nil before it is built.
-- first[r] and first[r + 1] bound region r's rows: 0 Hoenn, 1 Kanto, 2 Sevii, 3 Johto.
function kdexPlaces()
    local p = emu:read32(sym("sDexData")) + emu:read32(sym("gDittoTestDexPlacesOffset"))
    if emu:read8(p + 15) == 0 then return nil end
    local l = {cursor = emu:read16(p), scroll = emu:read16(p + 2), first = {}, region = emu:read8(p + 14), rows = {}, address = p}
    for r = 0, 4 do l.first[r] = emu:read16(p + 4 + r * 2) end
    l.count = l.first[l.region + 1] - l.first[l.region]
    for i = 0, l.first[4] - 1 do
        local a = p + 16 + i * 8
        l.rows[i] = {place = emu:read16(a), method = emu:read8(a + 2), min = emu:read8(a + 3), max = emu:read8(a + 4),
                     morning = emu:read8(a + 5), day = emu:read8(a + 6), night = emu:read8(a + 7)}
    end
    return l
end
