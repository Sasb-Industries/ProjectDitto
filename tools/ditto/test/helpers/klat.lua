-- Helpers for the Lati news and sightings (tests/klat_*.lua). Lean on kmyt.lua and kanto_events.lua.

-- A game at the start of the Hoenn return. `female` makes May's house the player's, as the truck would.
function klatReady(female, returned)
    kmytReady()
    setflag(C.FLAG_SYS_TV_HOME)
    -- as long after the move: boxes unpacked, the rival's family at home next door
    setvar(C.VAR_LITTLEROOT_INTRO_STATE, 7)
    setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_1)
    setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_PLAYERS_HOUSE_VIGOROTH_2)
    setflag(female and C.FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_MOM or C.FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_MOM)
    setflag(female and C.FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_SIBLING or C.FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_SIBLING)
    if female then
        emu:write8(emu:read32(sym("gSaveBlock2Ptr")) + 8, 1)
        setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM)
        clearflag(C.FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM)
    else
        setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MOM)
        clearflag(C.FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_MOM)
    end
    setflag(C.FLAG_HIDE_PLAYERS_HOUSE_DAD)
    setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_BRENDAN)
    setflag(C.FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_MAY)
    if returned then setflag(C.FLAG_DITTO_RETURNED_TO_HOENN) end
end

-- Pages text with A until a message contains `what`; returns false if control comes back first.
function klatUntil(what, tag)
    local seen = {}
    for _ = 1, 400 do
        wait(20)
        local t = keMessage()
        if t ~= seen[#seen] then seen[#seen + 1] = t end
        if t:find(what, 1, true) then if tag then wait(120); shot(tag) end return true, seen end
        hold(KEY.A, 4)
    end
    return false, seen
end

-- At the colour question: picks red (0) or blue (1) and reads on until the player has control.
function klatPick(blue, tag)
    wait(150); hold(KEY.A, 4); wait(200) -- on to the second page of the question
    hold(KEY.A, 4); wait(60)             -- the menu
    if tag then shot(tag) end
    if blue then press(KEY.DOWN, 1, 15) end
    press(KEY.A, 1, 60)
    klatFinish()
end

function klatFinish()
    for _ = 1, 200 do
        wait(20)
        if hascontrol() then wait(30); if hascontrol() then return end end
        hold(KEY.B, 4)
    end
    error("the scene never ended; " .. where())
end

-- TRUE if the player keeps control for a while (no scene starts).
function klatQuiet()
    for _ = 1, 20 do wait(20); if not hascontrol() then return false end end
    return true
end

function klatRoamerIs(species)
    local r = kmytRoamer()
    expect(r.active and r.species == species, "the chosen Lati roams (" .. r.species .. ")")
    expect(r.level == 80, "at level 80 (" .. r.level .. ")")
    expect(flag(C.FLAG_LATIOS_OR_LATIAS_ROAMING), "news marked as seen")
end
