-- Goldenrod Game Corner: the talkers, CARD FLIP's line and the move tutor's place inside.
test(function()
    ja3Ready()
    warp(C.MAP_GOLDENROD_GAME_CORNER, 3, 12); wait(40)
    expect(keObjectAt(17, 10) == nil, "no tutor inside before Indigo")
    for _, t in ipairs({{8, 7, "lucky", "pays"}, {11, 10, "challenge", "slot"}, {14, 8, "gamble", "gamble"},
                        {5, 10, "blizzard", "BLIZZARD"}}) do
        expect(talkto(t[1], t[2]), "talked to " .. t[3])
        wait(100)
        expect(keMessage():find(t[4]) ~= nil, t[3] .. " says their line: " .. ja3Text())
        shot("klft_corner_" .. t[3])
        advance(30)
    end
    local lost = false
    for x = 1, 3 do for y = 8, 10 do
        if keObjectAt(x, y) and not lost then
            talkto(x, y); wait(100)
            if keMessage():find("COIN") then lost = true; shot("klft_corner_lost") end
            advance(30)
        end
    end end
    expect(lost, "the wanderer says he threw out his COIN CASE")
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    giveitem(C.ITEM_COIN_CASE, 1)
    kclkSet(1, 12)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 3, 12); wait(40)
    go(15, 12); wait(30)
    expect(keObjectAt(17, 10) ~= nil, "Monday: the tutor is inside")
    expect(talkto(17, 10), "talked to the tutor"); wait(100)
    expect(keMessage():find("Wahahah") ~= nil, "his line"); advance(30)
    kclkSet(3, 12)
    warp(C.MAP_GOLDENROD_GAME_CORNER, 3, 12); wait(40)
    go(15, 12); wait(30)
    expect(keObjectAt(17, 10) == nil, "Wednesday: he is outside")
    local at_ = false
    for y = 6, 11 do
        if not at_ and (go(12, y, {replans = 4}) or go(14, y, {replans = 4})) then
            local x = pos()
            face(x < 13 and KEY.RIGHT or KEY.LEFT); at_ = true
        end
    end
    expect(at_, "beside the card flip table")
    interact(); wait(60)
    shot("klft_corner_cardflip")
    expect(keMessage():find("out of") ~= nil, "card flip: " .. ja3Text())
    advance(20)
end)
