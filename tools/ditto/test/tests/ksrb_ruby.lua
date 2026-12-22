-- Celio's errand, the RUBY half: shut until INDIGO; asked, the Ruby Path opens, the Mt. Ember Rockets are
-- overheard and beaten, the RUBY is taken and handed over (a NO first), and the ferry then goes to Islands 4-7.
local function celio()
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 11, 8)
    expect(talkto(15, 6), "reached Celio")
end

test(function()
    ksstStart(7)
    setvar(C.VAR_KANTO_SEVII, 10)
    setflag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE)
    giveitem(C.ITEM_TRI_PASS)

    celio()
    ksstRun("ksrb_before_indigo", 2)
    expect(not flag(C.FLAG_DITTO_RUBY_ASKED), "nothing asked before INDIGO")
    warp(C.MAP_MT_EMBER_EXTERIOR, 41, 41)
    wait(60)
    shot("ksrb_ember_shut")
    face(KEY.UP); interact(); ksstRun("ksrb_grunt_early", 2)
    warp(C.MAP_MT_EMBER_EXTERIOR, 38, 45)
    step(KEY.UP); step(KEY.UP); wait(60)
    expect(hascontrol() and not flag(C.FLAG_DITTO_MT_EMBER_PASSWORD), "no eavesdropping before he asks")

    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    -- INDIGO alone: the ferry still has only Islands 1-3 (THREE is the third entry, then EXIT)
    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    face(KEY.DOWN); hold(KEY.A, 4); wait(240)
    shot("ksrb_ferry_before")
    press(KEY.B, 1, 60); dismiss()

    celio()
    ksstRun("ksrb_asks", 2)
    expect(flag(C.FLAG_DITTO_RUBY_ASKED), "Celio asked for the gemstone")

    warp(C.MAP_MT_EMBER_EXTERIOR, 38, 45)
    step(KEY.UP); step(KEY.UP)
    ksstRun("ksrb_password", 2)
    expect(flag(C.FLAG_DITTO_MT_EMBER_PASSWORD), "overheard the Rockets")

    -- both grunts, standing under them at (41,40) and (42,40)
    warp(C.MAP_MT_EMBER_EXTERIOR, 41, 41)
    face(KEY.UP); interact()
    ksstRun("ksrb_grunt1", 4, 400)
    warp(C.MAP_MT_EMBER_EXTERIOR, 42, 41)
    face(KEY.UP); interact()
    ksstRun("ksrb_grunt2", 4, 400)
    expect(objat(41, 40) == nil and objat(42, 40) == nil, "both Rockets left")
    expect(flag(C.FLAG_KANTO_HIDE_MT_EMBER_EXTERIOR_ROCKETS), "for good")
    shot("ksrb_ember_open")

    -- in through the cave mouth
    warp(C.MAP_MT_EMBER_EXTERIOR, 42, 40)
    pushwarp(KEY.UP, 90); wait(90)
    expect(at(C.MAP_MT_EMBER_RUBY_PATH_1F), "into the Ruby Path (" .. where() .. ")")
    shot("ksrb_rubypath_1f")

    -- the braille on the way, and the RUBY (the floors between are reached by check_kanto_gates.py)
    warp(C.MAP_MT_EMBER_RUBY_PATH_B4F, 4, 8)
    face(KEY.UP); interact(); wait(60)
    shot("ksrb_braille_abc")
    press(KEY.A, 1, 30); dismiss()
    warp(C.MAP_MT_EMBER_RUBY_PATH_B5F, 7, 8)
    face(KEY.UP); interact()
    ksstRun("ksrb_ruby", 2)
    expect(ksstKey(C.ITEM_RUBY) == 1 and flag(C.FLAG_KANTO_HIDE_RUBY), "got the RUBY")
    expect(objat(7, 7) == nil, "it is gone")

    -- handed over, saying NO to the favour first
    celio()
    local n = 0
    repeat
        hold(KEY.A, 4); wait(60); n = n + 1
    until menuopen() or n > 30
    expect(menuopen(), "asked for the favour")
    shot("ksrb_favour")
    press(KEY.B, 1, 90)
    ksstRun("ksrb_pass", 3)
    expect(flag(C.FLAG_DITTO_SEVII_4567_OPEN), "Islands 4-7 open")
    expect(ksstKey(C.ITEM_RUBY) == 0 and ksstKey(C.ITEM_TRI_PASS) == 0 and ksstKey(C.ITEM_RAINBOW_PASS) == 1,
        "RUBY and TRI-PASS gone, RAINBOW PASS got")
    shot("ksrb_machine_ruby")

    warp(C.MAP_ONE_ISLAND_HARBOR, 8, 5)
    face(KEY.DOWN); hold(KEY.A, 4); wait(240)
    shot("ksrb_ferry_after")
    for _ = 1, 4 do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
    hold(KEY.A, 4); wait(60)
    ksstRun("ksrb_sail", 100)
    expect(at(C.MAP_FOUR_ISLAND_HARBOR), "sailed to Four Island (" .. where() .. ")")
end)
