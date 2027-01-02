-- The Wise Trio's Rainbow Wing (eighth badge, all three beasts met), the stairs, the climb on foot to
-- the roof and Ho-Oh: run from, beaten and caught, each time gone for good.
local function talk(n)
    for i = 1, (n or 40) do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(60)
    end
end

-- The keys of each floor's way (ledge hops take two tiles; found with check_johto_reach.py's search),
-- then the warp tile they end beside.
local CLIMB = {
    {C.MAP_TIN_TOWER_1F, 10, 2, ""},
    {C.MAP_TIN_TOWER_2F, 10, 14, "DDDRDDDDDDDDD"},
    {C.MAP_TIN_TOWER_3F, 16, 2, "UURRRRRUUUULLLDLLLULLLUUUURRRRRRUUR"},
    {C.MAP_TIN_TOWER_4F, 2, 4, "DDLLLDDDDLLLUUULLLUU"},
    {C.MAP_TIN_TOWER_5F, 11, 15, "UUUURRRRRRDLLLDDDRDDRRDD"},
    {C.MAP_TIN_TOWER_6F, 3, 9, "UUUUUUURRRRRUUUUUUULLLLLLLLLLLLLDDLDDDD"},
    {C.MAP_TIN_TOWER_7F, 10, 15, "UUUUUUURRRRRRRRRDRDDDDDLLLLDDD"},
    {C.MAP_TIN_TOWER_8F, 2, 11, "DDDDD"},
    {C.MAP_TIN_TOWER_9F, 2, 5, "LLLLLLLDLLD"},
    {C.MAP_TIN_TOWER_8F, 10, 3, "UUUULLLLL"},
    {C.MAP_TIN_TOWER_9F, 7, 9, "LDDLLL"},
}

local KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}

local function meetHoOh(tag)
    expect(talkto(9, 5), "talking to Ho-Oh (" .. tag .. ")")
    shot("ja9_hooh_" .. tag .. "_cry")
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_HO_OH and lvl == 75, "Ho-Oh Lv 75 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    local p = sym("gEnemyParty")
    shot("ja9_hooh_" .. tag .. "_battle")
end

local function gone(tag)
    expect(ja9BackToField(), "back on the roof (" .. tag .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_FOUGHT_HO_OH) and keObjectAt(9, 5) == nil, "Ho-Oh is gone (" .. tag .. ")")
    warp(C.MAP_TIN_TOWER_ROOF, 9, 12)
    expect(keObjectAt(9, 5) == nil, "and stays gone (" .. tag .. ")")
end

test(function()
    ja9Ready()
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUICUNE)
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED)

    warp(C.MAP_TIN_TOWER_1F, 9, 12)
    expect(keObjectAt(9, 1) == nil and keObjectAt(5, 9) ~= nil, "without the eighth badge the three below are here")
    expect(metatile(10, 2) == C.METATILE_Johto_TinTower_FLOOR, "no stairs")
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_ECRUTEAK_CITY, 37, 8)
    warp(C.MAP_TIN_TOWER_1F, 9, 12)
    warp(C.MAP_TIN_TOWER_1F, 9, 4)
    local seen = {}
    for _, o in ipairs(keObjects()) do seen[o.localId] = true end
    expect(seen[8] and seen[9] and seen[10], "the three upstairs are here (they wander a step)")
    expect(keObjectAt(5, 9) == nil, "the other three are not")

    expect(talkto(4, 2), "sage 4"); wait(60); shot("ja9_sage4"); talk()
    expect(talkto(14, 2), "sage 6"); wait(60); shot("ja9_sage6"); talk()
    expect(talkto(9, 1), "sage 5"); wait(60); shot("ja9_sage5")
    talk()
    shot("ja9_stairs_open")
    expect(kitmCount("key", C.ITEM_RAINBOW_WING) == 1, "the RAINBOW WING")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_RAINBOW_WING), "flag set")
    expect(metatile(10, 2) == C.METATILE_Johto_TinTower_STAIRS, "the stairs are there (" .. metatile(10, 2) .. ")")
    expect(talkto(9, 1), "sage 5 again"); talk()
    expect(kitmCount("key", C.ITEM_RAINBOW_WING) == 1, "only one WING")

    -- On foot to the roof.
    for i, s in ipairs(CLIMB) do
        expect(map() == s[1], "on floor " .. i .. " (" .. where() .. ")")
        if i == 1 then
            go(s[2], s[3] + 1, {replans = 40}); step(KEY.UP)
        else
            for k in s[4]:gmatch(".") do
                if map() ~= s[1] then break end
                step(KEYS[k])
            end
            local x, y = pos()
            if map() == s[1] then
                step(s[2] > x and KEY.RIGHT or s[2] < x and KEY.LEFT or s[3] > y and KEY.DOWN or KEY.UP)
            end
        end
        wait(120)
        if i == 1 or i == 7 then shot("ja9_climb_" .. i) end
    end
    expect(map() == C.MAP_TIN_TOWER_ROOF, "on the roof (" .. where() .. ")")
    shot("ja9_roof")
    expect(not flag(C.FLAG_JOHTO_HIDE_TIN_TOWER_ROOF_HO_OH), "Ho-Oh is waiting")

    meetHoOh("run")
    expect(ja9Run(), "ran away")
    gone("run")

    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_HO_OH)
    warp(C.MAP_TIN_TOWER_ROOF, 9, 12)
    meetHoOh("win")
    -- keep the lead alive; PSYCHIC is the only move
    for _ = 1, 200 do
        if not ktrInBattle() then break end
        emu:write16(sym("gBattleMons") + 0x28, emu:read16(sym("gBattleMons") + 0x2C))
        emu:write8(sym("gBattleMons") + 0x24, 10)
        hold(KEY.A, 4); wait(16)
    end
    gone("win")

    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_HO_OH)
    giveitem(C.ITEM_MASTER_BALL)
    warp(C.MAP_TIN_TOWER_ROOF, 9, 12)
    meetHoOh("catch")
    ja9Catch()
    gone("catch")
    expect(kitmMon(1).species == C.SPECIES_HO_OH, "Ho-Oh is in the party")

    -- After Ho-Oh: the sages' second lines and Eusine.
    warp(C.MAP_TIN_TOWER_1F, 9, 4)
    expect(keObjectAt(8, 3) ~= nil, "Eusine is back")
    expect(talkto(9, 1), "sage 5 after"); wait(90); shot("ja9_sage5_after"); talk()

    -- Without the WING there is no Ho-Oh.
    clearflag(C.FLAG_JOHTO_STORY_FOUGHT_HO_OH)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    for i = 0, 52 do emu:write32(sb1 + 0x5D8 + i * 4, 0) end
    warp(C.MAP_TIN_TOWER_ROOF, 9, 12)
    expect(keObjectAt(9, 5) == nil, "no WING, no Ho-Oh")
    kclkRelease()
end)
