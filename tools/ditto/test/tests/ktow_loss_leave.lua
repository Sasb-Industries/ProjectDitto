-- Trainer Tower: a loss heals the party and ends the climb in the lobby; leaving halfway ends it
-- too; neither traps the player.
MAX_FRAMES = 60 * 60 * 20

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MAGIKARP, 5, C.MOVE_SPLASH)
    ktrSetBattleStyle()
    local money = ktrMoney()
    ktowEnter(0)
    ktowUpFromLobby()
    expect(ktowChallenge(10, 13), "the battle begins")
    local sp, lvl = ktrEnemy(1)
    expect(lvl == 74, "the opponent is level 74: " .. tostring(lvl))
    for _ = 1, 60 do
        if not ktrInBattle() and at(C.MAP_TRAINER_TOWER_LOBBY) then break end
        hold(KEY.A, 4); wait(40)
    end
    for _ = 1, 30 do
        if at(C.MAP_TRAINER_TOWER_LOBBY) then break end
        hold(KEY.A, 4); wait(40)
    end
    wait(120); shot("ktow_loss_lobby")
    ktowAdvance()
    wait(60); ktowAdvance()
    expect(at(C.MAP_TRAINER_TOWER_LOBBY), "back in the lobby (" .. where() .. ")")
    expect(hascontrol(), "in control after the loss")
    expect(not ktowSave().active, "the climb is over")
    expect(ktowHP(0) == ktowMaxHP(0) and ktowHP(0) > 0, "healed: " .. ktowHP(0))
    expect(ktrMoney() == money, "no money lost: " .. money .. " " .. ktrMoney())
    go(9, 14); pushwarp(KEY.DOWN, 90); wait(120)
    expect(at(C.MAP_SEVEN_ISLAND_TRAINER_TOWER), "can walk out (" .. where() .. ")")

    -- leaving halfway
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    emu:write16(sym("gPlayerParty") + 0x56, 0) -- the Magikarp sits out
    ktowEnter(0)
    expect(ktowSave().active, "a second climb")
    ktowUpFromLobby()
    expect(at(C.MAP_TRAINER_TOWER_1F), "1F (" .. where() .. ")")
    local m = map()
    for _, key in ipairs({KEY.LEFT, KEY.RIGHT}) do
        go(4, 6)
        if map() == m then pushwarp(key, 90) end
        if map() ~= m then break end
    end
    wait(120)
    expect(at(C.MAP_TRAINER_TOWER_LOBBY), "down to the lobby (" .. where() .. ")")
    expect(hascontrol(), "in control")
    shot("ktow_leave_lobby")
    go(9, 14); pushwarp(KEY.DOWN, 90); wait(120)
    expect(at(C.MAP_SEVEN_ISLAND_TRAINER_TOWER), "outside (" .. where() .. ")")
    expect(not ktowSave().active, "leaving ends the climb")
    expect(not flag(C.FLAG_DITTO_TOWER_PRIZE_SINGLE), "no prize")
    expect(ktowSave().best[1] == 0, "no time")
end)
