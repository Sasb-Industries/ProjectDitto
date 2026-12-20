-- The ROUTE TESTER in Littleroot Town (10,17), a development aid: test Pokemon, then a
-- jump to the end of each leg with that leg's badges.

-- Answers the open (or next) yes/no question: A for YES, B for NO.
local function answer(yes)
    local ok = untilmenu()
    if not ok then shot("hoenn_tester_debug") end
    expect(ok, "a yes/no question opens")
    hold(yes and KEY.A or KEY.B, 4); wait(30)
end

local function talkToTester()
    warp(C.MAP_LITTLEROOT_TOWN, 10, 16)
    face(KEY.DOWN); interact()
end

local legs = {
    {map = C.MAP_DEWFORD_TOWN, x = 2, y = 12, name = "Dewford",
     flags = {C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}},
    {map = C.MAP_VIRIDIAN_CITY, x = 26, y = 28, name = "Viridian",
     flags = {C.FLAG_BADGE_KANTO_1_GET, C.FLAG_BADGE_KANTO_7_GET, C.FLAG_DITTO_SEA_LINK_VISITED}},
    {map = C.MAP_BLACKTHORN_CITY, x = 18, y = 13, name = "Blackthorn",
     flags = {C.FLAG_BADGE_JOHTO_1_GET, C.FLAG_BADGE_JOHTO_8_GET, C.FLAG_DITTO_JOHTO_GATE_OPEN, C.FLAG_DITTO_RECEIVED_HM10}},
    {map = C.MAP_MAUVILLE_CITY, x = 22, y = 7, name = "Mauville",
     flags = {C.FLAG_BADGE_KANTO_8_GET, C.FLAG_DITTO_INDIGO_CLEARED, C.FLAG_DITTO_RECEIVED_HM11}},
}

test(function()
    newgame()

    -- No Pokemon: the tester only says to come back.
    talkToTester()
    expect(inscript("LittlerootTown_EventScript_TesterNoMon"), "with no Pokemon the tester sends the player away")
    dismiss()

    -- One Pokemon: he offers the test Pokemon first.
    givemon(C.SPECIES_ZIGZAGOON, 5)
    talkToTester()
    answer(true)
    shot("hoenn_tester_01_gave_mons")
    expect(emu:read8(SYM.gPlayerPartyCount) == 4, "YES gives three test Pokemon (party of " .. emu:read8(SYM.gPlayerPartyCount) .. ")")

    for i, leg in ipairs(legs) do
        if i > 1 then talkToTester() end
        for _ = 1, i - 1 do answer(false) end
        answer(true)
        local m = map()
        advance()
        for _ = 1, 300 do if at(leg.map) then break end wait(1) end
        wait(60)
        shot(string.format("hoenn_tester_%02d_leg%d_%s", i + 1, i, leg.name))
        expect(at(leg.map, leg.x, leg.y), "leg " .. i .. " lands in " .. leg.name .. " at (" .. leg.x .. "," .. leg.y .. ") (" .. where() .. ")")
        expect(control(), "with the player in control")
        local _, coll = tile(leg.x, leg.y)
        expect(coll == 0, "on a walkable tile")
        local moved = step(KEY.DOWN) or step(KEY.UP) or step(KEY.LEFT) or step(KEY.RIGHT)
        expect(moved, "and able to walk away (" .. where() .. ")")
        for _, f in ipairs(leg.flags) do
            expect(flag(f), "leg " .. i .. " sets flag " .. f)
        end
    end

    -- Answering NO to everything closes the tester without moving.
    talkToTester()
    for _ = 1, 4 do answer(false) end
    dismiss()
    expect(at(C.MAP_LITTLEROOT_TOWN, 10, 16) and control(), "NO to every leg keeps the player in Littleroot (" .. where() .. ")")
end)
