-- End-to-end playthrough, part 13: Celio's request after Indigo. To One Island, the Rockets on Mt.
-- Ember, the whole Ruby Path on foot (real Strength pushes, Rock Smash, the ledge), and the RUBY back
-- to Celio, which opens Islands 4-7. Loads state 12, saves state 13.
MAX_FRAMES = 60 * 60 * 600

local P = "MtEmber_RubyPath_"


local function down(keys, dest, name)
    expect(ke2e2Soko(keys:sub(1, -2), name), name .. " walked (" .. where() .. ")")
    local k = ({U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT})[keys:sub(-1)]
    hold(k, 16)
    local n = 0
    while not at(dest) and n < 20 do wait(20); n = n + 1 end
    if not at(dest) then pushwarp(k, 90) end
    wait(90)
    expect(at(dest), name .. " to the next floor (" .. where() .. ")")
    repel()
    ke2eShot("13_" .. name)
end

local function celio()
    expect(ke2eTo("OneIsland_PokemonCenter_1F", 14, 7), "to CELIO (" .. where() .. ")")
    expect(talkto(15, 6), "reached Celio")
end

test(function()
    ke2eLoad(12)
    repel(); ke2eHeal()
    expect(flag(C.FLAG_DITTO_INDIGO_CLEARED) and not flag(C.FLAG_DITTO_RUBY_ASKED), "Indigo beaten, nothing asked yet")
    for _, w in ipairs({{5, 7, C.MAP_CERULEAN_CAVE_1F}, {2, 4, C.MAP_CERULEAN_CAVE_2F},
                        {23, 10, C.MAP_CERULEAN_CAVE_1F}, {33, 21, C.MAP_CERULEAN_CITY}}) do
        repel()
        ke2e2Walk(w[1], w[2])
        for _, d in ipairs({{KEY.DOWN, KEY.UP}, {KEY.UP, KEY.DOWN}, {KEY.LEFT, KEY.RIGHT}, {KEY.RIGHT, KEY.LEFT}}) do
            if at(w[3]) then break end
            pushwarp(d[1], 60)
            if not at(w[3]) and step(d[1]) then step(d[2]) end
            wait(60)
        end
        expect(at(w[3]), "back through Cerulean Cave at " .. w[1] .. "," .. w[2] .. " (" .. where() .. ")")
    end
    expect(ke2e2Fly(KE2E2_FLY.vermilion, C.MAP_VERMILION_CITY), "flew to Vermilion (" .. where() .. ")")
    expect(ke2eGo(23, 32), "to the checkpoint")
    step(KEY.DOWN); hold(KEY.A, 4)
    ksstRun("e2e_ruby_sail", 100)
    expect(at(C.MAP_ONE_ISLAND_HARBOR), "sailed to One Island (" .. where() .. ")")

    celio()
    ksstRun("e2e_ruby_asks", 2)
    expect(flag(C.FLAG_DITTO_RUBY_ASKED), "Celio asked for the gemstone")
    expect(not flag(C.FLAG_DITTO_SEVII_4567_OPEN), "Islands 4-7 still shut")

    expect(ke2eTo("MtEmber_Exterior", 28, 47), "up Kindle Road to Mt. Ember (" .. where() .. ")")
    repel()
    expect(ke2e2Soko("RRRRRRRRRRUU", "ember_foot"), "to the mouth of the Ruby Path (" .. where() .. ")")
    step(KEY.UP); step(KEY.UP)
    ksstRun("e2e_ruby_password", 2)
    expect(flag(C.FLAG_DITTO_MT_EMBER_PASSWORD), "overheard the Rockets")
    -- part 11 set every Kanto trainer's beaten flag to walk Victory Road; these two are not fought yet
    for _, n in ipairs({43, 44}) do clearflag(ktrFlag(ktrId("TRAINER_KANTO_TEAM_ROCKET_GRUNT_" .. n))) end
    for _, x in ipairs({41, 42}) do
        expect(ke2eGo(x, 41), "under the grunt at " .. x .. " (" .. where() .. ")")
        face(KEY.UP); interact()
        ksstRun("e2e_ruby_grunt" .. x, 4, 600)
    end
    expect(objat(41, 40) == nil and objat(42, 40) == nil, "both Rockets left")
    ke2eShot("13_ember_open")
    expect(ke2eGo(42, 40), "to the mouth (" .. where() .. ")")
    pushwarp(KEY.UP, 90); wait(90)
    expect(at(C.MAP_MT_EMBER_RUBY_PATH_1F), "into the Ruby Path (" .. where() .. ")")
    repel()

    down("LUUUUULULLULUULLLLLLLLLLLLUULLLLUUUUU", C.MAP_MT_EMBER_RUBY_PATH_B1F, "1f")
    down("LLLLLUUUUUULLUUUUUUUUUUURRRRUUU", C.MAP_MT_EMBER_RUBY_PATH_B2F, "b1f")
    down("RRRURRRURUURRRRDDRRRUUUURRDDDDDLDD", C.MAP_MT_EMBER_RUBY_PATH_B3F, "b2f")
    down("RRRRRDRRRURRURDDRRRURRRDRRDDDDDDDDLLDLLLLLLLLLLLLLLLLLLLDLLDDDDD", C.MAP_MT_EMBER_RUBY_PATH_B4F, "b3f")
    down("RRRRRRRRRRDDDDDDDDDDDD", C.MAP_MT_EMBER_RUBY_PATH_B5F, "b4f")
    expect(ke2e2Soko("LLLDL", "b5f"), "B5F walked")
    face(KEY.UP); interact()
    ksstRun("e2e_ruby_got", 2)
    expect(ksstKey(C.ITEM_RUBY) == 1 and flag(C.FLAG_KANTO_HIDE_RUBY) and objat(7, 7) == nil, "got the RUBY")
    ke2eShot("13_ruby")

    -- and all the way back up on foot
    down("RRRRU", C.MAP_MT_EMBER_RUBY_PATH_B4F, "back_b5f")
    down("LLLLLLLLUUUUUUUULLUUUU", C.MAP_MT_EMBER_RUBY_PATH_B3F, "back_b4f")
    down("UUUUURRURRRRRRRRRRRRRURRUUUUUURRRRRRDRRDRRDDDDLLLDDDDDDLLLLLDLL", C.MAP_MT_EMBER_RUBY_PATH_B1F_STAIRS, "back_b3f")
    down("LDDDDLL", C.MAP_MT_EMBER_RUBY_PATH_B2F_STAIRS, "back_b1fs")
    down("LDDLDLLL", C.MAP_MT_EMBER_RUBY_PATH_1F, "back_b2fs")
    -- 1F: from the stairs a south ledge leads back down to the entrance
    expect(ke2e2Walk(22, 6), "above the ledge (" .. where() .. ")")
    hold(KEY.DOWN, 16); wait(60)
    expect(at(C.MAP_MT_EMBER_RUBY_PATH_1F, 22, 8), "hopped the ledge (" .. where() .. ")")
    expect(ke2e2Walk(22, 17), "to the way out (" .. where() .. ")")
    pushwarp(KEY.DOWN, 90); wait(90)
    expect(at(C.MAP_MT_EMBER_EXTERIOR), "out of the Ruby Path (" .. where() .. ")")

    celio()
    local n = 0
    repeat hold(KEY.A, 4); wait(60); n = n + 1 until menuopen() or n > 30
    expect(menuopen(), "asked for the favour")
    press(KEY.A, 1, 90)
    ksstRun("e2e_ruby_pass", 3)
    expect(flag(C.FLAG_DITTO_SEVII_4567_OPEN), "Islands 4-7 open")
    expect(ksstKey(C.ITEM_RUBY) == 0 and ksstKey(C.ITEM_TRI_PASS) == 0 and ksstKey(C.ITEM_RAINBOW_PASS) == 1,
        "RUBY and TRI-PASS gone, RAINBOW PASS got")
    ke2eShot("13_rainbow")
    ke2eSave(13)
end)
