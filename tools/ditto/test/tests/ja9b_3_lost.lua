-- CELEBI run from (ja9b_4 knocks it out): the GS BALL is spent and the shrine is quiet until the Hoenn league is beaten,
-- then it comes back (again after losing it again), until it is caught.
local function toCelebi()
    face(KEY.UP); interact()
    for _ = 1, 60 do
        wait(70)
        if ktrInBattle() then break end
        hold(KEY.A, 4)
    end
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_CELEBI and lvl == 70, "CELEBI Lv 70 (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
end

local function lost(tag)
    expect(ja9BackToField(), "back in the forest (" .. tag .. ")")
    wait(60)
    expect(ja9bChain() == 5 and not flag(C.FLAG_JOHTO_STORY_CAUGHT_CELEBI), "not caught (" .. tag .. ")")
end

local function quiet(tag)
    face(KEY.UP); interact()
    local t = ja9bScene()
    expect(ja2Has(t, "protector") and not ja2Has(t, "stirring") and not ktrInBattle(), "quiet (" .. tag .. ")")
end

test(function()
    ja9bStart()
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    setvar(C.VAR_JOHTO_CELEBI_CHAIN, 4)
    giveitem(C.ITEM_GS_BALL)
    warp(C.MAP_ILEX_FOREST, 8, 23)
    toCelebi()
    expect(ja9Run(), "ran from CELEBI")
    lost("ran")
    expect(ja2Count(C.ITEM_GS_BALL) == 0, "the BALL is spent")
    expect(keObjectAt(8, 26) == nil and keObjectAt(8, 29) == nil and at(C.MAP_ILEX_FOREST, 8, 24), "no KURT (" .. where() .. ")")
    shot("ja9b_3_ran")
    step(KEY.UP)
    quiet("before the league")

    setflag(C.FLAG_SYS_GAME_CLEAR)
    warp(C.MAP_ILEX_FOREST, 8, 23)
    face(KEY.UP); interact()
    wait(150); shot("ja9b_3_stirs")
    for _ = 1, 30 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(70)
    end
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == C.SPECIES_CELEBI and lvl == 70, "it came back after the league, Lv 70")
    expect(ja9Run(), "ran again")
    lost("ran again")

    giveitem(C.ITEM_MASTER_BALL, 1)
    warp(C.MAP_ILEX_FOREST, 8, 23)
    toCelebi()
    ja9Catch()
    expect(ja9BackToField(), "back after the catch")
    expect(ja9Outcome() == 7 and flag(C.FLAG_JOHTO_STORY_CAUGHT_CELEBI), "caught at the rematch")
    quiet("once caught")
end)
