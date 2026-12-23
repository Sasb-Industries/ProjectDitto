-- A swapped ordinary trainer (HIKER BAILEY: five GOLEM in Crystal): the first and last stay, the
-- three between are local Pokemon, and the battle is won.
MAX_FRAMES = 60 * 60 * 20

test(function()
    newgame()
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    local name = "TRAINER_JOHTO_HIKER_BAILEY"
    expect(ktrStartBattle(kjtId(name)), "battle started")
    wait(200)
    local data = kjtCheckParty(name, 62, 70)
    local want = {"GOLEM", "GLIGAR", "TYRANITAR", "DONPHAN", "GOLEM"}
    for i, s in ipairs(want) do expect(data.party[i].species == "SPECIES_" .. s, "slot " .. i .. " is " .. s) end
    shot("kleg_jb_bailey")
    expect(ktrWinBattle(800), "won (" .. where() .. ")")
end)
