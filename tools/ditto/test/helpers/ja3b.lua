-- Helpers for the Johto area 3b tests (National Park, the Bug-Catching Contest): names start with
-- "ja3b". They lean on kanto.lua (talkto, hascontrol), kitm.lua and kclk.lua.

-- A lead and one spare, the clock on Monday noon.
function ja3bReady()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    kclkSet(1, 12)
end

function ja3bBalls() return keBagCount(C.ITEM_SAFARI_BALL) end
function ja3bPartyCount() return emu:read8(sym("gPlayerPartyCount")) end
function ja3bText() return (keMessage():gsub("\n", " ")) end

-- Presses A through messages until cond() (up to n presses), taking a shot of each page if tag.
function ja3bPress(cond, n, tag)
    for i = 1, (n or 40) do
        if cond() then return true end
        wait(40)
        if tag then shot(tag .. "_" .. i) end
        hold(KEY.A, 4)
        wait(30)
    end
    return cond()
end

-- Talks to the Route 36 officer and takes part; ends standing in the park.
function ja3bEnter(tag)
    warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60)
    face(KEY.UP)
    local ok = talkto(0, 3)
    expect(ok, "talked to the officer")
    local arrived = ja3bPress(function() return at(C.MAP_NATIONAL_PARK_BUG_CONTEST) end, 50, tag)
    wait(120)
    expect(arrived, "in the park (" .. where() .. ")")
    ja3bPress(hascontrol, 5)
end

-- Walks in the east grass patch until a battle starts. Returns true if one did.
function ja3bGrass()
    if not at(C.MAP_NATIONAL_PARK_BUG_CONTEST, 30, 22) and not at(C.MAP_NATIONAL_PARK_BUG_CONTEST, 29, 22) then
        warp(C.MAP_NATIONAL_PARK_BUG_CONTEST, 30, 22); wait(60)
    end
    SYM_BCF = sym("gBattlerControllerFuncs")
    for i = 1, 200 do
        local dir = (pos() == 30) and KEY.LEFT or KEY.RIGHT
        emu:setKeys(dir); wait(16); emu:setKeys(0); wait(4)
        if ja3bPartyCount() == 1 and not hascontrol() then return true end
    end
    return false
end

-- In the battle menu: throws PARK BALLS until the battle ends (the party is whole again).
function ja3bThrow(tag)
    for try = 1, 18 do
        local foe = sym("gBattleMons") + 0x58 -- the wild one: 1 HP and asleep, so it is soon caught
        emu:write16(foe + 0x28, 1); emu:write32(foe + 0x4C, 7)
        for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
        press(KEY.UP, 1, 8); press(KEY.LEFT, 1, 8)
        press(KEY.RIGHT, 1, 20)
        hold(KEY.A, 4); wait(90)
        if tag and try == 1 then shot(tag .. "_items") end
        press(KEY.RIGHT, 1, 24)
        if tag and try == 1 then shot(tag .. "_balls") end
        hold(KEY.A, 4); wait(40)
        hold(KEY.A, 4); wait(400)
        if tag and try == 1 then shot(tag .. "_thrown") end
        -- B presses through the rest: the miss or catch text, and the POKeDEX page
        for i = 1, 60 do
            if ja3bPartyCount() > 1 then wait(90); return true end
            local fn = emu:read32(SYM_BCF) & ~1
            local menu = false
            for _, a in ipairs(kitmSymAll("HandleInputChooseAction")) do if fn == a then menu = true end end
            if menu then break end
            hold(KEY.B, 4); wait(30)
        end
    end
    return false
end

-- ---- party memory (setup and comparison only) ----
local ja3bOrders = {"GAEM","GAME","GEAM","GEMA","GMAE","GMEA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
                    "EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"}
function ja3bMon(i) return sym("gPlayerParty") + i * 100 end

