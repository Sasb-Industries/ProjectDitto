-- Helpers for the Johto area 3b tests (National Park, the Bug-Catching Contest): names start with
-- "ja3b". They lean on kanto.lua (talkto, hascontrol), kitm.lua and kclk.lua.

-- A lead and one spare, the clock on Monday noon.
function ja3bReady()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT)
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
