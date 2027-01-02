-- The Route 35 gate, leaving early (no, then yes), time running out, Fly refused, party order in the
-- contest, and no contest rules outside a contest.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET, C.FLAG_BADGE06_GET}) do setflag(f) end
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_SWIFT)
    givemon(C.SPECIES_PIDGEOT, 60, C.MOVE_FLY)
    kclkSet(1, 12)

    -- the Route 35 gate officer
    warp(C.MAP_ROUTE_35_NATIONAL_PARK_GATE, 2, 4); wait(60); shot("ja3b_gate35")
    face(KEY.UP)
    expect(talkto(2, 1), "talked to the Route 35 officer")
    expect(ja3bPress(function() return at(C.MAP_NATIONAL_PARK_BUG_CONTEST) end, 50), "in the park (" .. where() .. ")")
    wait(120); ja3bPress(hascontrol, 5)
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 1, "running")
    shot("ja3b_arrive35")
    warp(C.MAP_NATIONAL_PARK_BUG_CONTEST, 17, 36); wait(60)

    -- Fly is refused
    local function partyMenu() -- START, POKeMON (third entry), the second mon's menu
        emu:write8(sym("sStartMenuCursorPos"), 0)
        hold(KEY.START, 4); wait(50); press(KEY.DOWN, 2, 12); hold(KEY.A, 4); wait(90)
        press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(60)
    end
    partyMenu(); press(KEY.DOWN, 1, 20); shot("ja3b_fly_menu")
    hold(KEY.A, 4); wait(90); shot("ja3b_fly_refused")
    for _ = 1, 8 do hold(KEY.B, 4); wait(60) end
    shot("ja3b_afterfly"); log("afterfly " .. where())
    expect(at(C.MAP_NATIONAL_PARK_BUG_CONTEST) and hascontrol(), "still in the park")

    -- put PIDGEOT first: MEWTWO is still the one that competes
    partyMenu(); press(KEY.DOWN, 2, 20); hold(KEY.A, 4); wait(60) -- SWITCH
    press(KEY.LEFT, 1, 20); hold(KEY.A, 4); wait(90); shot("ja3b_switched")
    for _ = 1, 8 do hold(KEY.B, 4); wait(60) end
    expect(hascontrol(), "back in the field")
    expect(ja3bGrass(), "battle")
    expect(kitmWaitBattleMenu(), "battle menu")
    expect(emu:read16(sym("gBattleMons")) == C.SPECIES_MEWTWO, "MEWTWO battles though it is second in the party")
    expect(ja3bPartyCount() == 1, "alone")
    press(KEY.DOWN, 1, 12); press(KEY.RIGHT, 1, 12); hold(KEY.A, 4) -- RUN
    for _ = 1, 12 do wait(40); if ja3bPartyCount() == 2 then break end; hold(KEY.B, 4) end
    wait(120)
    expect(ja3bPartyCount() == 2 and hascontrol(), "ran, party whole")

    -- leaving through the south gate: say no, go back
    warp(C.MAP_NATIONAL_PARK_BUG_CONTEST, 10, 46); wait(60)
    expect(pushwarp(KEY.DOWN), "into the gate")
    wait(90); shot("ja3b_early_ask")
    wait(150); hold(KEY.A, 4); wait(200); shot("ja3b_early_yesno")
    press(KEY.DOWN, 1, 20); hold(KEY.A, 4); wait(40)
    ja3bPress(function() return at(C.MAP_NATIONAL_PARK_BUG_CONTEST) end, 10)
    wait(120)
    expect(at(C.MAP_NATIONAL_PARK_BUG_CONTEST) and hascontrol(), "back in the park (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 1, "still running")

    -- time runs out
    setvar(C.VAR_JOHTO_BUG_CONTEST_STEPS, 3)
    warp(C.MAP_NATIONAL_PARK_BUG_CONTEST, 30, 18); wait(60)
    step(KEY.LEFT); step(KEY.LEFT); step(KEY.LEFT)
    wait(60); shot("ja3b_timeup")
    ja3bPress(function() return at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE) and hascontrol() end, 70)
    expect(at(C.MAP_ROUTE_36_NATIONAL_PARK_GATE), "judged at the Route 36 gate (" .. where() .. ")")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bBalls() == 0, "contest cleared")
    expect(keBagCount(C.ITEM_SITRUS_BERRY) == 1, "consolation SITRUS BERRY with no catch")
    expect(ja3bPartyCount() == 2, "party as before")

    -- outside a contest a wild battle has the whole party and the start menu has SAVE
    warp(C.MAP_NATIONAL_PARK, 30, 22); wait(60)
    hold(KEY.START, 4); wait(60); shot("ja3b_menu_outside"); hold(KEY.B, 4); wait(60)
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_CATERPIE, 20, 0)
    expect(kitmWaitBattleMenu(), "a normal battle")
    expect(ja3bPartyCount() == 2, "whole party in a normal battle")
end)

