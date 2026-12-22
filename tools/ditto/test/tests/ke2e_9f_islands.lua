-- End-to-end playthrough, part 14: Islands 4-7 once the RUBY is in: the rival, Lorelei in Icefall
-- Cave, Six Island, Dotted Hole and the SAPPHIRE, the Rocket Warehouse, the SAPPHIRE to Celio and the
-- Tanoby Key. Loads state 13, saves state 14.
MAX_FRAMES = 60 * 60 * 900

local function press1(n)
    for _ = 1, n do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(60)
end

-- From a harbor's sailor: page one is Vermilion, One, Two, Three, MORE; page two Four to Seven, MORE.
local function sail(harbor, dest, four, one, name)
    expect(ke2eTo(harbor, 8, 5), "walked to the sailor in " .. harbor .. " (" .. where() .. ")")
    face(KEY.DOWN); hold(KEY.A, 4); wait(240)
    if name then ke2eShot(name) end
    if four then press1(4); press1(four) else press1(one) end
    ksstRun("e2e_sail", 100)
    wait(60)
    expect(ke2eHere() == dest, "sailed to " .. dest .. " (" .. where() .. ")")
    repel()
end

-- Uses the field move `move` from the party menu.
local function fieldmove(move)
    local slot = ke2e2SlotWith(move)
    expect(slot ~= nil, "the party knows the field move " .. move)
    local index = 0
    for _, m in ipairs(ke2e2FieldMovesOf(slot)) do
        if m == move then break end
        index = index + 1
    end
    emu:write8(sym("sStartMenuCursorPos"), 1)
    partymove(slot, index)
    wait(200)
    leavemenus()
end

