-- Route 22's early rival battle, lost on purpose. FireRed passes no flags to
-- trainerbattle_earlyrival here (only the lab battle has RIVAL_BATTLE_HEAL_AFTER), so a loss
-- is a normal blackout after the rival's win line; the story var stays and the scene repeats.
-- Then the same battle, won, still advances the story.
test(function()
    krlStart()
    setvar(C.VAR_KANTO_STARTER, C.KANTO_STARTER_BULBASAUR)
    setflag(C.FLAG_KANTO_STORY_GOT_STARTER)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 6)
    local money0 = ktrMoney()

    warp(C.MAP_ROUTE22, 35, 5)
    go(34, 5)
    expect(ka1StepIntoScene(KEY.LEFT), "the early rival trigger fired")
    expect(krlUntilBattle(300, "krl_route22_1_battle"), "the rival battle started")
    krlPlayOut("krl_route22_2_lose")
    shot("krl_route22_3_after")

    expect(map() ~= C.MAP_ROUTE22, "lost: blacked out, as in FireRed (" .. where() .. ")")
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 6, "the story var stays at 6 after a loss")
    expect(not flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_ROUTE22_EARLY_CHARMANDER"))), "trainer flag not set")
    expect(keHp(1) > 1, "the party was healed by the Pokémon Center")
    expect(ktrMoney() < money0 or money0 == 0, "money was lost (or none to lose)")

    -- the scene plays again; this time win it
    warp(C.MAP_ROUTE22, 35, 5)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    -- Mewtwo joins last; swap party slots 1 and 2 to make it the lead
    local a, b = sym("gPlayerParty"), sym("gPlayerParty") + 100
    local tmp = {}
    for i = 0, 99 do tmp[i] = emu:read8(a + i) end
    for i = 0, 99 do emu:write8(a + i, emu:read8(b + i)); emu:write8(b + i, tmp[i]) end
    go(34, 5)
    expect(ka1StepIntoScene(KEY.LEFT), "the trigger fires again after a loss")
    expect(krlUntilBattle(300), "the rival battle started again")
    krlPlayOut()
    expect(var(C.VAR_KANTO_OAKS_LAB_SCENE) == 7, "scene 7 after winning")
    expect(flag(ktrFlag(ktrId("TRAINER_KANTO_RIVAL_ROUTE22_EARLY_CHARMANDER"))), "trainer flag set after the win")
    go(31, 5)
    expect(at(C.MAP_ROUTE22, 31, 5), "the trigger does not fire again " .. where())
end)
