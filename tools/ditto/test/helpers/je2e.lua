-- Helpers for the end-to-end Johto playthrough (tests/je2e_*.lua). Names start with "je2e".
-- It works like the Kanto one (helpers/ke2e.lua, whose walking and scene helpers it uses):
-- each file ends with je2eSave(n) and the next starts with je2eLoad(n), so run the series in
-- order with `run.py je2e`. No story flag is set by hand after part 1's arrival state.

function je2eShot(name) shot("je2e_" .. name) end

function je2eSave(n)
    wait(30)
    expect(emu:saveStateFile(OUT .. "/je2e_" .. n .. ".ss", 31), "saved the end state of part " .. n)
end

function je2eLoad(n)
    ke2eActive = true
    local path = OUT .. "/je2e_" .. n .. ".ss"
    local f = io.open(path, "rb")
    if not f then error("no end state from part " .. n .. " (" .. path .. "); run the je2e files in order") end
    f:close()
    emu:loadStateFile(path, 31)
    wait(30)
    ktrSetBattleStyle()
end

-- A route trainer the walk is not about: every Johto trainer is marked beaten except the
-- story ones below (leaders, SILVER, Rockets, SAGE LI, the Kimono Girls, EUSINE).
je2eFought = {"TRAINER_JOHTO_FALKNER1", "TRAINER_JOHTO_WHITNEY1", "TRAINER_JOHTO_BUGSY1",
              "TRAINER_JOHTO_MORTY1", "TRAINER_JOHTO_PRYCE1", "TRAINER_JOHTO_JASMINE1",
              "TRAINER_JOHTO_CHUCK1", "TRAINER_JOHTO_CLAIR1", "TRAINER_JOHTO_RIVAL1_1_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_1_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_1_TOTODILE", "TRAINER_JOHTO_RIVAL1_2_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_2_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_2_TOTODILE", "TRAINER_JOHTO_RIVAL1_3_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_3_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_3_TOTODILE", "TRAINER_JOHTO_RIVAL1_4_CHIKORITA",
              "TRAINER_JOHTO_RIVAL1_4_CYNDAQUIL", "TRAINER_JOHTO_RIVAL1_4_TOTODILE", "TRAINER_JOHTO_GRUNTM_1",
              "TRAINER_JOHTO_GRUNTM_2", "TRAINER_JOHTO_GRUNTM_3", "TRAINER_JOHTO_GRUNTM_4",
              "TRAINER_JOHTO_GRUNTM_5", "TRAINER_JOHTO_GRUNTM_6", "TRAINER_JOHTO_GRUNTM_7",
              "TRAINER_JOHTO_GRUNTM_8", "TRAINER_JOHTO_GRUNTM_9", "TRAINER_JOHTO_GRUNTM_10",
              "TRAINER_JOHTO_GRUNTM_11", "TRAINER_JOHTO_GRUNTM_13", "TRAINER_JOHTO_GRUNTM_14",
              "TRAINER_JOHTO_GRUNTM_15", "TRAINER_JOHTO_GRUNTM_16", "TRAINER_JOHTO_GRUNTM_17",
              "TRAINER_JOHTO_GRUNTM_18", "TRAINER_JOHTO_GRUNTM_19", "TRAINER_JOHTO_GRUNTM_20",
              "TRAINER_JOHTO_GRUNTM_21", "TRAINER_JOHTO_GRUNTM_24", "TRAINER_JOHTO_GRUNTM_25",
              "TRAINER_JOHTO_GRUNTM_28", "TRAINER_JOHTO_GRUNTM_29", "TRAINER_JOHTO_EXECUTIVEM_1",
              "TRAINER_JOHTO_EXECUTIVEM_2", "TRAINER_JOHTO_EXECUTIVEM_3", "TRAINER_JOHTO_EXECUTIVEM_4",
              "TRAINER_JOHTO_EXECUTIVEF_1", "TRAINER_JOHTO_EXECUTIVEF_2", "TRAINER_JOHTO_SAGE_LI",
              "TRAINER_JOHTO_KIMONO_GIRL_NAOKO", "TRAINER_JOHTO_KIMONO_GIRL_SAYO", "TRAINER_JOHTO_KIMONO_GIRL_ZUKI",
              "TRAINER_JOHTO_KIMONO_GIRL_KUNI", "TRAINER_JOHTO_KIMONO_GIRL_MIKI", "TRAINER_JOHTO_GRUNTF_1",
              "TRAINER_JOHTO_GRUNTF_2", "TRAINER_JOHTO_GRUNTF_3", "TRAINER_JOHTO_GRUNTF_4",
              "TRAINER_JOHTO_GRUNTF_5", "TRAINER_JOHTO_MYSTICALMAN_EUSINE"}

