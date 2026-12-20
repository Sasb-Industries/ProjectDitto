-- Vermilion Gym: the electric beam shuts off the leader until the two trash-can switches
-- are found (the second is next to the first; a wrong second can resets both), Tucker
-- spots the player, then Lt. Surge is a real battle that gives the badge, TM34 and
-- Oak's aide, and marks the gym's trainers beaten.
local function canXY(n) return 1 + 2 * ((n - 1) % 5), 10 + 2 * ((n - 1) // 5) end
-- press A on can n from the tile below it
local function pressCan(n)
    local x, y = canXY(n)
    expect(go(x, y + 1), "walked below can " .. n .. " (" .. where() .. ")")
    face(KEY.UP); interact()
    wait(30)
end
local function adjacent(a, b)
    local ax, ay = canXY(a); local bx, by = canXY(b)
    return math.abs(ax - bx) + math.abs(ay - by) == 2
end

test(function()
    ka3Start(true)
    ka3Beat("TRAINER_KANTO_ENGINEER_BAILY")
    ka3Beat("TRAINER_KANTO_SAILOR_DWAYNE")
    expect(enterdoor(C.MAP_VERMILION_CITY, 14, 25, C.MAP_VERMILION_CITY_GYM), "entered the gym (" .. where() .. ")")
    shot("ka3_gym_1_start")

    -- the switches are two neighbouring cans
    local s1, s2 = var(C.VAR_TEMP_0), var(C.VAR_TEMP_1)
    expect(s1 >= 1 and s1 <= 15 and s2 >= 1 and s2 <= 15 and adjacent(s1, s2), "the switches are neighbouring cans " .. s1 .. " and " .. s2)

    -- the beam blocks the way: nothing north of row 8 can be reached
    expect(not go(5, 5, {replans = 3}), "the beam keeps the player south of it (" .. where() .. ")")

    -- a can with no switch
    local wrong = 1
    while wrong == s1 or wrong == s2 or adjacent(wrong, s1) and false do wrong = wrong + 1 end
    pressCan(wrong)
    shot("ka3_gym_2_trash")
    expect(dismiss() > 0 and not flag(C.FLAG_KANTO_STORY_VERMILION_GYM_SWITCHES), "can " .. wrong .. ": only trash")

    -- the first switch opens half the beam; a wrong second can resets everything
    pressCan(s1)
    shot("ka3_gym_3_first_switch")
    expect(dismiss() > 0, "the first switch is found")
    local other = 1
    while other == s1 or other == s2 do other = other + 1 end
    pressCan(other)
    shot("ka3_gym_4_reset")
    expect(dismiss() > 0, "a wrong second can resets the locks")
    s1, s2 = var(C.VAR_TEMP_0), var(C.VAR_TEMP_1)
    expect(adjacent(s1, s2), "new switches " .. s1 .. " and " .. s2)

    -- both switches: the beam is off and the leader is reachable
    pressCan(s1); expect(dismiss() > 0, "first switch again")
    pressCan(s2)
    shot("ka3_gym_5_second_switch")
    expect(dismiss() > 0 and flag(C.FLAG_KANTO_STORY_VERMILION_GYM_SWITCHES), "the second switch opens the lock for good")
    wait(30)
    shot("ka3_gym_6_beam_off")

    -- Tucker (7,8) faces left and spots the player coming up column 5
    expect(not flag(ktrFlag(ktrId("TRAINER_KANTO_GENTLEMAN_TUCKER"))), "Tucker has not been beaten")
    expect(go(5, 9), "walked to the beam's gap (" .. where() .. ")")
    walk(KEY.UP, 1)
    wait(60)
    shot("ka3_gym_7_tucker")
    expect(ka3Fight(), "Tucker's battle was won")
    dismiss()
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_GENTLEMAN_TUCKER"))), "Tucker is beaten")

    -- leaving and coming back: the puzzle stays solved
    expect(go(5, 19) and pushwarp(KEY.DOWN) and at(C.MAP_VERMILION_CITY), "left the gym (" .. where() .. ")")
    expect(enterdoor(C.MAP_VERMILION_CITY, 14, 25, C.MAP_VERMILION_CITY_GYM), "and came back")
    expect(go(5, 3), "walked through the open beam to below the leader (" .. where() .. ")")
    shot("ka3_gym_8_before_surge")

    -- Lt. Surge
    local m0 = ktrMoney()
    expect(not flag(C.FLAG_BADGE_KANTO_3_GET) and not flag(C.FLAG_KANTO_STORY_GOT_TM34), "no badge or TM yet")
    face(KEY.UP); interact()
    shot("ka3_gym_9_surge_intro")
    expect(ka3Fight(), "Lt. Surge's battle was won")
    wait(60); shot("ka3_gym_10_after_battle")
    dismiss()
    expect(flag(C.FLAG_BADGE_KANTO_3_GET), "the THUNDERBADGE is given")
    expect(hmcount(C.ITEM_TM34) == 1, "and TM34 (" .. hmcount(C.ITEM_TM34) .. ")")
    expect(flag(C.FLAG_KANTO_STORY_GOT_TM34), "TM34's flag is set")
    expect(ktrMoney() > m0, "prize money was paid")
    expect(not flag(C.FLAG_KANTO_HIDE_VERMILION_CITY_OAKS_AIDE), "Oak's aide now stands in Vermilion")
    for _, t in ipairs({"ENGINEER_BAILY", "SAILOR_DWAYNE", "GENTLEMAN_TUCKER"}) do
        expect(flag(ktrFlag(ktrId("TRAINER_KANTO_" .. t))), t .. " counts as beaten")
    end
    interact()
    shot("ka3_gym_11_after")
    expect(dismiss() > 0 and hmcount(C.ITEM_TM34) == 1, "the leader's second talk gives nothing more")
end)
