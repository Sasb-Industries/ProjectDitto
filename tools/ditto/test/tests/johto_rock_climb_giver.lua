-- The Dragon's Den elder gives HM10 Rock Climb after Blackthorn's badge, once. The shrine is
-- reached for real: Dragon's Den 1F, B1F, surf to the whirlpool at (10,20), clear it with
-- HM09, surf round to the south shore of the shrine island and in at its door (19,29).
test(function()
    newgame()
    repel() -- Johto's wild Pokemon are imported: no random battles on the walk
    kjtBeatAll() -- Johto's trainers are real now: this walk is not about them
    givemon(C.SPECIES_LAPRAS, 100) -- a strong lead, so the repel holds against Johto's wild levels
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_SURF)
    giveitem(C.ITEM_HM03) -- a field move needs its HM in the bag
    setflag(C.FLAG_BADGE05_GET)
    setflag(C.FLAG_BADGE_JOHTO_7_GET)
    giveitem(C.ITEM_HM09)

    warp(C.MAP_DRAGONS_DEN_1F, 5, 14)
    step(KEY.DOWN) -- onto the exit arrow at (5,15)
    local ok = pushuntilmap(KEY.DOWN, 120) and waitmap(C.MAP_DRAGONS_DEN_B1F, 200)
    wait(100)
    expect(ok, "1F (5,15) leads down to B1F (" .. where() .. ")")
    expect(go(20, 9), "walked down from the ladder to the water's edge (" .. where() .. ")")
    expect(startsurf(KEY.DOWN), "surfing in Dragon's Den (" .. where() .. ")")
    expect(not go(13, 30), "the shrine's shore cannot be reached before the whirlpool is cleared")
    expect(go(10, 19), "surfed to the whirlpool (" .. where() .. ")")
    face(KEY.DOWN)
    local POOL, SEA = metatile(10, 20), 0x12B -- the whirlpool's own number changes with the retiling tool
    expect(POOL >= 640, "the whirlpool is at (10,20) (metatile " .. POOL .. ")")
    interact()
    for _ = 1, 10 do
        if metatile(10, 20) ~= POOL then break end
        hold(KEY.A, 4); wait(50)
    end
    wait(60); dismiss()
    expect(metatile(10, 20) == SEA, "Whirlpool clears it to plain water (metatile " .. metatile(10, 20) .. ")")
    expect(go(13, 30), "surfed to the shrine island (" .. where() .. ")")
    step(KEY.RIGHT)
    expect(not surfing() and at(C.MAP_DRAGONS_DEN_B1F, 14, 30), "landed on the island (" .. where() .. ")")
    expect(go(19, 30), "walked to the shrine door (" .. where() .. ")")
    ok = pushuntilmap(KEY.UP, 120) and waitmap(C.MAP_DRAGON_SHRINE, 200)
    wait(100)
    shot("johto_shrine_inside")
    expect(ok, "the door at (19,29) leads into the shrine (" .. where() .. ")")
    if not ok then warp(C.MAP_DRAGON_SHRINE, 4, 8) end

    step(KEY.UP)
    expect(go(5, 2), "walked up to the elder (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("johto_shrine_refuse")
    dismiss()
    expect(not flag(C.FLAG_DITTO_RECEIVED_HM10), "without the eighth Johto badge the elder refuses")

    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    interact()
    shot("johto_shrine_give")
    local n1 = dismiss()
    expect(flag(C.FLAG_DITTO_RECEIVED_HM10), "with it he gives HM10")
    interact()
    local n2 = dismiss()
    shot("johto_shrine_again")
    expect(n2 > 0 and n2 < n1, "a second talk only explains it (" .. n1 .. " then " .. n2 .. " presses)")

    -- And back out to the den.
    go(4, 9)
    ok = pushuntilmap(KEY.DOWN, 120) and waitmap(C.MAP_DRAGONS_DEN_B1F, 200)
    wait(100)
    expect(ok and at(C.MAP_DRAGONS_DEN_B1F, 19, 30) and incontrol(), "leaving puts the player outside the door (" .. where() .. ")")
end)
