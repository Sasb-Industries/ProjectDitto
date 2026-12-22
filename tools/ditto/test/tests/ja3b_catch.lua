-- Enter the contest, catch two Pokemon, swap, retire: the judging, the prize, the catch and the party.
test(function()
    ja3bReady()
    ja3bEnter("ja3b_enter")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 1, "the contest is running")
    expect(ja3bBalls() == 20, "20 PARK BALLS, got " .. ja3bBalls())
    expect(ja3bPartyCount() == 2, "the party is whole in the park")
    shot("ja3b_park")

    -- the start menu has no SAVE
    hold(KEY.START, 4); wait(60); shot("ja3b_startmenu"); hold(KEY.B, 4); wait(60)

    expect(ja3bGrass(), "a wild battle in the grass")
    expect(kitmWaitBattleMenu(), "battle menu")
    expect(ja3bPartyCount() == 1, "only the entrant is in the battle")
    shot("ja3b_battle")
    -- POKEMON: only one to see
    press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(120); shot("ja3b_battle_party"); hold(KEY.B, 4); wait(120)
    press(KEY.UP, 1, 20)
    expect(ja3bThrow("ja3b_throw"), "caught")
    ja3bPress(hascontrol, 20, "ja3b_after1")
    expect(flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON), "first catch kept")
    expect(ja3bPartyCount() == 2, "the party is back, " .. ja3bPartyCount())
    expect(ja3bBalls() < 20, "a ball was used")
    local first = var(C.VAR_JOHTO_BUG_CONTEST_SCORE)
    log("first score " .. first)
    expect(first > 150 and first < 460, "score on Crystal's scale: " .. first) -- a weak Weedle is about 170

    expect(ja3bGrass(), "a second wild battle")
    expect(kitmWaitBattleMenu(), "battle menu 2")
    expect(ja3bThrow(), "caught again")
    wait(240); shot("ja3b_swap_ask")
    ja3bPress(hascontrol, 20, "ja3b_after2")
    expect(flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON), "still one kept")
    expect(ja3bPartyCount() == 2, "party whole again")

    -- RETIRE is the first START entry
    hold(KEY.START, 4); wait(60); hold(KEY.A, 4); wait(90); shot("ja3b_retire")
    local bag = keBagCount(C.ITEM_SUN_STONE) + keBagCount(C.ITEM_EVERSTONE) + keBagCount(C.ITEM_SITRUS_BERRY) + keBagCount(C.ITEM_ORAN_BERRY)
    ja3bPress(function() return at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE) and hascontrol() end, 70, "ja3b_judge")
    expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE), "at the Route 36 gate (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0, "contest over")
    expect(ja3bBalls() == 0, "PARK BALLS taken back")
    local after = keBagCount(C.ITEM_SUN_STONE) + keBagCount(C.ITEM_EVERSTONE) + keBagCount(C.ITEM_SITRUS_BERRY) + keBagCount(C.ITEM_ORAN_BERRY)
    expect(after == bag + 1, "one prize")
    expect(ja3bPartyCount() == 3, "the catch joined the party, " .. ja3bPartyCount())
    expect(flag(C.FLAG_DITTO_BUG_CONTEST_DONE_TODAY), "done for today")
    expect(not flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_HAS_MON), "nothing left kept")
    shot("ja3b_done")

    -- again today: refused
    face(KEY.UP); talkto(0, 3); wait(60); shot("ja3b_again")
    expect(ja3bText():find("over", 1, true) ~= nil, "contest is over text: " .. ja3bText())
    ja3bPress(hascontrol, 6)
    expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE), "not sent into the park")
    -- next day it opens again
    kclkAdvance(24) -- past midnight: the daily flags clear
    warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60)
    face(KEY.UP); talkto(0, 3); wait(60)
    expect(ja3bText():find("Tuesday", 1, true) ~= nil, "asks again, naming the day: " .. ja3bText())
end)
