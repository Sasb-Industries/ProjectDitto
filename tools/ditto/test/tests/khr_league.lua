-- Hoenn return: the Ever Grande league, the Elite Four and Wallace, to the Hall of Fame.
-- Set up: all eight Hoenn badges; each room is entered by warp.
test(function()
    khrStart()
    setvar(C.VAR_STARTER_MON, 0)
    local function guard()
        warp(C.MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, 6, 12); khrRun(4000) -- leave, so the lobby reloads
        warp(C.MAP_EVER_GRANDE_CITY_POKEMON_LEAGUE_1F, 9, 3); face(KEY.UP); wait(20)
        hold(KEY.A, 4)
        for _ = 1, 8 do wait(90); if not hascontrol() then hold(KEY.A, 4) end end
        khrRun(1500)
    end
    setflag(C.FLAG_BADGE06_GET)
    guard()
    expect(not flag(C.FLAG_ENTERED_ELITE_FOUR), "badge 6 alone does not open the league")
    setflag(C.FLAG_BADGE07_GET); setflag(C.FLAG_BADGE08_GET)
    guard()
    expect(flag(C.FLAG_ENTERED_ELITE_FOUR), "with badges 6-8 the door guards let the player in")
    khrShot("guards")
    local rooms = {
        {C.MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM, C.FLAG_DEFEATED_ELITE_4_SIDNEY, "sidney"},
        {C.MAP_EVER_GRANDE_CITY_PHOEBES_ROOM, C.FLAG_DEFEATED_ELITE_4_PHOEBE, "phoebe"},
        {C.MAP_EVER_GRANDE_CITY_GLACIAS_ROOM, C.FLAG_DEFEATED_ELITE_4_GLACIA, "glacia"},
        {C.MAP_EVER_GRANDE_CITY_DRAKES_ROOM, C.FLAG_DEFEATED_ELITE_4_DRAKE, "drake"},
    }
    for _, r in ipairs(rooms) do
        warp(r[1], 6, 12)
        khrRun(4000)
        talkto(6, 5); khrRun(4000)
        expect(flag(r[2]), r[3] .. " beaten")
        khrShot(r[3])
    end
    clearparty()
    -- Mewtwo, not a Dragon: a critical Blizzard from WALLACE's WAILORD knocked Rayquaza out
    -- whatever its HP was set to.
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_THUNDERBOLT, C.MOVE_FLY, C.MOVE_CUT, C.MOVE_ROCK_SMASH)
    pcall(warp, C.MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM, 6, 12) -- the room script takes over at once
    local shots = 0
    local hof = false
    for i = 1, 12000 do
        if map() == C.MAP_EVER_GRANDE_CITY_HALL_OF_FAME then
            if not hof then wait(300); shot("khr_hof"); hof = true end
        elseif hof and at(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F) and hascontrol() then
            break -- after the credits, back home
        end
        if ktrInBattle() then
            if shots == 0 then wait(400); shot("khr_champion"); shots = 1 end
            emu:write8(sym("gBattleMons") + 0x24, 30)
            emu:write16(sym("gBattleMons") + 0x28, emu:read16(sym("gBattleMons") + 0x2C))
        end
        hold(KEY.A, 4); wait(24)
    end
    expect(hof, "Wallace beaten: the Hall of Fame")
    expect(flag(C.FLAG_SYS_GAME_CLEAR), "after the credits the game is cleared (" .. where() .. ")")
    shot("khr_after")
end)
