-- Fuchsia Gym: a real battle against Koga, then the SOULBADGE (Kanto badge 5), TM06, and
-- the gym's own trainers marked beaten. The invisible walls are walked through for real.
test(function()
    newgame()
    ka5FastText()
    ka5Lead(C.SPECIES_MEWTWO, C.MOVE_PSYCHIC)
    -- the gym's trainers would stop the walk, so every trainer is marked beaten; Koga's own
    -- flag is cleared again below
    keBeatKantoTrainers()
    expect(enterdoor(C.MAP_FUCHSIA_CITY, 9, 32, C.MAP_FUCHSIA_CITY_GYM), "entered the gym (" .. where() .. ")")
    shot("ka5_koga_door")
    expect(go(7, 14), "walked through the invisible walls to below Koga (" .. where() .. ")")
    shot("ka5_koga_platform")
    face(KEY.UP)
    expect(not flag(C.FLAG_BADGE_KANTO_5_GET) and ka5Count(C.ITEM_TM06) == 0, "no badge or TM06 yet")
    -- the gym trainers are beaten here only because the test marked them; clear Kayden to prove
    -- the script re-marks them
    local kayden = ktrFlag(ktrId("TRAINER_KANTO_JUGGLER_KAYDEN"))
    clearflag(kayden)
    clearflag(ktrFlag(ktrId("TRAINER_KANTO_LEADER_KOGA")))
    interact()
    shot("ka5_koga_intro")
    local began = false
    for _ = 1, 150 do
        if ktrInBattle() then began = true; break end
        hold(KEY.A, 4); wait(25)
    end
    expect(began, "Koga's battle started")
    local sp, lvl = ktrEnemy(1)
    expect(sp ~= nil and lvl >= 30, "Koga's lead is a real Pokemon (species " .. tostring(sp) .. ", Lv " .. tostring(lvl) .. ")")
    expect(ktrWinBattle(900), "won the battle")
    wait(60)
    shot("ka5_koga_badge")
    dismiss(250)
    expect(flag(C.FLAG_BADGE_KANTO_5_GET), "the SOULBADGE (Kanto badge 5) is set")
    expect(ka5Count(C.ITEM_TM06) == 1 and flag(C.FLAG_KANTO_STORY_GOT_TM06_FROM_KOGA), "TM06 is given once")
    expect(flag(kayden), "FireRed's gym trainers are marked beaten (Kayden)")
    face(KEY.UP); interact()
    shot("ka5_koga_after")
    expect(dismiss(100) > 0 and ka5Count(C.ITEM_TM06) == 1 and not ktrInBattle(), "a second talk is only his post-battle lines")
    -- the gym guide and statue now use the badge
    expect(hascontrol(), "player has control")
end)
