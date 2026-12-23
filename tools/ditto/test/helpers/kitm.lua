-- Helpers for the Johto item tests (tests/kitm_*.lua): the bag pockets and the START menu.

-- The bag pockets, by their place in gBagPockets (src/item.c): each entry is a pointer to the slots
-- and their number, so a change of pocket size needs no change here.
KITM_POCKET = {items = 0, balls = 1, tmhm = 2, berries = 3, key = 4}
function kitmPocket(name)
    local e = sym("gBagPockets") + KITM_POCKET[name] * 8
    return emu:read32(e), emu:read8(e + 4)
end

-- The item ids in a pocket, in slot order, with their quantities: { {id, qty}, ... }.
-- Quantities are XORed with the low half of SaveBlock2's encryption key at 0xAC.
function kitmSlots(name)
    local slots, size = kitmPocket(name)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    local out = {}
    for i = 0, size - 1 do
        local a = slots + i * 4
        local id = emu:read16(a)
        if id ~= 0 then out[#out + 1] = {id, emu:read16(a + 2) ~ key} end
    end
    return out
end

function kitmCount(name, item)
    for _, s in ipairs(kitmSlots(name)) do if s[1] == item then return s[2] end end
    return 0
end

-- The slot index (1-based) of an item in a pocket, or nil.
function kitmIndex(name, item)
    for i, s in ipairs(kitmSlots(name)) do if s[1] == item then return i end end
    return nil
end

-- Opens the bag from the START menu (BAG is the first entry in a new game, with or without
-- a Pokemon, as the POKEMON entry needs the Pokedex flag; pass true to press DOWN first).
function kitmOpenBag(hasParty)
    -- The bag remembers its pocket and cursors (gBagPosition: pocket at +5, then the arrow, cursors
    -- and scroll positions); start every visit on the first pocket, first entry.
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    hold(KEY.START, 4); wait(40)
    if hasParty then press(KEY.DOWN, 1, 12) end
    hold(KEY.A, 4); wait(90)
end

-- Closes the bag and the START menu with B.
function kitmCloseBag()
    for _ = 1, 4 do hold(KEY.B, 4); wait(40) end
end

-- Moves the bag from the Items pocket to a pocket (items 0, balls 1, tmhm 2, berries 3, key 4).
function kitmGoPocket(n)
    for _ = 1, n do press(KEY.RIGHT, 1, 24) end
end

-- Moves the list cursor down n entries.
function kitmDown(n)
    for _ = 1, n do press(KEY.DOWN, 1, 8) end
    wait(30)
end

-- All the new Johto items, as {name, id}.
KITM_TMS = {
    {"TM51", C.ITEM_TM51},
    {"TM52", C.ITEM_TM52},
    {"TM53", C.ITEM_TM53},
    {"TM54", C.ITEM_TM54},
    {"TM55", C.ITEM_TM55},
    {"TM56", C.ITEM_TM56},
    {"TM57", C.ITEM_TM57},
    {"TM58", C.ITEM_TM58},
    {"TM59", C.ITEM_TM59},
    {"TM60", C.ITEM_TM60},
    {"TM61", C.ITEM_TM61},
    {"TM62", C.ITEM_TM62},
    {"TM63", C.ITEM_TM63},
}
KITM_KEYS = {
    {"SQUIRT_BOTTLE", C.ITEM_SQUIRT_BOTTLE},
    {"SECRET_POTION", C.ITEM_SECRET_POTION},
    {"CLEAR_BELL", C.ITEM_CLEAR_BELL},
    {"SILVER_WING", C.ITEM_SILVER_WING},
    {"RAINBOW_WING", C.ITEM_RAINBOW_WING},
    {"GS_BALL", C.ITEM_GS_BALL},
    {"MYSTERY_EGG", C.ITEM_MYSTERY_EGG},
    {"RED_SCALE", C.ITEM_RED_SCALE},
    {"LOST_ITEM", C.ITEM_LOST_ITEM},
    {"MACHINE_PART", C.ITEM_MACHINE_PART},
    {"BLUE_CARD", C.ITEM_BLUE_CARD},
    {"PASS", C.ITEM_PASS},
}
KITM_APRICORNS = {
    {"RED_APRICORN", C.ITEM_RED_APRICORN},
    {"BLUE_APRICORN", C.ITEM_BLUE_APRICORN},
    {"YELLOW_APRICORN", C.ITEM_YELLOW_APRICORN},
    {"GREEN_APRICORN", C.ITEM_GREEN_APRICORN},
    {"WHITE_APRICORN", C.ITEM_WHITE_APRICORN},
    {"BLACK_APRICORN", C.ITEM_BLACK_APRICORN},
    {"PINK_APRICORN", C.ITEM_PINK_APRICORN},
}
KITM_BALLS = {
    {"LEVEL_BALL", C.ITEM_LEVEL_BALL},
    {"LURE_BALL", C.ITEM_LURE_BALL},
    {"MOON_BALL", C.ITEM_MOON_BALL},
    {"FRIEND_BALL", C.ITEM_FRIEND_BALL},
    {"FAST_BALL", C.ITEM_FAST_BALL},
    {"HEAVY_BALL", C.ITEM_HEAVY_BALL},
    {"LOVE_BALL", C.ITEM_LOVE_BALL},
}

-- Uses a TM from the bag on party slot `slot` (1 = first Pokemon): START > BAG > TMs & HMs >
-- the item > USE > YES > the Pokemon. `tag` names the screenshots. Leaves the game on the
-- result text; the caller screenshots and dismisses.
function kitmUseTM(item, slot, tag)
    kitmOpenBag(false)
    kitmGoPocket(2)
    -- The list opens on the first entry; walk down to this item's slot.
    kitmDown(kitmIndex("tmhm", item) - 1)
    hold(KEY.A, 4); wait(30)           -- the item menu
    shot(tag .. "_menu")
    hold(KEY.A, 4); wait(120)          -- USE: "Booted up a TM."
    hold(KEY.A, 4); wait(200)          -- "It contained X."
    hold(KEY.A, 4); wait(200)          -- "Teach X to a POKEMON?"
    shot(tag .. "_ask")
    hold(KEY.A, 4); wait(120)          -- YES: party menu
    for _ = 2, slot do press(KEY.DOWN, 1, 12) end
    shot(tag .. "_party")
    hold(KEY.A, 4); wait(200)          -- the chosen Pokemon
    shot(tag .. "_result")
end

-- The moves of a party slot (0-based), through the test hook (command 17).
function kitmMoves(slot)
    cmd(17, slot)
    return {emu:read16(MB_ARGS + 2), emu:read16(MB_ARGS + 4), emu:read16(MB_ARGS + 6), emu:read16(MB_ARGS + 8)}
end

function kitmHasMove(slot, move)
    for _, m in ipairs(kitmMoves(slot)) do if m == move then return true end end
    return false
end

-- A party slot's species, ball item id, friendship, level and HP (test hook command 15).
function kitmMon(slot)
    cmd(15, slot)
    return {species = emu:read16(MB_ARGS + 2), ball = emu:read16(MB_ARGS + 4), friendship = emu:read16(MB_ARGS + 6), level = emu:read16(MB_ARGS + 8), hp = emu:read16(MB_ARGS + 10)}
end

MB_ARGS = SYM.gDittoTest + 8

-- Every address a (possibly repeated static) function symbol has in the ROM.
function kitmSymAll(name)
    local nm = (os.getenv("DEVKITARM") or "/opt/devkitpro/devkitARM") .. "/bin/arm-none-eabi-nm"
    local f = io.popen(nm .. " " .. OUT .. "/../../pokeemerald_modern.elf")
    local out = {}
    for line in f:lines() do
        local addr, n = line:match("^(%x+) %a (%S+)$")
        if n == name then out[#out + 1] = tonumber(addr, 16) & ~1 end
    end
    f:close()
    return out
end

-- Waits until the player's battle controller is showing FIGHT / BAG / POKEMON / RUN.
function kitmWaitBattleMenu(limit)
    local addrs = kitmSymAll("HandleInputChooseAction")
    for i = 1, (limit or 400) do
        local fn = emu:read32(SYM_BCF) & ~1
        for _, a in ipairs(addrs) do if fn == a then wait(30); return true end end
        -- the intro text waits for A; press it every few steps (never at the menu)
        if i % 4 == 0 then emu:setKeys(KEY.A); wait(2); emu:setKeys(0) end
        wait(20)
    end
    return false
end

-- Throws `ball` (the only ball in the bag) in a wild battle against `species`/`level` (a
-- sleeping Pokemon with 1 HP, so any ball catches it). `fishing` makes it a fishing battle.
-- `tag` names the screenshots.
function kitmThrowBall(tag, species, level, fishing)
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, species, level, fishing and 1 or 0)
    expect(kitmWaitBattleMenu(), tag .. ": the battle menu comes up")
    shot(tag .. "_battle")
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end -- the bag opens on Items
    press(KEY.RIGHT, 1, 20)            -- FIGHT BAG / POKEMON RUN: BAG
    hold(KEY.A, 4); wait(90)
    press(KEY.RIGHT, 1, 24)            -- to the Poke Balls pocket
    shot(tag .. "_bag")
    hold(KEY.A, 4); wait(40)           -- the ball
    shot(tag .. "_menu")
    hold(KEY.A, 4); wait(60)           -- USE
    shot(tag .. "_throw")
    for i = 1, 25 do wait(20); shot(tag .. "_fly" .. string.format("%02d", i)) end
    shot(tag .. "_after")
end
