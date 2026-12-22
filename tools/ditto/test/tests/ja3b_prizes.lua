-- Entered from the Route 35 gate through to judging; 2nd, 3rd place and a 1st prize held over for a full PACK.
test(function()
    ja3bReady()
    -- 2nd place, entered from the south gate
    warp(C.MAP_ROUTE_35_NATIONAL_PARK_GATE, 2, 4); wait(60); face(KEY.UP)
    expect(talkto(2, 1), "Route 35 officer")
    expect(ja3bPress(function() return at(C.MAP_NATIONAL_PARK_BUG_CONTEST) end, 50), "in the park from the south")
    wait(120); ja3bPress(hascontrol, 5)
    ja3bCatchOne()
    ja3bContestants({3}); setvar(C.VAR_JOHTO_BUG_CONTEST_SCORE, 340)
    ja3bRetire("ja3b_p2")
    expect(keBagCount(C.ITEM_EVERSTONE) == 1 and keBagCount(C.ITEM_SUN_STONE) == 0, "2nd: EVERSTONE")
    expect(var(C.VAR_JOHTO_BUG_CONTEST_PHASE) == 0 and ja3bPartyCount() == 3, "cleared, catch delivered")

    -- 3rd place
    kclkAdvance(24)
    ja3bEnter()
    ja3bCatchOne()
    ja3bContestants({3, 4}); setvar(C.VAR_JOHTO_BUG_CONTEST_SCORE, 315)
    ja3bRetire("ja3b_p3")
    expect(keBagCount(C.ITEM_SITRUS_BERRY) == 1, "3rd: SITRUS BERRY")

    -- 1st with a full PACK and room in the PC: sent there
    kclkAdvance(24)
    ja3bEnter()
    ja3bCatchOne()
    ja3bContestants({}); ja3bFillItems()
    ja3bRetire("ja3b_topc")
    expect(kbagPCCount(C.ITEM_SUN_STONE) == 1 and not flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN), "SUN STONE sent to the PC")

    -- 1st with a full PACK and a full PC: held, then handed over by the officer the same day
    kclkAdvance(24)
    ja3bEnter()
    ja3bCatchOne()
    ja3bContestants({}); ja3bFillItems(); kbagFillPC(C.ITEM_ETHER)
    local seen = ja3bRetire("ja3b_held")
    expect(keBagCount(C.ITEM_SUN_STONE) == 0 and flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN), "SUN STONE held")
    expect(seen:find("full", 1, true) ~= nil, "told the PACK is full")
    warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60)
    ja3bOffer("come see me", "ja3b_held_nothing") -- still full
    expect(flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN), "still held")
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write16(sb1 + 0x560, 0); emu:write16(sb1 + 0x562, emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC) & 0xFFFF)
    warp(C.MAP_ROUTE_36_NATIONAL_PARK_GATE, 1, 4); wait(60); face(KEY.UP)
    talkto(0, 3); ja3bPress(hascontrol, 30)
    expect(keBagCount(C.ITEM_SUN_STONE) == 1 and not flag(C.FLAG_JOHTO_STORY_BUG_CONTEST_PRIZE_SUN), "handed over")
end)
