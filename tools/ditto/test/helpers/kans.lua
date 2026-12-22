-- Helpers for the tests of Sasha's 2026-12-21 Kanto answers (tests/kans_*.lua). Names start with "kans".

-- A new game with a strong lead, every Kanto badge and Surf.
function kansReady()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_CUT)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    kantobadges(7)
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE05_GET)
    ktrSetBattleStyle()
    repel()
end

-- Presses A, letting text print, until the player has control. False if it never does.
function kansPlay(limit)
    for _ = 1, (limit or 40) do
        if hascontrol() then return true end
        hold(KEY.A, 4); wait(50)
    end
    return false
end

function kansInParty() return (emu:read32(sym("gMain") + 4) & ~1) == (sym("CB2_UpdatePartyMenu") & ~1) end

-- Route 5's Day-Care: SaveBlock1's last 84 bytes (the BoxPokemon, then its steps).
-- The step count is the last word of SaveBlock1: when the build prints a new SaveBlock1 size, change it here.
local SB1_SIZE = 14104
function kansDaycareSteps() return emu:read32(emu:read32(SYM.gSaveBlock1Ptr) + SB1_SIZE - 4) end
function kansSetDaycareSteps(n) emu:write32(emu:read32(SYM.gSaveBlock1Ptr) + SB1_SIZE - 4, n) end

-- Makes party slot i (1-based) hold ORANGE MAIL: the held item in the encrypted growth substruct,
-- the checksum, and the unencrypted mail id.
function kansGiveMail(i)
    local p = sym("gPlayerParty") + (i - 1) * 100
    local pid, otid = emu:read32(p), emu:read32(p + 4)
    local key = pid ~ otid
    local pos = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}
    local a = p + 32 + pos[pid % 24 + 1] * 12
    local plain = emu:read32(a) ~ key
    local new = (plain & 0xFFFF) | (C.ITEM_ORANGE_MAIL << 16)
    emu:write16(p + 28, (emu:read16(p + 28) + (new >> 16) - (plain >> 16)) & 0xFFFF)
    emu:write32(a, new ~ key)
    emu:write8(p + 0x55, 0)
end

-- Talks to Route 5's Day-Care man from below him and returns his first line.
function kansMan()
    go(4, 5); face(KEY.UP); interact(); wait(90)
    return keMessage()
end

-- From "Would you like me to raise one": YES, then picks party slot `n` in the party menu.
function kansLeave(n)
    hold(KEY.A, 4); wait(90) -- finish the question
    hold(KEY.A, 4); wait(90) -- YES
    for _ = 1, 6 do
        if kansInParty() then break end
        hold(KEY.A, 4); wait(90)
    end
    wait(40)
    press(KEY.DOWN, n - 1, 20)
    hold(KEY.A, 4); wait(60)
    shot("kans_daycare_menu")
    hold(KEY.A, 4); wait(150) -- STORE
end

-- Presses A until the current message contains `text` (answering YES on the way).
function kansUntil(text, limit)
    for _ = 1, (limit or 14) do
        if keMessage():find(text) then wait(150); return true end
        hold(KEY.A, 4); wait(120)
    end
    return keMessage():find(text) ~= nil
end

-- A tutor conversation: presses A (answering YES) to the party menu, picks party slot `n`,
-- then presses A until it is over. False if the menu never opened.
function kansTeach(n, tag)
    for _ = 1, 20 do
        if kansInParty() then break end
        hold(KEY.A, 4); wait(90)
    end
    if not kansInParty() then return false end
    wait(60)
    press(KEY.DOWN, n - 1, 20)
    shot(tag .. "_party")
    hold(KEY.A, 4); wait(150)
    return kansPlay(60)
end
