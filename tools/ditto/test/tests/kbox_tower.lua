MAX_FRAMES = 60 * 60 * 90
-- A real Battle Tower singles challenge: start, win, REST (saves and resets), continue, resume,
-- win the rest and get paid Battle Points.
local function sb2() return emu:read32(SYM.gSaveBlock2Ptr) end
local function points() return emu:read16(sb2() + 0xEB8) end
local function battleNum() return emu:read16(sb2() + 0xCB2) end
local function tap(k, w) hold(k, 4); wait(w or 90) end
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end

local shots = 0
local function snap(tag) shots = shots + 1; shot("kbox_tower_" .. string.format("%02d", shots) .. "_" .. tag) end

-- Presses A until the between-battles menu (or the fifth-frame check) says stop.
local function untilMenu(tag)
    for i = 1, 600 do
        if menuopen() and not ktrInBattle() and hascontrol() == false then
            -- a multichoice is waiting: the GO ON / REST / RETIRE list
            if emu:read8(sym("sMenu") + 4) == 2 then return true end
        end
        tap(KEY.A, 30)
    end
    return false
end

test(function()
    newgame()
    ktrSetBattleStyle()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_SALAMENCE, 50, C.MOVE_CRUNCH, C.MOVE_EARTHQUAKE) -- not DRAGON CLAW: Fairies are immune
    givemon(C.SPECIES_METAGROSS, 50, C.MOVE_METEOR_MASH, C.MOVE_EARTHQUAKE)
    givemon(C.SPECIES_SNORLAX, 50, C.MOVE_BODY_SLAM, C.MOVE_EARTHQUAKE)
    warp(C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY, 6, 7)
    face(KEY.UP); wait(30)
    interact()
    expect(untilmenu(40), "the CHALLENGE / INFO / EXIT menu"); snap("choices")
    tap(KEY.A, 60)
    expect(untilmenu(40), "the level menu"); snap("level")
    tap(KEY.A, 60)                                    -- LV. 50
    for _ = 1, 8 do if cb2() ~= (sym("CB2_Overworld") & ~1) then break end; tap(KEY.A, 60) end
    wait(120); snap("party")
    for i = 1, 3 do
        tap(KEY.A, 40); tap(KEY.A, 90); snap("entered" .. i)
        if i < 3 then press(KEY.DOWN, 1, 30) end
    end
    tap(KEY.A, 300); snap("confirmed")
    expect(untilmenu(20), "the save-before-entering YES/NO"); snap("saveask")
    local start = points()
    tap(KEY.A, 300)                                   -- YES: save, then the elevator

    -- Presses A (dialogue, GO ON, the first move) until `stop()` is true.
    local battles, was = 0, false
    -- The payout is what is tested, not the fights: give the team huge stats so all seven are won.
    local function boost()
        for i = 0, 2 do
            local p = sym("gPlayerParty") + i * 100
            emu:write16(p + 86, 999); emu:write16(p + 88, 999)
            for o = 90, 98, 2 do emu:write16(p + o, 600) end
        end
    end
    local function drive(stop, limit)
        for i = 1, (limit or 1500) do
            if i % 400 == 0 then log("step " .. i .. " battles " .. battles .. " num " .. battleNum() .. " " .. where()); snap("step" .. i) end
            local now = ktrInBattle()
            if now and not was then battles = battles + 1; was = true; wait(200); snap("battle" .. battles) end
            if cb2() == (sym("CB2_Overworld") & ~1) then was = false end
            if stop() then return true end
            if not ktrInBattle() and was == false then boost() end
            -- no move ever runs out of PP (gBattleMons[0].pp): the tower's upkeep is under test, not the fights
            if ktrInBattle() then for m = 0, 3 do emu:write8(sym("gBattleMons") + 0x24 + m, 10) end end
            if cb2() == (sym("CB2_UpdatePartyMenu") & ~1) then
                press(KEY.DOWN, 1, 30); tap(KEY.A, 40)    -- the next one, SEND OUT
            end
            tap(KEY.A, 24)
        end
        return false
    end
    local function asking(n) return not ktrInBattle() and ja3bText():find("opponent no. " .. n, 1, true) ~= nil end

    expect(drive(function() return battles == 1 and asking(2) end), "one battle won; asked about opponent 2 (" .. ja3bText() .. ")")
    wait(120); snap("ask2")
    expect(battleNum() == 1, "battle number 1 (" .. battleNum() .. ")")
    wait(90); press(KEY.DOWN, 2, 30)
    press(KEY.UP, 1, 30); wait(30); snap("cursor_on_rest")
    tap(KEY.A, 150); snap("rest")                     -- REST
    expect(untilmenu(10), "save and quit?"); snap("restask")
    tap(KEY.A, 60)
    local mainMenu = sym("CB2_MainMenu") & ~1
    local reached = false
    wait(600)
    for _ = 1, 60 do
        if cb2() == mainMenu then reached = true; break end
        hold(KEY.START, 4); wait(40)
    end
    expect(reached, "REST saves and resets to the main menu")
    wait(90); snap("mainmenu")
    tap(KEY.A, 30)
    expect(kboxUntil("CB2_Overworld", 1200), "CONTINUE")
    wait(120); snap("resumed")

    local lobby = C.MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY
    expect(drive(function() return battles >= 7 and map() == lobby and points() > start end, 6000),
           "seven battles, back in the lobby and paid (battles " .. battles .. ", " .. where() .. ")")
    drive(function() return false end, 30)
    dismiss()
    snap("paid")
    log("battle points " .. start .. " -> " .. points())
    expect(points() > start, "Battle Points were paid")
    expect(hascontrol(), "control back in the lobby")
end)
