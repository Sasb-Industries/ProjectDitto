-- End-to-end playthrough, part 12: the Indigo League to the Hall of Fame and home to Pallet, then
-- ARTICUNO in Seafoam, Cerulean Cave's guard and MEWTWO. The lead's HP and PP are topped up in the
-- league battles (kretWin, as in kret_league). Loads state 11, saves state 12.
MAX_FRAMES = 60 * 60 * 600

local function climb()
    wait(90); dismiss()
    face(KEY.UP); wait(30); hold(KEY.A, 4); wait(60)
    ksstRun("e2e_climb", 3)
    wait(30)
end

test(function()
    ke2eLoad(11)
    repel(); ke2eHeal()
    expect(not flag(C.FLAG_DITTO_INDIGO_CLEARED), "the league is not beaten")
    expect(ke2eTo("IndigoPlateau_PokemonCenter_1F", 4, 3), "into the Plateau and up to the door (" .. where() .. ")")
    expect(objat(5, 2) ~= nil and objat(4, 2) == nil, "eight badges: the guard has stepped aside")
    go(4, 2)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM), "into Lorelei's room (" .. where() .. ")")
    kretLeagueFight("l", C.MAP_POKEMON_LEAGUE_LORELEIS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, "e2e_lorelei")
    kretLeagueFight("b", C.MAP_POKEMON_LEAGUE_BRUNOS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, "e2e_bruno")
    kretLeagueFight("a", C.MAP_POKEMON_LEAGUE_AGATHAS_ROOM, 6, 6, 6, 2, C.MAP_POKEMON_LEAGUE_LANCES_ROOM, "e2e_agatha")
    wait(100); kretAdvance(100)
    expect(go(6, 9), "up to Lance (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(100)
    expect(kretFight("kret_league_e2e_lance"), "Lance battles")
    kretAdvance(200)
    go(6, 6)
    expect(pushwarp(KEY.UP, 200) and at(C.MAP_POKEMON_LEAGUE_CHAMPIONS_ROOM), "to the champion (" .. where() .. ")")
    wait(100)
    expect(kretFight("ke2e_12_champion", function() return at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME) end), "the champion battles")
    local n = 0
    while not at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME) and n < 500 do hold(KEY.A, 4); wait(16); n = n + 1 end
    expect(at(C.MAP_POKEMON_LEAGUE_HALL_OF_FAME), "Hall of Fame (" .. where() .. ")")
    n = 0
    while not at(C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F) and n < 800 do hold(KEY.A, 4); wait(16); n = n + 1 end
    kretAdvance()
    ke2eShot("12_01_home")
    expect(at(C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, 8, 5) and hascontrol(), "home in Pallet (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_INDIGO_CLEARED) and not flag(C.FLAG_SYS_GAME_CLEAR), "INDIGO cleared, not Emerald's game-clear")
    expect(flag(C.FLAG_BADGE_KANTO_8_GET) and emu:read8(sym("gPlayerPartyCount")) == 6, "badges and party kept")
    expect(ke2eTo("PalletTown"), "out of the house (" .. where() .. ")")

    -- the Center's guard is back and the door stays shut
    expect(ke2e2Fly(KE2E2_FLY.indigo, C.MAP_INDIGO_PLATEAU_EXTERIOR), "flew to the Plateau (" .. where() .. ")")
    expect(ke2eTo("IndigoPlateau_PokemonCenter_1F", 4, 3), "in again (" .. where() .. ")")
    expect(objat(4, 2) ~= nil, "the guard is back in front of the door")
    face(KEY.UP); interact(); expect(dismiss() > 0 and not step(KEY.UP), "and the door stays shut")
    expect(ke2eTo("IndigoPlateau_Exterior"), "out (" .. where() .. ")")

    -- Seafoam: B3F's boulders down the two holes stop B4F's current
    repel(); ke2eHeal()
    expect(ke2e2Fly(KE2E2_FLY.cinnabar, C.MAP_CINNABAR_ISLAND), "flew to Cinnabar (" .. where() .. ")")
    -- the west mouth and its ladders lead to the side of B3F with the boulders
    local function down(x, y, dest)
        repel()
        ke2eUseWarp(x, y)
        if not at(dest) then
            ke2e2Walk(x, y)
            for _, d in ipairs({{KEY.DOWN, KEY.UP}, {KEY.UP, KEY.DOWN}, {KEY.LEFT, KEY.RIGHT}, {KEY.RIGHT, KEY.LEFT}}) do
                if at(dest) then break end
                pushwarp(d[1], 60)
                if not at(dest) and step(d[1]) then step(d[2]) end
                wait(60)
            end
        end
        expect(at(dest), "through the warp at " .. x .. "," .. y .. " (" .. where() .. ")")
    end
    expect(ke2eTo("SeafoamIslands_1F", 6, 20), "in by the west mouth (" .. where() .. ")")
    ke2eShot("12_02a_1f")
    down(10, 6, C.MAP_SEAFOAM_ISLANDS_B1F)
    down(17, 9, C.MAP_SEAFOAM_ISLANDS_B2F)
    down(7, 17, C.MAP_SEAFOAM_ISLANDS_B3F)
    ke2eShot("12_02_b3f")
    expect(not flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F's current runs")
    repel()
    expect(ke2e2Soko("RRUURRRRRRRDDRRRDDDDLLLLLLDLLUURUUUULDRDDLLLLLLULLLDLLLLLD", "seafoam"), "the two boulders down the holes (" .. where() .. ")")
    expect(not kseaBoulderAt(6, 17) and not kseaBoulderAt(9, 17), "both fell")
    ke2eShot("12_03_b3f_done")

    down(12, 9, C.MAP_SEAFOAM_ISLANDS_B4F)
    wait(60)
    expect(flag(C.FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT), "B4F's current is stopped")
    repel()
    expect(goany(10, 5), "surfed to the water under the rocks (" .. where() .. ")")
    climb()
    expect(at(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 3), "climbed with ROCK CLIMB (" .. where() .. ")")
    expect(go(9, 3), "to ARTICUNO (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(150)
    ke2eShot("12_04_articuno")
    expect(kretFight("ke2e_12_articuno_battle"), "ARTICUNO battles")
    kretAdvance()
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_ARTICUNO) and objat(9, 2) == nil, "beaten and gone")
    expect(go(10, 3), "back to the edge")
    face(KEY.DOWN); interact()
    ksstRun("e2e_climbdown", 3)
    expect(at(C.MAP_SEAFOAM_ISLANDS_B4F, 10, 5), "climbed down (" .. where() .. ")")

    -- Cerulean Cave: all three conditions are now met
    repel()
    ke2eSurf = true -- the climb down ends in the water
    expect(ke2eTo("Route20"), "out of Seafoam (" .. where() .. ")")
    ke2eSurf = false
    expect(ke2e2Fly(KE2E2_FLY.cerulean, C.MAP_CERULEAN_CITY), "flew to Cerulean (" .. where() .. ")")
    expect(ke2eTo("CeruleanCity", 1, 14), "surfed to the cave (" .. where() .. ")")
    expect(objat(1, 13) == nil, "the guard is gone")
    pushwarp(KEY.UP, 90); wait(60)
    expect(at(C.MAP_CERULEAN_CAVE_1F), "into Cerulean Cave (" .. where() .. ")")
    down(24, 11, C.MAP_CERULEAN_CAVE_2F)
    down(5, 6, C.MAP_CERULEAN_CAVE_1F)
    down(1, 7, C.MAP_CERULEAN_CAVE_B1F)
    repel()
    expect(ke2e2Walk(7, 13), "down through Cerulean Cave to MEWTWO (" .. where() .. ")")
    face(KEY.UP); hold(KEY.A, 4); wait(150)
    ke2eShot("12_05_mewtwo")
    for _ = 1, 100 do if ktrInBattle() then break end hold(KEY.A, 4); wait(16) end
    wait(300)
    local _, level = ktrEnemy(1)
    expect(level == 85, "MEWTWO at 85 (" .. tostring(level) .. ")")
    kretWin()
    kretAdvance()
    expect(flag(C.FLAG_KANTO_STORY_FOUGHT_MEWTWO) and objat(7, 12) == nil, "beaten and gone")
    ke2eSave(12)
end)
