-- Helpers for the area 2 tests (Route 3 to Misty and Bill). Names start with "ka2" so they
-- cannot clash with the other helper files.

-- The player's money (SaveBlock1 + 0x490, XORed with SaveBlock2's key at 0xAC).
function ka2Money() return ktrMoney() end
function ka2SetMoney(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local sb2 = emu:read32(SYM.gSaveBlock2Ptr)
    emu:write32(sb1 + 0x490, n ~ emu:read32(sb2 + 0xAC))
end

local ka2GrowthPos = {0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3}

function ka2PartyCount() return emu:read8(sym("gPlayerPartyCount")) end

-- Species number and level of party slot i (1-based), or nil.
function ka2Mon(i)
    local p = sym("gPlayerParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    if personality == 0 and otId == 0 then return nil end
    local key = personality ~ otId
    local g = ka2GrowthPos[(personality % 24) + 1]
    local species = (emu:read32(p + 0x20 + g * 12) ~ key) & 0xFFFF
    if species == 0 then return nil end
    return species, emu:read8(p + 0x54)
end

-- Marks the named Kanto trainers (TRAINER_KANTO_*) beaten.
function ka2Beat(...)
    for _, name in ipairs({...}) do setflag(ktrFlag(ktrId(name))) end
end

-- Goes from the overworld to the first tile of a path, then holds each direction once per
-- step: {{KEY.UP, 3}, {KEY.LEFT, 2}}. Returns true if the player is still in control.
function ka2Walk(path)
    for _, seg in ipairs(path) do walk(seg[1], seg[2]) end
    return hascontrol()
end

-- A strong lead so wild Pokemon and trainers are easy, and no repel worries.
function ka2Ready()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT, C.MOVE_PSYCHIC) -- Swift: 20 PP and never misses
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE05_GET)
    setvar(C.VAR_KANTO_STARTER, 1)
    setflag(C.FLAG_KANTO_STORY_GOT_STARTER)
    repel()
    ktrSetBattleStyle()
end

-- After talking to the Magikarp salesman: prints his two pages and stops at the YES/NO box.
function ka2ToQuestion()
    wait(200); press(KEY.A, 1, 260); press(KEY.A, 1, 260)
end

-- How many of an item are in the Key Items pocket (SaveBlock1 + 0x5D8, 30 slots).
function ka2KeyItemCount(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for i = 0, 29 do
        local a = sb1 + 0x5D8 + i * 4
        if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
    end
    return n
end

-- Everything in the bag pockets we know about.
function ka2Count(item) return keBagCount(item) + ka2KeyItemCount(item) + hmcount(item) end

-- Waits for a battle to start (up to n frames), wins it, and waits for control. True if won.
function ka2Fight(n)
    for _ = 1, (n or 900) do
        if ktrInBattle() then break end
        wait(1)
    end
    if not ktrInBattle() then return false end
    return ktrWinBattle(900) -- smarter trainers make longer fights
end

-- Presses A through a scripted intro until the battle starts. Checks often, because A in
-- the battle itself would start fighting. True if a battle began.
function ka2ToBattle(limit)
    for _ = 1, (limit or 120) do
        if ktrInBattle() then return true end
        hold(KEY.A, 2); wait(8)
        if ktrInBattle() then return true end
        wait(8)
    end
    return false
end
