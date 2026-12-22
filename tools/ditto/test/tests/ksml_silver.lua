-- SILVER in the Dragon's Den: every day until the egg is taken, then Tue/Thu/Sat with one
-- rematch a day; the stronger team once the player is back in Hoenn.
MAX_FRAMES = 60 * 60 * 30
local function den() warp(C.MAP_DRAGONS_DEN_B1F, 20, 25); wait(30) end
local function there() return ka1Object(3) ~= nil end

local function challenge(tag)
    interact()
    local asked = untilmenu(40)
    if asked and tag then shot(tag) end
    return asked
end

local function fight(tag, lead, species)
    hold(KEY.A, 4)
    for _ = 1, 60 do
        if ktrInBattle() then break end
        wait(20); hold(KEY.A, 4)
    end
    expect(ktrInBattle(), tag .. ": the battle began")
    wait(400); shot(tag .. "_battle")
    local n = 0
    for i = 1, 6 do if ktrEnemy(i) then n = n + 1 end end
    local sp, lvl = ktrEnemy(1)
    local last, lastLvl = ktrEnemy(6)
    expect(n == 6 and sp == C.SPECIES_SNEASEL and lvl == lead and last == species and lastLvl == lead + 1,
           tag .. ": six, lead " .. tostring(lvl) .. ", ace " .. tostring(last) .. " " .. tostring(lastLvl))
end

test(function()
    kstrJohtoStart(C.SPECIES_CHIKORITA, 1)   -- Monday
    ktrSetBattleStyle()
    for _ = 1, 4 do givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_ICE_BEAM, C.MOVE_THUNDERBOLT, C.MOVE_FLAMETHROWER) end

    for wd = 0, 6 do
        kclkSet(wd, 12); den()
        expect(there(), "egg not taken: there on weekday " .. wd)
    end
    kclkSet(1, 12); den(); kstrFindSilver()
    kstrAnswer(true); kstrFinish("ksml_silver_egg")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG), "egg taken on a Monday")
    interact(); wait(90); shot("ksml_silver_monday_after_egg"); dismiss()
    expect(not flag(C.FLAG_DITTO_BEAT_SILVER_TODAY) and not ktrInBattle(), "no battle on a Monday")

    for _, wd in ipairs({0, 1, 3, 5}) do
        kclkSet(wd, 12); den()
        expect(not there(), "egg taken: gone on weekday " .. wd)
    end
    for _, wd in ipairs({2, 4, 6}) do
        kclkSet(wd, 12); den()
        expect(there(), "egg taken: there on weekday " .. wd)
    end

    -- Saturday: refuse, then fight.
    kstrFindSilver()
    expect(challenge("ksml_silver_offer"), "a YES/NO challenge")
    hold(KEY.B, 4); wait(60); dismiss()
    expect(not flag(C.FLAG_DITTO_BEAT_SILVER_TODAY), "refusing keeps the rematch")
    expect(challenge(), "asked again")
    fight("ksml_silver_first", 70, C.SPECIES_TYPHLOSION)
    expect(ksmlWin(4000), "won")
    wait(60); shot("ksml_silver_after"); dismiss()
    expect(flag(C.FLAG_DITTO_BEAT_SILVER_TODAY), "beaten today")
    interact(); expect(not untilmenu(8), "no second battle the same day"); dismiss()
    expect(not ktrInBattle(), "still in the field")

    -- Tuesday, after midnight cleared the daily flags, back in Hoenn: the stronger team.
    clearflag(C.FLAG_DITTO_BEAT_SILVER_TODAY)
    setflag(C.FLAG_DITTO_RETURNED_TO_HOENN)
    kclkSet(2, 12); den(); kstrFindSilver()
    expect(challenge(), "offered again another day")
    fight("ksml_silver_late", 84, C.SPECIES_TYPHLOSION)
    expect(ksmlWin(4000), "won the late team")
    wait(60); dismiss()
    expect(flag(C.FLAG_DITTO_BEAT_SILVER_TODAY), "beaten today (late)")
end)
