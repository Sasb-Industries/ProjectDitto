-- Helpers for area 1 of the Kanto first visit (Oak's lab to Brock): tests/ka1_*.lua.
-- Names start with "ka1" so they cannot clash with the other helper files.

function ka1InNaming()
    return (emu:read32(SYM.gMain + 4) & ~1) == (sym("CB2_NamingScreen") & ~1)
end

-- Advances text and scenes with A until the player has control. A answers YES. On a naming
-- screen it types `name` (a list of {key, times}, nil for none) and confirms with START, A;
-- an empty entry keeps the default name. Battles are fought with the lead's first move
-- (set the battle style first: ktrSetBattleStyle()). Returns the number of A presses.
function ka1Advance(limit, name)
    local n = 0
    while true do
        if hascontrol() then return n end
        if ka1InNaming() then
            wait(60)
            for _, k in ipairs(name or {}) do press(k[1], k[2] or 1, 20) end
            if ka1OnNamed then ka1OnNamed() end
            hold(KEY.START, 4); wait(20)
            hold(KEY.A, 4); wait(200)
        else
            hold(KEY.A, 4); wait(16)
        end
        n = n + 1
        if n > (limit or 400) then error("scene never ended; " .. where()) end
    end
end

-- As ka1Advance, but answers NO (B) at the first yes/no box, after `before` A presses.
function ka1AdvanceNo(before)
    for _ = 1, before do hold(KEY.A, 4); wait(16) end
    hold(KEY.B, 4); wait(30)
end

-- A new game with a level 100 lead that wins every battle with its first move, the
-- HOENN POKéDEX, five HOENN badges and Surf/Cut, standing on Pallet Town's south shore.
function ka1Start()
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_SURF, C.MOVE_CUT)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_POKEDEX_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    ktrSetBattleStyle()
    repel()
end

-- Number of Pokemon in the party.
function ka1PartyCount() return emu:read8(sym("gPlayerPartyCount")) end

-- Species of party slot i (1-based), decrypted as in ktrEnemy().
function ka1PartySpecies(i)
    local p = sym("gPlayerParty") + (i - 1) * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    if personality == 0 and otId == 0 then return nil end
    local order = {0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3}
    local g = order[(personality % 24) + 1]
    return (emu:read32(p + 0x20 + g * 12) ~ (personality ~ otId)) & 0xFFFF, emu:read8(p + 0x54)
end

-- Is object local id `id` on this map visible (spawned and not hidden)? Returns x, y if so.
function ka1Object(localId)
    for i = 0, 15 do
        local o = sym("gObjectEvents") + i * 0x24
        if emu:read8(o) & 1 ~= 0 and emu:read8(o + 8) == localId then
            return emu:read16(o + 0x10) - 7, emu:read16(o + 0x12) - 7
        end
    end
    return nil
end

-- Walks the player onto a tile through a coord trigger (or anything that takes control):
-- steps `dir` once and returns true if a script took control.
function ka1StepIntoScene(dir)
    emu:setKeys(dir); wait(24); emu:setKeys(0); wait(30)
    return not hascontrol()
end

-- How many of an item the bag holds, over every pocket (key items and TMs included).
function ka1BagCount(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local n = 0
    for _, p in ipairs({{0x560, 30}, {0x5D8, 30}, {0x650, 16}, {0x690, 64}, {0x790, 46}}) do
        for i = 0, p[2] - 1 do
            local a = sb1 + p[1] + i * 4
            if emu:read16(a) == item then n = n + (emu:read16(a + 2) ~ key) end
        end
    end
    return n
end
