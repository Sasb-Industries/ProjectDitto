-- BYPASS 7, CLOSED 2026-12-20: Vermilion Gym sits behind a cut tree (19,24) and a Surf inlet,
-- both open on arrival. A guard stands at (14,26), the only tile in front of the gym door, until
-- the S.S. Anne's captain has been helped (FLAG_KANTO_GOT_HM01). The test walks to the guard
-- before the captain, shows he stops the player and reads his line, then sets the flag and
-- walks into the gym.
test(function()
    kbStart()
    warp(C.MAP_VERMILION_CITY, 14, 28)
    wait(30)
    local g = keObjectAt(14, 26)
    expect(g ~= nil and g.gid == keGfx("KANTO_GYM_GUY"), "a guard stands at (14,26)")
    expect(kbGo(14, 27, {replans = 20}), "walked up to the guard (" .. where() .. ")")
    walk(KEY.UP, 3)
    local x, y = pos()
    expect(x == 14 and y == 27, "the guard stops the player at (14,27) (" .. x .. "," .. y .. ")")
    face(KEY.UP); interact()
    local msg = keMessage()
    expect(msg:find("GYM") and msg:find("SURGE") and msg:find("S.S. ANNE"), "his line mentions the gym, Lt. Surge and the ship: " .. msg)
    wait(200); shot("kbypass_7_guard")
    press(KEY.A, 1, 10); wait(200); shot("kbypass_7_guard_2")
    dismiss()
    -- the captain helped: he is gone and the door opens
    setflag(C.FLAG_KANTO_GOT_HM01)
    warp(C.MAP_VERMILION_CITY, 14, 28)
    wait(30)
    expect(keObjectAt(14, 26) == nil, "the guard is gone")
    expect(kbGo(14, 26, {replans = 20}), "walked to the door (" .. where() .. ")")
    expect(kbExit(14, 25, KEY.UP, C.MAP_VERMILION_CITY_GYM), "and into Vermilion Gym (" .. where() .. ")")
    shot("kbypass_7_gym")
end)
