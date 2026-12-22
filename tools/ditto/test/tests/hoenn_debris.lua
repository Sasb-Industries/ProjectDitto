-- The Route 118 storm debris against every field move but Dig: Strength cannot push it,
-- Rock Smash and Cut do nothing to it. Then Dig from the party menu at the soft-ground
-- spot tunnels to Route 119.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM06)
    givemon(C.SPECIES_TROPIUS, 50, C.MOVE_CUT, C.MOVE_FLY, C.MOVE_STRENGTH, C.MOVE_FLASH)
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_ROCK_SMASH, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE)
    givemon(C.SPECIES_RHYDON, 50, C.MOVE_DIG)
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE05_GET, C.FLAG_BADGE_KANTO_5_GET}) do setflag(f) end

    local function debrisInPlace(what)
        for _, x in ipairs({57, 58, 59}) do
            expect(objat(x, 1) == hconst("constants/event_objects.h", "OBJ_EVENT_GFX_PUSHABLE_BOULDER"), what .. ": debris still at (" .. x .. ",1)")
        end
    end

    -- Strength from the party menu, then push at each column.
    warp(C.MAP_ROUTE118, 58, 2)
    face(KEY.UP)
    partymove(0, 2) -- Tropius: CUT, FLY, STRENGTH
    shot("hoenn_debris_01_strength")
    leavemenus()
    expect(flag(C.FLAG_SYS_USE_STRENGTH), "Strength is in use")
    for _, x in ipairs({58, 57, 59}) do
        go(x, 2)
        walk(KEY.UP, 3)
        local px, py = pos()
        expect(at(C.MAP_ROUTE118, x, 2), "pushing north at column " .. x .. " does not get through (" .. where() .. ")")
    end
    shot("hoenn_debris_02_after_pushing")
    debrisInPlace("after Strength")

    -- Rock Smash and Cut from the party menu, facing the debris.
    go(58, 2); face(KEY.UP)
    partymove(1, 0) -- Gyarados: ROCK SMASH
    shot("hoenn_debris_03_rock_smash")
    expect(leavemenus(), "Rock Smash returns control")
    debrisInPlace("after Rock Smash")
    partymove(0, 0) -- Tropius: CUT
    shot("hoenn_debris_04_cut")
    expect(leavemenus(), "Cut returns control")
    debrisInPlace("after Cut")
    expect(at(C.MAP_ROUTE118, 58, 2) and not flag(C.FLAG_DITTO_EAST_HOENN_OPEN), "the path is still shut (" .. where() .. ")")

    -- Dig from the party menu away from the spot, outdoors: it cannot be used.
    partymove(2, 0) -- Rhydon: DIG
    shot("hoenn_debris_05_dig_off_spot")
    expect(leavemenus() and at(C.MAP_ROUTE118, 58, 2), "Dig off the spot does nothing outdoors (" .. where() .. ")")

    -- On the spot (58,3) with HM11 and Kanto's eighth badge, Dig tunnels through.
    giveitem(C.ITEM_HM11)
    setflag(C.FLAG_BADGE_KANTO_8_GET)
    go(58, 3)
    partymove(2, 0)
    for _ = 1, 400 do if at(C.MAP_ROUTE119) then break end wait(1) end
    wait(120); dismiss()
    shot("hoenn_debris_06_dug_through")
    expect(at(C.MAP_ROUTE119, 18, 136), "Dig from the party menu on the spot comes up on Route 119 (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_EAST_HOENN_OPEN), "and opens eastern Hoenn")
    expect(control(), "with the player in control")
end)
