-- Kanto return: the Indigo League, fought for real from the door to the Hall of Fame: no way back,
-- no skipping, Oak's scene, then waking at home in Pallet with FLAG_DITTO_INDIGO_CLEARED.
local function fight(mapName, mapConst, tx, ty, doorx, doory, nextMap, name)
    expect(at(mapConst), name .. ": in the room (" .. where() .. ")")
    kretAdvance(100)
    shot("kret_league_" .. name .. "_entered")
    walk(KEY.DOWN, 6)
    local _, y = pos()
    expect(at(mapConst) and y <= 10, name .. ": no way back, the entry is shut (" .. where() .. ")")
    expect(not (go(doorx, doory, {replans = 2}) and at(nextMap)), name .. ": the far door is shut before the win")
    expect(go(tx, ty), name .. ": walked up (" .. where() .. ")")
    face(KEY.UP)
    hold(KEY.A, 4); wait(100)
    shot("kret_league_" .. name .. "_intro")
    expect(kretFight("kret_league_" .. name .. "_battle"), name .. " battles")
    kretAdvance(200)
    shot("kret_league_" .. name .. "_after")
    go(doorx, doory + 1)
    expect(pushwarp(KEY.UP, 200) and at(nextMap), name .. ": door opened, through (" .. where() .. ")")
end

MAX_FRAMES = 60 * 60 * 600
test(function()
    kretStart(8)
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 8)
    expect(go(4, 3), "walked to the door (" .. where() .. ")")
    expect(objat(5, 2) ~= nil and objat(4, 2) == nil, "all badges: the guard has stepped aside")
    shot("kret_league_door")
    go(4, 2)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM), "into Lorelei's room (" .. where() .. ")")
    fight("l", C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, "lorelei")
    fight("b", C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, "bruno")
    fight("a", C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_LANCES_ROOM, "agatha")
    -- Lance's corridor walks the player to him
    wait(100); kretAdvance(100)
    shot("kret_league_lance_entered")
    expect(at(C.MAP_POKEMON_LEAGUE_LANCES_ROOM, 6, 12) or at(C.MAP_POKEMON_LEAGUE_LANCES_ROOM), "walked in (" .. where() .. ")")
    expect(go(6, 9), "up to Lance (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    expect(kretFight("kret_league_lance_battle"), "Lance battles")
    kretAdvance(200)
    shot("kret_league_lance_after")
    go(6, 6)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM), "to the champion (" .. where() .. ")")
    wait(100)
    shot("kret_league_champion_enter")
    local frames, shots = 0, 0
    local function inHall()
        if not ktrInBattle() then
            frames = frames + 1
            if frames % 12 == 0 and shots < 40 then shots = shots + 1; shot("kret_league_scene" .. shots) end
        end
        return at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME)
    end
    expect(kretFight("kret_league_champion_battle", inHall), "the champion battles")
    local n = 0
    while not at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME) and n < 400 do hold(KEY.A, 4); wait(16); n = n + 1 end
    expect(at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME), "Hall of Fame (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_INDIGO_CLEARED) == false, "not yet cleared in the hall")
    n = 0
    while not at(C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F) and n < 500 do
        hold(KEY.A, 4); wait(16); n = n + 1
        if n % 20 == 0 then shot("kret_league_hof" .. n) end
    end
    kretAdvance()
    shot("kret_league_home")
    expect(at(C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, 8, 5) and hascontrol(), "home in Pallet, no credits (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_INDIGO_CLEARED), "FLAG_DITTO_INDIGO_CLEARED")
    expect(not flag(C.FLAG_SYS_GAME_CLEAR), "Emerald's game-clear not set")
    -- fought once
    warp(C.MAP_INDIGO_PLATEAU_POKEMON_CENTER_1F, 4, 3)
    expect(objat(4, 2) ~= nil, "the guard is back in front of the door")
    face(KEY.UP); interact(); shot("kret_league_cleared_guard")
    expect(dismiss() > 0 and not step(KEY.UP), "and the door stays shut (" .. where() .. ")")
end)