-- The state a player brings through the League gate: as jbStart (Hoenn badges 1-5, Kanto
-- badges 1-7, the HMs, every Kanto trainer beaten), with the clock pinned to a Tuesday noon.
-- SHORTCUT: the strong party's move sets are chosen so every story battle can be won with the
-- lead's first move (ICE BEAM: nothing is immune to it).
function je2eArrive()
    ke2eActive = true
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_ICE_BEAM, C.MOVE_CUT, C.MOVE_FLASH, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_MEW, 100, C.MOVE_SURF, C.MOVE_STRENGTH, C.MOVE_WATERFALL, C.MOVE_ROCK_SMASH)
    ktrSetBattleStyle()
    repel()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    kantobadges(7)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07)
    kjtBeatAll()
    keBeatKantoTrainers()
    for _, name in ipairs(je2eFought) do clearflag(ktrFlag(kjtId(name))) end
    kclkSet(2, 12)
end

-- Walks to a map (and tile) with the Kanto router, playing out whatever interrupts, and
-- fails the run at once if it cannot: everything after would only fail the same way.
function je2eTo(target, x, y, what)
    ke2eSurf = surfing() -- a walk that starts on the water has to route over water
    local ok = ke2eTo(target, x, y)
    if not expect(ok and ke2eHere() == target, what or ("walked to " .. target)) then
        je2eShot("lost")
        for i = math.max(1, #ke2eLog - 12), #ke2eLog do log("  " .. ke2eLog[i]) end
        error("cannot go on; " .. where())
    end
end

-- Talks to the object at (nx, ny), screenshots the first box, reads to the end.
function je2eTalk(nx, ny, name, what)
    local ok = ke2eTalk(nx, ny)
    expect(ok, what .. " opened a message (" .. where() .. ")")
    if ok then wait(40); if name then je2eShot(name) end; ke2eRead() end
    return ok
end

-- Waits for a scene to have control, screenshots it, plays it out. Returns battles fought.
function je2eScene(name, what)
    local before = ke2eBattles or 0
    wait(30)
    expect(not ke2eControl(), what .. " took over (" .. where() .. ")")
    if name then je2eShot(name) end
    ke2eAdvance()
    return (ke2eBattles or 0) - before
end

-- Plays a scene until its battle is on screen, screenshots it, then finishes the scene.
function je2eBattle(name, what)
    local before = ke2eBattles or 0
    for _ = 1, 200 do
        if ktrInBattle() then break end
        hold(KEY.A, 4); wait(16)
    end
    if not expect(ktrInBattle(), what .. ": the battle began") then error("no battle; " .. where()) end
    wait(300)
    local sp, lv = ktrEnemy(1)
    log(what .. ": enemy species " .. tostring(sp) .. " lv " .. tostring(lv))
    je2eShot(name)
    je2eFinish(what)
    return sp, lv
end

-- Plays a battle and its scene to the end. A long fight can faint the lead (a few leaders hit
-- hard); the party screen that follows is answered with the second Pokemon, MEW.
function je2eFinish(what)
    local menu = sym("CB2_UpdatePartyMenu") & ~1
    local calm = 0
    for _ = 1, 900 do
        if ke2eControl() then
            calm = calm + 1
            if calm > 3 then break end
            wait(30)
        else
            calm = 0
            if (emu:read32(SYM.gMain + 4) & ~1) == menu then
                log(what .. ": the lead fainted, sending out the next Pokemon")
                wait(30); hold(KEY.DOWN, 4); wait(20); hold(KEY.A, 4); wait(30); hold(KEY.A, 4); wait(60)
            else
                hold(KEY.A, 4); wait(16)
            end
        end
    end
    if not ke2eControl() then ke2eAdvance() end
end

-- Steps off the current tile and back, and expects no scene: for "it does not replay".
function je2eQuiet(what)
    wait(40)
    expect(ke2eControl(), what .. " (" .. where() .. ")")
end

function je2ePartyHas(species)
    for i = 1, ka1PartyCount() do
        if ja1Mon(i) == species then return true end
    end
    return false
end
