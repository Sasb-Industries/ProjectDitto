-- Kanto's trainers (tools/ditto/import_frlg_trainers.py): a Biker (a trainer class and
-- picture ported from FireRed) and Brock (Emerald's LEADER class, FireRed's picture, a
-- hand-made team) battle with the generated parties, and beating them sets their trainer
-- flag and pays their prize money. The battles are started from a script written into RAM
-- (helpers/kanto_trainers.lua), as no Kanto map has trainer NPCs yet.
local function fight(name, shotName)
    local id = ktrId(name)
    local data = ktrData(name)
    local flagId = ktrFlag(id)
    expect(not flag(flagId), name .. ": not beaten yet")
    local money0 = ktrMoney()

    expect(ktrStartBattle(id), name .. ": the battle started (" .. where() .. ")")
    if not ktrInBattle() then return end
    -- the trainer's picture slides in, then "<CLASS> <NAME> would like to battle!"
    wait(150); shot(shotName .. "_1_intro")
    wait(130); shot(shotName .. "_2_challenge")
    -- the enemy party is filled in before the intro starts; check it against the data
    local n = 0
    for i = 1, 6 do
        local species, level = ktrEnemy(i)
        local want = data.party[i]
        if species or want then
            n = n + 1
            expect(want and species == ktrSpeciesId(want.species) and level == want.lvl,
                string.format("%s: enemy slot %d is %s level %s (got species %s level %s)", name, i,
                    want and want.species or "empty", want and want.lvl or "-", tostring(species), tostring(level)))
        end
    end
    expect(n == #data.party, name .. ": party of " .. #data.party)
    -- A once: "<NAME> sent out X!", then the player's lead; the action menu waits with
    -- the enemy's HP box (name, level) on screen
    wait(60); hold(KEY.A, 4); wait(100); shot(shotName .. "_3_sent_out")
    wait(420); shot(shotName .. "_4_menu")

    expect(ktrWinBattle(300), name .. ": won the battle and got control back (" .. where() .. ")")
    shot(shotName .. "_5_after")
    expect(flag(flagId), name .. ": trainer flag " .. string.format("0x%X", flagId) .. " is set")
    local last = data.party[#data.party].lvl
    local mult = ({TRAINER_CLASS_LEADER = 25, TRAINER_CLASS_KANTO_BIKER = 5})[data.class]
    local paid = ktrMoney() - money0
    expect(paid == 4 * last * mult, string.format("%s: paid %d (4 x level %d x %d), got %d",
        name, 4 * last * mult, last, mult, paid))
end

test(function()
    newgame()
    -- a lead strong enough to win every turn with its first move
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    ktrSetBattleStyle()
    warp(C.MAP_ROUTE1, 12, 7)
    repel()

    fight("TRAINER_KANTO_BIKER_JARED", "kanto_trainers_biker")
    expect(at(C.MAP_ROUTE1), "still on Route 1 (" .. where() .. ")")
    fight("TRAINER_KANTO_LEADER_BROCK", "kanto_trainers_brock")
end)
