-- Story thread: row11, played as tests/kret_league_c.lua plays it, with the new pages watched.
-- Kanto return: the Indigo League, part 3 of 3: the champion, Oak's scene, the Hall of Fame and
-- waking at home in Pallet with FLAG_DITTO_INDIGO_CLEARED.
MAX_FRAMES = 60 * 60 * 600
test(function()
    kthrWatch({row11 = "Your father has been"})
    kretStart(8)
    warp(C.MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM, 6, 19)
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
        if kthrSaw("row11") >= 2 then kthrWatch(nil) end -- the watch must not delay the walk home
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
    expect(kthrSaw("row11") > 0, "row11: the line was shown (" .. kthrSaw("row11") .. " pages)")
end)
