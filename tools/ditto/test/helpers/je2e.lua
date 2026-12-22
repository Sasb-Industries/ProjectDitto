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
-- story ones the playthrough fights.
je2eFought = {"TRAINER_JOHTO_RIVAL1_1_CHIKORITA", "TRAINER_JOHTO_RIVAL1_1_CYNDAQUIL",
              "TRAINER_JOHTO_RIVAL1_1_TOTODILE", "TRAINER_JOHTO_SAGE_LI", "TRAINER_JOHTO_FALKNER1"}

-- The state a player brings through the League gate (jbStart), with the story battles left
-- unbeaten and the clock pinned to a Tuesday noon.
function je2eArrive()
    ke2eActive = true
    jbStart()
    for _, name in ipairs(je2eFought) do clearflag(ktrFlag(kjtId(name))) end
    kclkSet(2, 12)
end

-- Walks to a map (and tile) with the Kanto router, playing out whatever interrupts, and
-- fails the run at once if it cannot: everything after would only fail the same way.
function je2eTo(target, x, y, what)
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
    ke2eAdvance()
    return sp, lv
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
