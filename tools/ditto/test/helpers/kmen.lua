-- Helpers for the menu tests (tests/kmen_*.lua).

-- Substruct order by personality % 24: where the growth substruct (0) sits (src/pokemon.c, GetSubstruct).
local KMEN_POS0 = {0,0,0,0,0,0, 1,1,2,3,2,3, 1,1,2,3,2,3, 1,1,2,3,2,3}

-- The Kurt-ball bits (0 = none, 1-7) of the Pokemon in PC box 1, slot `slot` (0-based), read
-- straight from the encrypted box data.
function kmenBoxKurtBall(slot)
    local a = emu:read32(sym("gPokemonStoragePtr")) + 4 + slot * 80
    local personality, otid = emu:read32(a), emu:read32(a + 4)
    if personality == 0 and otid == 0 then return nil end
    local sub = a + 32 + KMEN_POS0[personality % 24 + 1] * 12
    local word = emu:read32(sub + 8) ~ personality ~ otid
    return (word >> 16) & 7, word >> 19 -- kurtBall, the rest of the old filler
end

-- Shows the summary of party slot `slot` (1-based) from the field, screenshots it, and returns.
function kmenSummary(slot, tag)
    setflag(C.FLAG_SYS_POKEMON_GET)
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(120)          -- POKEMON
    for _ = 2, slot do press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4); wait(30)
    hold(KEY.A, 4); wait(150)          -- SUMMARY
    shot(tag)
    for _ = 1, 9 do hold(KEY.B, 4); wait(50) end
    clearflag(C.FLAG_SYS_POKEMON_GET)
end

-- In a new wild battle, switches to party slot 2 and screenshots its send-out.
function kmenSendOut(tag)
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_ZIGZAGOON, 3, 0)
    expect(kitmWaitBattleMenu(), tag .. ": the battle menu comes up")
    press(KEY.DOWN, 1, 20)             -- POKEMON
    hold(KEY.A, 4); wait(120)
    press(KEY.DOWN, 1, 20)
    hold(KEY.A, 4); wait(40)
    hold(KEY.A, 4)                     -- SHIFT
    wait(388)                          -- the recall and the call-out text
    for i = 1, 30 do wait(3); shot(tag .. "_" .. string.format("%02d", i)) end
    expect(kitmWaitBattleMenu(), tag .. ": the battle goes on after the switch")
    press(KEY.DOWN, 1, 12); press(KEY.RIGHT, 1, 12)
    hold(KEY.A, 4); wait(60)           -- RUN
    dismiss(200); wait(120)
end

-- Turns the National Dex on, so the Pokedex lists every species by national number.
function kmenNationalDex()
    emu:write8(emu:read32(SYM.gSaveBlock2Ptr) + 0x19, 1)    -- pokedex.mode = national
    emu:write8(emu:read32(SYM.gSaveBlock2Ptr) + 0x1A, 0xDA) -- pokedex.nationalMagic
    cmd(3, C.VAR_NATIONAL_DEX, 0x302)
    setflag(C.FLAG_SYS_NATIONAL_DEX)
    setflag(C.FLAG_SYS_POKEDEX_GET)
end

-- From the field: opens the Pokedex on national number `num` and goes to its AREA screen.
-- `first` is the lowest national number seen: the list starts there.
function kmenDexArea(num, first)
    emu:write16(sym("sLastSelectedPokemon"), 0)
    hold(KEY.START, 4); wait(40)
    hold(KEY.A, 4); wait(150)          -- POKEDEX (the first entry)
    local n = num - first
    for _ = 1, n // 7 do press(KEY.RIGHT, 1, 30) end
    for _ = 1, n % 7 do press(KEY.DOWN, 1, 30) end
    wait(60)
    hold(KEY.A, 4); wait(300)          -- the entry
    hold(KEY.A, 4); wait(150)          -- AREA
end

function kmenDexClose()
    for _ = 1, 6 do hold(KEY.B, 4); wait(80) end
end