-- Reads and (if f) changes substruct `which` ("G" growth, "M" misc) of party mon i; keeps the checksum right.
function ja3bSub(i, which, off, value)
    local a = ja3bMon(i)
    local pid = emu:read32(a)
    local key = pid ~ emu:read32(a + 4)
    local pos = ja3bOrders[pid % 24 + 1]:find(which, 1, true) - 1
    local at_ = a + 0x20 + pos * 12 + off
    local word = emu:read32(at_) ~ key
    if value then
        emu:write32(at_, value ~ key)
        local sum = 0
        for w = 0, 11 do
            local d = emu:read32(a + 0x20 + w * 4) ~ key
            sum = (sum + (d & 0xFFFF) + (d >> 16)) & 0xFFFF
        end
        emu:write16(a + 0x1C, sum)
    end
    return word
end
function ja3bHeld(i) return ja3bSub(i, "G", 0) >> 16 end
function ja3bSetHeld(i, item) ja3bSub(i, "G", 0, (ja3bSub(i, "G", 0) & 0xFFFF) | (item << 16)) end
function ja3bSetExp(i, exp) ja3bSub(i, "G", 4, exp) end
function ja3bSetEgg(i)
    ja3bSub(i, "M", 4, ja3bSub(i, "M", 4) | 0x40000000)
    emu:write8(ja3bMon(i) + 0x13, emu:read8(ja3bMon(i) + 0x13) | 4)
end
function ja3bSetHP(i, hp) emu:write16(ja3bMon(i) + 0x56, hp) end
function ja3bWho(i) return {pid = emu:read32(ja3bMon(i)), hp = emu:read16(ja3bMon(i) + 0x56), held = ja3bHeld(i)} end
function ja3bSwapMons(i, j)
    for k = 0, 99 do
        local a, b = emu:read8(ja3bMon(i) + k), emu:read8(ja3bMon(j) + k)
        emu:write8(ja3bMon(i) + k, b); emu:write8(ja3bMon(j) + k, a)
    end
end

-- ---- flow ----
-- Talks to the officer at the given gate and presses on until the message holds `needle`.
function ja3bOffer(needle, tag)
    face(KEY.UP)
    expect(talkto(0, 3), tag .. ": talked to the officer")
    local found = false
    for _ = 1, 30 do
        if ja3bText():find(needle, 1, true) then found = true; break end
        wait(60); hold(KEY.A, 4); wait(30)
    end
    wait(150); shot(tag)
    expect(found, tag .. ": says '" .. needle .. "' (" .. ja3bText() .. ")")
    for _ = 1, 10 do if hascontrol() then break end; hold(KEY.B, 4); wait(60) end
end

-- One ordinary catch in the park (the wild one set to 1 HP, asleep).
function ja3bCatchOne()
    expect(ja3bGrass(), "a wild battle")
    expect(kitmWaitBattleMenu(), "battle menu")
    expect(ja3bThrow(), "caught")
    ja3bPress(hascontrol, 20)
end

-- RETIRE from the start menu and through the judging, to control at the Route 36 gate. Returns the messages seen.
function ja3bRetire(tag)
    emu:write8(sym("sStartMenuCursorPos"), 0)
    hold(KEY.START, 4); wait(60); hold(KEY.A, 4); wait(90)
    return ja3bFinish(tag)
end
function ja3bFinish(tag)
    local seen = ""
    for i = 1, 90 do
        if at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE) and hascontrol() then break end
        wait(60)
        seen = seen .. " | " .. ja3bText()
        if tag and (ja3bText():find("Placing", 1, true) or ja3bText():find("full", 1, true)
                    or ja3bText():find("finisher", 1, true)) then shot(tag .. "_" .. i) end
        hold(KEY.A, 4); wait(20)
    end
    expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE), "at the Route 36 gate (" .. where() .. ")")
    return seen
end

-- Only the listed contestants (1..10) take part in the judging.
function ja3bContestants(list)
    local f = {C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_1A, C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_2A,
        C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_3A, C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_4A,
        C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_5A, C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_6A,
        C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_7A, C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_8A,
        C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_9A, C.FLAG_JOHTO_HIDE_BUG_CATCHING_CONTESTANT_10A}
    for i = 1, 10 do setflag(f[i]) end
    for _, n in ipairs(list) do clearflag(f[n]) end
end

function ja3bFillItems()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local key = emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF
    for i = 0, 29 do
        emu:write16(sb1 + 0x560 + i * 4, C.ITEM_POTION); emu:write16(sb1 + 0x562 + i * 4, 99 ~ key)
    end
end
