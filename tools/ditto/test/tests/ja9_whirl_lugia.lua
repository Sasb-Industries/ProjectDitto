-- Whirl Islands on foot: through Route 41's whirlpool, the north-east island, the pit floors and into
-- Lugia's chamber; Lugia is there only with the SILVER WING, and is gone for good once fought.
local KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
local function keys(s)
    for k in s:gmatch(".") do
        step(KEYS[k]); wait(10)
    end
    wait(60)
end

local function meet(tag)
    -- LUGIA stands on the water: surf up to it.
    if not surfing() then
        keys("U")
        expect(startsurf(KEY.UP), "surf in the chamber (" .. where() .. ")")
    end
    expect(go(9, 6), "below Lugia (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("ja9_lugia_" .. tag .. "_cry")
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_LUGIA and lvl == 70, "Lugia Lv 70 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    shot("ja9_lugia_" .. tag .. "_battle")
end

local function gone(tag)
    expect(ja9BackToField(), "back in the chamber (" .. tag .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_LUGIA) and keObjectAt(9, 5) == nil, "Lugia is gone (" .. tag .. ")")
    warp(C.MAP_WHIRL_ISLAND_LUGIA_CHAMBER, 9, 8)
    expect(keObjectAt(9, 5) == nil, "and stays gone (" .. tag .. ")")
end

test(function()
    ja9Ready()
    givemon(C.SPECIES_GYARADOS, 70, C.MOVE_SURF)
    giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    giveitem(C.ITEM_HM09)
    setflag(C.FLAG_BADGE05_GET)
    setflag(C.FLAG_BADGE_JOHTO_7_GET)

    warp(C.MAP_WHIRL_ISLAND_LUGIA_CHAMBER, 9, 8)
    expect(keObjectAt(9, 5) == nil, "without the SILVER WING the chamber is empty")
    shot("ja9_lugia_nowing")
    giveitem(C.ITEM_SILVER_WING)

    warp(C.MAP_ROUTE_41, 42, 26)
    expect(surfing(), "surfing south of the whirlpool (" .. where() .. ")")
    keys("U")
    face(KEY.UP)
    local before = metatile(42, 24)
    expect(not step(KEY.UP), "the whirlpool blocks")
    for _ = 1, 10 do
        if metatile(42, 24) ~= before then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); dismiss()
    expect(metatile(42, 24) ~= before, "Whirlpool cleared it")
    shot("ja9_route41_whirlpool")
    keys("UUUUUUUUU")
    expect(at(C.MAP_ROUTE_41, 42, 16), "ashore (" .. where() .. ")")
    expect(startsurf(KEY.UP), "surf (" .. where() .. ")")
    keys("L"); keys("LLLLLLLLLL"); keys("DDDD")
    expect(at(C.MAP_ROUTE_41, 31, 19), "at the south bank (" .. where() .. ")")
    expect(startsurf(KEY.DOWN), "surf again (" .. where() .. ")")
    keys("RRRRRU")
    wait(120)
    expect(map() == C.MAP_WHIRL_ISLAND_NE, "into the north-east island (" .. where() .. ")")
    setflag(C.FLAG_SYS_USE_FLASH)
    keys("UUUUURRRRRRRRRRRUURUUU")
    wait(120)
    expect(map() == C.MAP_WHIRL_ISLAND_B1F, "down to B1F (" .. where() .. ")")
    keys("DDDDDDDDDDDDDLDDLLLLLLLLDDDL")
    wait(120)
    expect(map() == C.MAP_WHIRL_ISLAND_B2F, "down to B2F (" .. where() .. ")")
    shot("ja9_whirl_b2f")
    expect(startsurf(KEY.DOWN), "surf in the pit (" .. where() .. ")")
    keys("DDDRDDDDD")
    wait(400)
    shot("ja9_whirl_current")
    keys("LLLLLU")
    wait(120)
    expect(map() == C.MAP_WHIRL_ISLAND_LUGIA_CHAMBER, "in Lugia's chamber (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_HIDE_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA), "Lugia is here")
    shot("ja9_lugia_chamber")

    meet("run")
    expect(ja9Run(), "ran away")
    gone("run")
    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_LUGIA)
    warp(C.MAP_WHIRL_ISLAND_LUGIA_CHAMBER, 9, 8)
    meet("win")
    for _ = 1, 900 do
        if not ktrInBattle() then break end
        emu:write16(sym("gBattleMons") + 0x28, emu:read16(sym("gBattleMons") + 0x2C))
        emu:write8(sym("gBattleMons") + 0x24, 10)
        hold(KEY.A, 4); wait(16)
    end
    gone("win")
    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_LUGIA)
    giveitem(C.ITEM_MASTER_BALL)
    warp(C.MAP_WHIRL_ISLAND_LUGIA_CHAMBER, 9, 8)
    meet("catch")
    ja9Catch()
    gone("catch")
    expect(kitmMon(2).species == C.SPECIES_LUGIA, "Lugia is in the party")
    kclkRelease()
end)
