-- Helpers for the egg incubator tests (tests/kinc_*.lua). Names start with "kinc".

local BOX = 80

function kincSlot(i) return emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestIncubatorOffset")) + (i - 1) * BOX end
function kincReadyBits() return emu:read8(kincSlot(7)) end
function kincMon(i) return sym("gPlayerParty") + (i - 1) * 100 end

-- A box Pokemon's flags byte: bit 1 has species, bit 2 is egg.
local function full(p) return emu:read8(p + 19) & 2 ~= 0 end
function kincCount()
    local n = 0
    for i = 1, 6 do if full(kincSlot(i)) then n = n + 1 end end
    return n
end
function kincParty() return emu:read8(sym("gPlayerPartyCount")) end
function kincIsEgg(p) return emu:read8(p + 19) & 4 ~= 0 end

-- The growth substruct's place and key, for the box data at p.
local POS = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}
local function growth(p)
    local pid, otid = emu:read32(p), emu:read32(p + 4)
    return p + 32 + POS[pid % 24 + 1] * 12, pid ~ otid
end
function kincSpecies(p) local a, key = growth(p); return (emu:read32(a) ~ key) & 0xFFFF end

-- An egg's remaining cycles (its friendship: byte 1 of the growth substruct's third word).
function kincCycles(p) local a, key = growth(p); return ((emu:read32(a + 8) ~ key) >> 8) & 0xFF end
function kincSetCycles(p, n)
    local a, key = growth(p)
    local old = emu:read32(a + 8) ~ key
    local new = (old & 0xFFFF00FF) | (n << 8)
    emu:write16(p + 28, (emu:read16(p + 28) + (new & 0xFFFF) - (old & 0xFFFF)) & 0xFFFF)
    emu:write32(a + 8, new ~ key)
end

-- A new game with one strong Pokemon, standing in a Center in front of its incubator.
function kincReady(mapConst, johto, kanto)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    repel()
    kincGoTo(mapConst, johto, kanto)
end

function kincGoTo(mapConst, johto, kanto)
    if kanto then
        warp(mapConst, 11, 7); face(KEY.RIGHT)
    elseif johto then
        warp(mapConst, 9, 3); face(KEY.DOWN)
    else
        warp(mapConst, 12, 7); face(KEY.RIGHT)
    end
end

function kincText() return (keMessage():gsub("\n", " ")) end

-- Gets an egg by the test hook into the party (a Wynaut, as Lavaridge's script gives it) and
-- moves it to the incubator by writing the save: for set-ups only.
function kincPlace(slot, partyIndex)
    local from, to = kincMon(partyIndex), kincSlot(slot)
    for i = 0, BOX - 4, 4 do emu:write32(to + i, emu:read32(from + i)) end
end

-- Waits for text containing `text`, then for it to finish printing.
function kincSee(text, limit)
    for _ = 1, (limit or 60) do
        if kincText():find(text, 1, true) then wait(150); return true end
        wait(10)
    end
    return false
end

-- Presses B until control returns.
function kincClose()
    for _ = 1, 30 do
        if hascontrol() then return true end
        hold(KEY.B, 4); wait(40)
    end
    return hascontrol()
end

-- A on the machine; returns once the three-way menu is up.
function kincUse()
    interact(); wait(30)
    if kincText():find("ready to hatch", 1, true) then wait(120); hold(KEY.A, 4); wait(60) end
    wait(90)
end

-- From the menu: PUT IN AN EGG, then party slot n.
function kincPutIn(n)
    hold(KEY.A, 4); wait(100) -- PUT IN AN EGG
    if not kincText():find("Which EGG", 1, true) then return false end
    wait(60); hold(KEY.A, 4)
    for _ = 1, 60 do wait(10); if kansInParty() then break end end
    wait(60)
    press(KEY.DOWN, n - 1, 20)
    shot("kinc_party")
    hold(KEY.A, 4); wait(60) -- the party menu's action list, if it has one
    if kansInParty() then hold(KEY.A, 4) end
    wait(200)
    return true
end

-- From the menu: CHECK THE EGGS, then the nth egg of the list.
function kincLook(n)
    press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(60)
    shot("kinc_list")
    press(KEY.DOWN, n - 1, 20); hold(KEY.A, 4); wait(40)
end

-- From an egg's wording: "Take out this EGG?" answered YES.
function kincTakeOut()
    wait(300); hold(KEY.A, 4); wait(200) -- on to the question
    hold(KEY.A, 4); wait(120) -- YES
end

-- Sits through the hatching scene (A for its text, B at the nickname question).
function kincHatch(tag)
    for i = 1, 60 do
        wait(60)
        if i == 8 then shot("kinc_hatch_" .. tag) end
        if hascontrol() then return true end
        hold(KEY.B, 4)
    end
    return false
end

-- Walks left and right until an egg hatches (text comes up) or n steps pass.
function kincWalk(n)
    for i = 1, n do
        local d = (i % 2 == 1) and KEY.LEFT or KEY.RIGHT
        if not step(d) then
            if not hascontrol() then return i end
        end
        if i % 16 == 0 then wait(2) end
    end
    return n
end

-- Turns party slot i into an egg with `cycles` left (the egg bits, in both places, and the checksum).
local MISC = {3,2,3,2,1,1, 3,2,3,2,1,1, 3,2,3,2,1,1, 0,0,0,0,0,0}
function kincMakeEgg(i, cycles)
    local p = kincMon(i)
    local pid = emu:read32(p)
    local key = pid ~ emu:read32(p + 4)
    local a = p + 32 + MISC[pid % 24 + 1] * 12 + 4
    local old = emu:read32(a) ~ key
    local new = old | 0x40000000
    emu:write16(p + 28, (emu:read16(p + 28) + (new >> 16) - (old >> 16)) & 0xFFFF)
    emu:write32(a, new ~ key)
    emu:write8(p + 19, emu:read8(p + 19) | 4)
    kincSetCycles(p, cycles)
end

-- Gives an egg of `species` to a party with room.
function kincEgg(species, cycles)
    givemon(species, 5, C.MOVE_TACKLE)
    kincMakeEgg(kincParty(), cycles)
end

-- Empties the last party slot.
function kincDropLast()
    local n = kincParty()
    for i = 0, 96, 4 do emu:write32(kincMon(n) + i, 0) end
    emu:write8(sym("gPlayerPartyCount"), n - 1)
end

-- Puts party slot i (the last one) straight into incubator slot `slot`: for set-ups only.
function kincStash(slot)
    kincPlace(slot, kincParty()); kincDropLast()
end

-- Makes the next step the one that counts an egg cycle.
function kincTickSoon() emu:write8(emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestStepCounterOffset")), 254) end
function kincStep(key)
    step(key); wait(10)
end

-- Fills the incubator (with copies of party Pokemon 1), so that eggs given by scripts go past it.
function kincFill()
    for slot = 1, 6 do kincPlace(slot, 1) end
end
