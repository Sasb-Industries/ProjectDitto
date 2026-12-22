-- Goldenrod's NPC swap for the Rocket takeover reads FLAG_JOHTO_STORY_ROCKET_TAKEOVER and
-- FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED (areas 6 and 7 set them; this test sets them by hand).
-- Normal: civilians and the Rocket scout, no other Rockets. Takeover: civilians gone, six Rockets.
-- After the tower is cleared: civilians back, no Rockets, no scout.
test(function()
    ja3Ready()
    -- Objects only exist near the camera, so look from two spots: (28,22) sees Rockets 1 and 4 and a civilian
    -- (the youngster at (30,17)); (6,17) sees the scout (4,16), Rocket 2 (8,15) and the pokefan (7,18).
    local function census()
        local rockets, civ, scout = 0, 0, 0
        warp(C.MAP_GOLDENROD_CITY, 28, 22); wait(40)
        if keObjectAt(28, 20) then rockets = rockets + 1 end
        if keObjectAt(29, 20) then rockets = rockets + 1 end
        if keObjectAt(30, 17) then civ = civ + 1 end
        warp(C.MAP_GOLDENROD_CITY, 6, 17); wait(40)
        if keObjectAt(8, 15) then rockets = rockets + 1 end
        if keObjectAt(7, 18) then civ = civ + 1 end
        if keObjectAt(4, 16) then scout = scout + 1 end
        return civ, rockets, scout
    end
    local function visit()
        warp(C.MAP_ROUTE_35_GOLDENROD_GATE, 4, 4); wait(30)
        warp(C.MAP_GOLDENROD_CITY, 20, 20); wait(60)
    end
    visit(); shot("ja3_swap_normal")
    local civ, rk, sc = census()
    expect(civ >= 1 and rk == 0 and sc == 1, "normal: civilians stand about, the Rocket scout, no other Rockets (" .. civ .. "," .. rk .. "," .. sc .. ")")
    setflag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER)
    visit(); shot("ja3_swap_takeover")
    civ, rk, sc = census()
    expect(rk == 3 and sc == 1, "takeover: Rockets stand where Crystal puts them, and the scout stays (" .. civ .. "," .. rk .. "," .. sc .. ")")
    expect(flag(C.FLAG_JOHTO_HIDE_GOLDENROD_CITY_CIVILIANS) and not flag(C.FLAG_JOHTO_HIDE_RADIO_TOWER_ROCKET_TAKEOVER), "the Radio Tower's shared hide flags follow")
    expect(civ == 0, "takeover: the civilians are gone (" .. civ .. " people left)")
    setflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED)
    clearflag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER)
    visit(); shot("ja3_swap_cleared")
    civ, rk, sc = census()
    expect(civ >= 1 and rk == 0 and sc == 0, "cleared: civilians back, no Rockets, no scout (" .. civ .. "," .. rk .. "," .. sc .. ")")
    -- an unfinished takeover is still on while the tower is not cleared
    clearflag(C.FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED); setflag(C.FLAG_JOHTO_STORY_ROCKET_TAKEOVER)
    visit()
    civ, rk, sc = census()
    expect(rk == 3, "takeover again: Rockets (" .. rk .. ")")
    -- a Rocket talks
    local r = keFindGfx(keGfx("KANTO_ROCKET_M"))
    wait(10)
end)
