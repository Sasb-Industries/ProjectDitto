-- Gen 3 AI faults, each in a real trainer battle with a set-up team.
MAX_FRAMES = 60 * 60 * 30

-- Runs up to `turns` turns, the player using slot `slot`; returns the enemy's moves in order.
local function moves(turns, slot, seed)
    local out = {}
    for t = 1, turns do
        if not kbaiMenu() then break end
        out[#out + 1] = kbaiTurn(slot or 1, seed + t * 7919).move
    end
    return out
end

local function count(list, move)
    local n = 0
    for _, m in ipairs(list) do if m == move then n = n + 1 end end
    return n
end

local SPLASH = {C.MOVE_SPLASH}
local snorlax = {species = C.SPECIES_SNORLAX, level = 60, moves = SPLASH}

test(function()
    newgame()

    -- A faster AI never healed at all: a fallthrough subtracted 8 whatever its HP.
    kbaiStart({{species = C.SPECIES_STARMIE, level = 50, moves = {C.MOVE_RECOVER}, hpPct = 25}}, {snorlax}, 11)
    local m = moves(1, 1, 100)
    expect(m[1] == C.MOVE_RECOVER, "faster AI at 25% HP recovers (move " .. tostring(m[1]) .. ")")
    shot("kbai_heal")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_BLISSEY, level = 50, moves = {C.MOVE_SOFT_BOILED}}}, {snorlax}, 12)
    m = moves(6, 1, 200)
    expect(#m == 6 and count(m, C.MOVE_SOFT_BOILED) == 0, "no healing at full HP (" .. count(m, C.MOVE_SOFT_BOILED) .. "/" .. #m .. ")")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_SNORLAX, level = 50, moves = {C.MOVE_PROTECT}}}, {snorlax}, 13)
    m = moves(16, 1, 300)
    local twice = 0
    for i = 2, #m do if m[i] == C.MOVE_PROTECT and m[i - 1] == C.MOVE_PROTECT then twice = twice + 1 end end
    expect(#m == 16 and twice == 0, "never Protect twice running (" .. twice .. " in " .. #m .. ")")
    expect(count(m, C.MOVE_PROTECT) >= 3, "Protect still used again after a gap (" .. count(m, C.MOVE_PROTECT) .. ")")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_SNORLAX, level = 50, moves = {C.MOVE_TOXIC}}},
        {{species = C.SPECIES_BLISSEY, level = 80, moves = {C.MOVE_SUBSTITUTE, C.MOVE_SPLASH}}}, 14)
    kbaiMenu()
    kbaiTurn(1, 401)
    m = moves(10, 2, 400)
    expect(#m == 10 and count(m, C.MOVE_TOXIC) == 0, "no Toxic into a Substitute (" .. count(m, C.MOVE_TOXIC) .. "/" .. #m .. ")")
    shot("kbai_substitute")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_SNORLAX, level = 50, moves = {C.MOVE_YAWN}}},
        {{species = C.SPECIES_SNORLAX, level = 60, moves = SPLASH, status = 0x40}}, 15)
    m = moves(10, 1, 500)
    expect(#m == 10 and count(m, C.MOVE_YAWN) == 0, "no Yawn on a paralyzed target (" .. count(m, C.MOVE_YAWN) .. "/" .. #m .. ")")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_NINETALES, level = 50, moves = {C.MOVE_WILL_O_WISP}}},
        {{species = C.SPECIES_BLASTOISE, level = 60, moves = SPLASH}}, 16)
    m = moves(30, 1, 600) -- the AI picks it only now and then
    expect(count(m, C.MOVE_WILL_O_WISP) >= 1, "Will-O-Wisp used on a Water type (" .. count(m, C.MOVE_WILL_O_WISP) .. ")")
    expect(count(m, C.MOVE_WILL_O_WISP) <= 2, "and not again once it is burned")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_TYPHLOSION, level = 50, moves = {C.MOVE_OVERHEAT}}},
        {{species = C.SPECIES_FLAREON, level = 60, moves = SPLASH, hp = 1}}, 17)
    m = moves(1, 1, 700)
    expect(m[1] == C.MOVE_SPLASH, "no Overheat into Flash Fire, even for a knock-out (move " .. tostring(m[1]) .. ")")
    kbaiEnd()

    kbaiStart({{species = C.SPECIES_SNORLAX, level = 50, moves = {C.MOVE_AROMATHERAPY}, status = 0x10}}, {snorlax}, 18)
    m = moves(10, 1, 800)
    expect(count(m, C.MOVE_AROMATHERAPY) == 1, "a burned AI uses Aromatherapy, once (" .. count(m, C.MOVE_AROMATHERAPY) .. ")")
    kbaiEnd()

    -- Already right in Emerald; kept so it stays right.
    kbaiStart({{species = C.SPECIES_LUDICOLO, level = 50, moves = {C.MOVE_FAKE_OUT}}}, {snorlax}, 19)
    m = moves(6, 1, 900)
    local late = count(m, C.MOVE_FAKE_OUT) - (m[1] == C.MOVE_FAKE_OUT and 1 or 0)
    expect(#m == 6 and late == 0, "no Fake Out after the first turn (" .. late .. ")")
    kbaiEnd()
end)
