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
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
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
