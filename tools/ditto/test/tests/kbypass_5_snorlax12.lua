-- BYPASS 5, CLOSED 2026-12-20: on Route 12 the sleeping Snorlax at (14,70) blocks the pier,
-- and Surf used to take the player round it. Now row y = 88 (the narrowest line south of it:
-- pier x = 8, 9 and water x = 20, 21) is closed by two fishermen and two boats with nets,
-- all hidden by FLAG_KANTO_HIDE_ROUTE_12_SNORLAX (set when the Snorlax is woken or gone).
-- (The Snorlax itself is tested in ka5_snorlax.) With Surf from the north the player reaches
-- the line and no further (it still reaches the pier just below the Snorlax); with the flag set
-- the line is gone.
test(function()
    kbStart()
    warp(C.MAP_ROUTE12, 14, 66)
    local sn = keObjectAt(14, 70)
    expect(sn ~= nil and sn.gid == keGfx("KANTO_SNORLAX"), "the Snorlax sleeps at (14,70)")
    walk(KEY.DOWN, 12)
    local x, y = pos()
    expect(y == 69 and not surfing(), "walking straight down the pier stops in front of it at (14,69) (" .. where() .. ")")
    shot("kbypass_5_snorlax_blocked")
    expect(kbGo(14, 66), "back at the pier's north part (" .. where() .. ")")
    -- Surf still takes the player round the Snorlax itself, to the pier below it...
    expect(kbGo(14, 73, {replans = 40}), "surfed round the Snorlax to the pier below it (" .. where() .. ")")
    shot("kbypass_5_south_of_snorlax")
    -- ...but not on past the net line at y = 88
    expect(not kbGo(9, 89, {replans = 40, quiet = true}), "no way on to row 89 and the south (" .. where() .. ")")

    -- the net line, from the south side (the pier near the fishing house)
    warp(C.MAP_ROUTE12, 9, 92)
    for _, t in ipairs({{8, 88, "KANTO_FISHER"}, {9, 88, "KANTO_FISHER"}}) do
        local o = keObjectAt(t[1], t[2])
        expect(o ~= nil and o.gid == keGfx(t[3]), "a fisherman stands at (" .. t[1] .. ",88)")
    end
    walk(KEY.UP, 6)
    x, y = pos()
    expect(x == 9 and y == 89, "the fisherman stops the player on the pier at (9,89) (" .. x .. "," .. y .. ")")
    face(KEY.UP); interact()
    local msg = keMessage()
    expect(msg:find("pier") and msg:find("nets"), "his line mentions the closed pier and the nets: " .. msg)
    wait(200); shot("kbypass_5_fisherman")
    press(KEY.A, 1, 10); wait(200); shot("kbypass_5_fisherman_2")
    dismiss()
    expect(kbGo(20, 89), "surfed to (20,89) (" .. where() .. ")")
    face(KEY.UP); step(KEY.UP); step(KEY.UP)
    x, y = pos()
    expect(y == 89, "the boat stops the player at (20,89) (" .. x .. "," .. y .. ")")
    interact()
    expect(keMessage():find("nets"), "the boat's sign mentions nets")
    expect(objat(20, 88) ~= nil and objat(21, 88) ~= nil, "boats at (20,88) and (21,88)")
    wait(200); shot("kbypass_5_net_boat")
    dismiss()

    -- the Snorlax gone: the line is gone and the pier is open
    setflag(C.FLAG_KANTO_HIDE_ROUTE_12_SNORLAX)
    warp(C.MAP_ROUTE12, 9, 92)
    expect(keObjectAt(8, 88) == nil and keObjectAt(9, 88) == nil, "the fishermen are gone")
    expect(kbGo(9, 84), "walked up the pier through row 88 (" .. where() .. ")")
    expect(kbGo(20, 89), "surfed to (20,89) (" .. where() .. ")")
    expect(kbGo(20, 86), "and on north past (20,88): the boats are gone (" .. where() .. ")")
    shot("kbypass_5_open")
end)