test(function()
    ke2eLoad(13)
    repel(); ke2eHeal()
    sail("OneIsland_Harbor", "FourIsland_Harbor", 0, nil, "14_01_menu")
    ke2eTo("FourIsland", 10, 29)
    ksltPlay()
    ke2eShot("14_02_four")
    expect(flag(C.FLAG_KANTO_STORY_FOUR_ISLAND_RIVAL) and flag(C.FLAG_KANTO_HIDE_FOUR_ISLAND_RIVAL), "the Four Island scene, once")

    expect(ke2eTo("FourIsland_IcefallCave_Entrance"), "to Icefall Cave (" .. where() .. ")")
    repel()
    expect(goany(17, 21), "surfed to the foot of the falls (" .. where() .. ")")
    wait(90)
    for i = 1, 12 do
        if select(2, pos()) < 14 and hascontrol() then break end
        hold(KEY.A, 4); wait(120)
        if i <= 2 then ke2eShot("14_falls" .. i) end
    end
    expect(select(2, pos()) < 14, "up the waterfall with HM07 (" .. where() .. ")")
    ke2e2Walk(9, 8)
    pushwarp(KEY.UP, 90); wait(60)
    expect(at(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_1F), "into the upper cave (" .. where() .. ")")
    ke2e2Walk(3, 7)
    pushwarp(KEY.UP, 90); wait(60)
    expect(at(C.MAP_FOUR_ISLAND_ICEFALL_CAVE_BACK), "into the back (" .. where() .. ")")
    expect(go(12, 22) or ke2e2Walk(12, 22), "toward the poacher (" .. where() .. ")")
    ke2e2Walk(12, 20)
    step(KEY.UP); step(KEY.UP); wait(100)
    expect(ksltToBattle(), "the poacher battles (" .. where() .. ")")
    expect(ksltWin(), "won")
    ksltPlay()
    ke2eShot("14_03_lorelei")
    expect(flag(C.FLAG_KANTO_HIDE_ICEFALL_CAVE_ROCKETS) and not flag(C.FLAG_KANTO_HIDE_LORELEI_IN_HER_HOUSE), "Lorelei saved and gone home")

    sail("FourIsland_Harbor", "SixIsland_Harbor", 2)
    expect(ke2eTo("SixIsland_PokemonCenter_1F", 7, 8), "into Six Island's Center (" .. where() .. ")")
    wait(120); ksltPlay()
    ke2eShot("14_04_six")
    expect(flag(C.FLAG_KANTO_STORY_SIX_ISLAND_RIVAL), "the Six Island scene")

    repel()
    expect(ke2eTo("SixIsland_RuinValley", 24, 25), "to Ruin Valley's door (" .. where() .. ")")
    face(KEY.UP)
    fieldmove(C.MOVE_CUT)
    ke2eShot("14_05_door")
    expect(flag(C.FLAG_KANTO_STORY_CUT_RUIN_VALLEY_DOOR), "Cut opened Dotted Hole")
    expect(ke2eTo("SixIsland_DottedHole_SapphireRoom", 7, 9), "down Dotted Hole to the sapphire room (" .. where() .. ")")
    expect(go(7, 8), "to the SAPPHIRE (" .. where() .. ")")
    face(KEY.UP); interact(); wait(120)
    ksltPlay()
    ke2eShot("14_06_sapphire")
    expect(flag(C.FLAG_KANTO_STORY_LEARNED_YES_NAH_CHANSEY) and flag(C.FLAG_KANTO_HIDE_SAPPHIRE), "the thief took it, password heard")

    repel()
    sail("SixIsland_Harbor", "FiveIsland_Harbor", 1)
    expect(ke2eTo("FiveIsland_Meadow", 12, 22), "to the warehouse door (" .. where() .. ")")
    face(KEY.UP); interact(); wait(150); dismiss()
    expect(flag(C.FLAG_KANTO_UNLOCKED_ROCKET_WAREHOUSE), "the password opens it")
    expect(pushwarp(KEY.UP) and at(C.MAP_FIVE_ISLAND_ROCKET_WAREHOUSE), "inside (" .. where() .. ")")
    keBeatKantoTrainers()
    for _, t in ipairs({"TEAM_ROCKET_ADMIN", "TEAM_ROCKET_ADMIN_2", "SCIENTIST_GIDEON"}) do
        clearflag(ktrFlag(ktrId("TRAINER_KANTO_" .. t)))
    end
    -- the admins lead with Dark types, immune to MEWTWO's PSYCHIC: KINGDRA (SURF) goes first
    ke2e2Swap(0, 5)
    for _, s in ipairs({{27, 17, "admin 1"}, {25, 12, "admin 2"}, {27, 5, "Gideon"}}) do
        expect(ke2eTo("FiveIsland_RocketWarehouse", s[1], s[2]), "to " .. s[3] .. " (" .. where() .. ")")
        face(KEY.UP); interact()
        expect(kretFight("e2e_" .. s[3]:gsub(" ", "_")), s[3] .. " battles")
        ksltPlay()
    end
    ke2e2Swap(0, 5)
    ke2eShot("14_07_warehouse")
    expect(flag(C.FLAG_KANTO_STORY_RECOVERED_SAPPHIRE) and ksstKey(C.ITEM_SAPPHIRE) == 1, "SAPPHIRE recovered")
    expect(flag(C.FLAG_KANTO_HIDE_FIVE_ISLAND_ROCKETS), "the Rockets leave")

    repel()
    sail("FiveIsland_Harbor", "OneIsland_Harbor", nil, 1)
    expect(ke2eTo("OneIsland_PokemonCenter_1F", 14, 7), "back to CELIO (" .. where() .. ")")
    expect(talkto(15, 6), "reached Celio")
    ksstRun("e2e_ending", 2)
    expect(flag(C.FLAG_DITTO_SAPPHIRE_DELIVERED) and ksstKey(C.ITEM_SAPPHIRE) == 0, "SAPPHIRE delivered")
    ke2eShot("14_08_machine")

    repel()
    sail("OneIsland_Harbor", "SevenIsland_Harbor", 3)
    expect(ke2eTo("SevenIsland_SevaultCanyon_TanobyKey", 7, 12), "to the Tanoby Key (" .. where() .. ")")
    face(KEY.UP)
    setflag(C.FLAG_SYS_USE_STRENGTH) -- as kslt_tanoby: the party's STRENGTH is proved on Mt. Ember
    local keys = {L = KEY.LEFT, R = KEY.RIGHT, U = KEY.UP, D = KEY.DOWN}
    local paths = {
        "LLUUUURURU!UU!UU!UU!", "RRDDL!LDLU!UU!RRUULL!LL!LL!", "LDDR!RDRU!UU!LLUURR!RR!RR!",
        "LDDDDDDL!UURRDDDDLLLLUU!UU!", "RRUURRDL!DDDLLLLUURRU!UU!UU!URUL!LL!",
        "DDDDLLUR!DRRU!UU!UU!ULUR!RR!", "DDDDR!LLDDRRRRUU!UU!",
    }
    for i, path in ipairs(paths) do
        local n = 1
        while n <= #path do
            local k, push = path:sub(n, n), path:sub(n + 1, n + 1) == "!"
            if push then expect(ksltPush(keys[k]), "push " .. i .. " at " .. n .. " (" .. where() .. ")"); n = n + 2
            else expect(step(keys[k]), "walk " .. i .. " at " .. n .. " (" .. where() .. ")"); n = n + 1 end
        end
        wait(150)
    end
    ksltPlay()
    ke2eShot("14_09_tanoby")
    expect(flag(C.FLAG_KANTO_STORY_UNLOCKED_TANOBY), "the Tanoby Key is solved (" .. where() .. ")")
    ke2eSave(14)
end)
