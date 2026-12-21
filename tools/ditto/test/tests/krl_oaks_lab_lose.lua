-- Losing the rival battle in Oak's lab: as in FireRed (trainerbattle_earlyrival with
-- RIVAL_BATTLE_HEAL_AFTER) there is no blackout; the rival says his win line, the party is
-- healed, and the scene carries on exactly as after a win. The battle is not repeated.
local RIVAL = 8

test(function()
    krlStart()
    local money0 = ktrMoney()

    -- the arrival scene and the rival's name (as ka1_oaks_lab)
    warp(C.MAP_PALLET_TOWN, 16, 14)
    expect(pushwarp(KEY.UP), "entered the lab")
    wait(40)
    for _ = 1, 200 do
        if ka1InNaming() then break end
        hold(KEY.A, 4); wait(16)
    end
    ka1Advance(200, {{KEY.A, 2}, {KEY.RIGHT, 1}, {KEY.A, 1}})
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 2, "scene 2: choose a starter")

    -- take the Squirtle ball, then faint the new starter so the Lv 2 Magikarp must fight
    go(9, 6); go(9, 5); face(KEY.UP)
    interact()
    ka1Advance(200, {})
    expect(ka1PartyCount() == 2, "the party has 2 POKéMON")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 3, "scene 3")
    keSetHp(2, 0)
    local lab = map()

    -- leave: the rival battle, which is lost on purpose
    go(6, 7)
    expect(ka1StepIntoScene(KEY.DOWN), "the rival battle trigger fired")
    expect(krlUntilBattle(300, "krl_lab_1_battle"), "the rival battle started")
    krlPlayOut("krl_lab_2_lose")
    shot("krl_lab_3_after")

    expect(map() == lab, "no blackout: still in Oak's lab (" .. where() .. ")")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 4, "scene advanced to 4 as after a win (" .. var(C.VAR_KANTO_OAKS_LAB_SCENE) .. ")")
    expect(flag(C.FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB), "FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB set")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_OAKS_LAB_BULBASAUR"))), "the rival's trainer flag is set")
    expect(ktrMoney() == money0, "no money lost")
    expect(keHp(1) > 1 and keHp(2) > 1, "the party was healed (hp " .. keHp(1) .. ", " .. keHp(2) .. ")")
    expect(not ka1Object(RIVAL), "the rival left")

    -- not repeated
    walk(KEY.DOWN, 2)
    expect(hascontrol(), "no second battle")
    expect(not ktrInBattle(), "not in battle")
end)
