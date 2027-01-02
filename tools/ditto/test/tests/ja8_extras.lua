-- Area 8's smaller pieces: the pharmacist, the substitute item balls, Camper Quentin, SILVER in
-- the Den (daily until his EGG is taken, then Tuesday, Thursday and Saturday), the Dragon Fang, and Elm's third starter.
test(function()
    ja8Ready(1, 12)
    local function at_(map_, x, y) warp(map_, x, y); wait(30); face(KEY.UP) end
    local function ball(mapid, x, y, item, pocket)
        at_(mapid, x, y + 1); shot("ja8_ball_" .. item)
        interact(); ja8Mash(40)
        expect(hmcount(item) + kitmCount("items", item) == 1, "substitute ball gave item " .. item)
    end
    at_(C.MAP_DARK_CAVE_BLACKTHORN_ENTRANCE, 7, 4); interact(); shot("ja8_pharmacist"); ja8Mash(40)
    expect(flag(C.FLAG_JOHTO_A8_GOT_BLACKGLASSES) and kitmCount("items", C.ITEM_BLACK_GLASSES) == 1, "BLACKGLASSES")
    ball(C.MAP_ICE_PATH_1F, 31, 7, C.ITEM_RARE_CANDY)
    ball(C.MAP_ICE_PATH_B2F_BLACKTHORN_SIDE, 8, 16, C.ITEM_TM44)
    ball(C.MAP_DARK_CAVE_BLACKTHORN_ENTRANCE, 7, 22, C.ITEM_PP_MAX)

    ja3Unbeat("TRAINER_JOHTO_CAMPER_QUENTIN")
    at_(C.MAP_ROUTE_45, 4, 71); interact()
    expect(ka2ToBattle(100), "Quentin battles")
    ktrWinBattle(1500); ja8Mash(100)
    expect(ja3Beaten("TRAINER_JOHTO_CAMPER_QUENTIN"), "Quentin beaten")

    warp(C.MAP_DRAGONS_DEN_B1F, 20, 24); wait(30)
    expect(keObjectAt(20, 23) == nil, "no rival without the eighth badge")
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    warp(C.MAP_DRAGONS_DEN_B1F, 20, 24); wait(30)
    expect(keObjectAt(20, 23) ~= nil, "SILVER is there on a Monday while he still has the EGG")
    setflag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG)
    warp(C.MAP_DRAGONS_DEN_B1F, 20, 24); wait(30)
    expect(keObjectAt(20, 23) == nil, "no SILVER on a Monday once the EGG is taken")
    clearflag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG)
    kclkSet(2, 12)
    at_(C.MAP_DRAGONS_DEN_B1F, 20, 24)
    local r
    for _, o in ipairs(keObjects()) do if o.gid == keGfx("KANTO_BLUE") or (o.localId ~= 0xFF and math.abs(o.x - 20) <= 3 and math.abs(o.y - 23) <= 3) then r = o end end
    expect(r, "SILVER is there on a Tuesday")
    -- he wanders, so try again wherever he has got to
    local said
    for _ = 1, 8 do
        for _, o in ipairs(keObjects()) do if o.gid == r.gid and o.localId == r.localId then r = o end end
        warp(C.MAP_DRAGONS_DEN_B1F, r.x, r.y + 1); face(KEY.UP); hold(KEY.A, 4); wait(60)
        if not hascontrol() then said = ja3Text():gsub("\n", " "); shot("ja8_den_rival"); break end
    end
    log("rival says: " .. tostring(said))
    expect(said, "SILVER talks")
    dismiss(60) -- no to the battle and to the egg (ksml_silver and the kstr tests cover them)
    expect(not ktrInBattle(), "turned SILVER's battle down")
    at_(C.MAP_DRAGONS_DEN_B1F, 35, 17); wait(60); face(KEY.UP); wait(20); shot("ja8_fang_before") -- the first turn can be lost on arrival
    interact(); wait(120); shot("ja8_fang"); ja8Mash(40)
    expect(kitmCount("items", C.ITEM_DRAGON_FANG) == 1, "DRAGON FANG")

    setvar(C.VAR_JOHTO_STARTER, C.SPECIES_CHIKORITA)
    setvar(C.VAR_JOHTO_A1_PROGRESS, 7)
    at_(C.MAP_ELMS_LAB, 5, 3); interact(); wait(30); shot("ja8_elm_1"); ja8Mash(80)
    expect(flag(C.FLAG_JOHTO_A8_GOT_THIRD_STARTER), "third starter given")
    local sp, lv = ja1Mon(3)
    expect(sp == C.SPECIES_CROCONAW and lv == 40, "a level 40 CROCONAW for a CHIKORITA player (" .. sp .. " " .. lv .. ")")
    expect(flag(C.FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB), "its ball leaves the table")
    expect(not flag(C.FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB), "no other ball is taken")
    interact(); ja8Mash(80)
    expect(ja1PartyCount() == 3, "only once")
end)
