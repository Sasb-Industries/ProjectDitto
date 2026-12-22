-- Helpers for the Hoenn end-to-end playthrough (tests/he2e_*.lua). Names start with "he2e".
-- Walking and routing are helpers/ke2e.lua's; this adds Hoenn's own save-state chain and checks.
-- Run the whole series with `run.py he2e`.

function he2eSave(n)
    wait(30)
    local ok = emu:saveStateFile(OUT .. "/he2e_" .. n .. ".ss", 31)
    expect(ok, "saved the end state of part " .. n .. " (emulated frame " .. emu:currentFrame() .. ")")
end

function he2eLoad(n)
    MAX_FRAMES = 60 * 60 * 120
    ke2eActive = true
    local path = OUT .. "/he2e_" .. n .. ".ss"
    local f = io.open(path, "rb")
    if not f then error("no end state from part " .. n .. " (" .. path .. "); run the he2e files in order") end
    f:close()
    emu:loadStateFile(path, 31)
    wait(30)
    ktrSetBattleStyle()
end

function he2eShot(name) shot("he2e_" .. name) end

-- The badge flags held, as a string "12345" (Hoenn) for logging.
function he2eBadges()
    local s = ""
    for i = 1, 8 do
        if flag(C.FLAG_BADGE01_GET + i - 1) then s = s .. i end
    end
    return s
end

-- The respawn point (SaveBlock1 lastHealLocation: mapGroup, mapNum, x, y).
function he2eRespawn()
    local sb = emu:read32(SYM.gSaveBlock1Ptr) + 0x1C
    local x = emu:read16(sb + 4)
    local y = emu:read16(sb + 6)
    return (emu:read8(sb) << 8) | emu:read8(sb + 1), x, y
end

-- Party as "species:level ..." for the log.
function he2eParty()
    local t = {}
    for i = 1, ka1PartyCount() do
        local sp, lv = ka1PartySpecies(i)
        t[#t + 1] = tostring(sp) .. ":" .. tostring(lv)
    end
    return table.concat(t, " ")
end

-- Logs the state checked at the end of each part.
function he2eState(tag)
    local m, x, y = he2eRespawn()
    log(string.format("%s: badges %s, party %s, at %s, respawn map %d.%d (%d,%d)",
        tag, he2eBadges(), he2eParty(), where(), m >> 8, m & 0xFF, x, y))
end

-- ke2eAdvance, but naming screens (a nickname, answered YES by A) keep their default name.
function he2eRun(limit)
    local n = 0
    while true do
        if ka1InNaming() then
            wait(60); hold(KEY.START, 4); wait(20); hold(KEY.A, 4); wait(200)
        elseif ke2eControl() then
            wait(60)
            if ke2eControl() and not ka1InNaming() then return n end
        elseif not (ke2eHook and ke2eHook()) then
            hold(KEY.A, 4); wait(16)
        end
        n = n + 1
        if n > (limit or 900) then shot("he2e_stuck"); error("scene never ended; " .. where()) end
    end
end

-- Test aid: writes move `move` into slot `m` (0-3) of party mon `i` (0-based), keeping the
-- substruct checksum right (as ke2eHeal does). Used so a lone starter wins its fights; the
-- real item/learnset path is not what this playthrough checks.
local HE2E_ORDERS = {"GAEM","GAME","GEAM","GEMA","GMAE","GMEA","AGEM","AGME","AEGM","AEMG","AMGE","AMEG",
                     "EGAM","EGMA","EAGM","EAMG","EMGA","EMAG","MGAE","MGEA","MAGE","MAEG","MEGA","MEAG"}
function he2eSetMove(i, m, move)
    local p = sym("gPlayerParty") + i * 100
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    local key = personality ~ otId
    local a = p + 0x20 + (HE2E_ORDERS[(personality % 24) + 1]:find("A", 1, true) - 1) * 12
    local off = (m // 2) * 4
    local old = emu:read32(a + off) ~ key
    local shift = (m % 2) * 16
    local new = (old & ~(0xFFFF << shift)) | (move << shift)
    emu:write32(a + off, new ~ key)
    local function sum16(x) return (x & 0xFFFF) + (x >> 16) end
    emu:write16(p + 0x1C, (emu:read16(p + 0x1C) - sum16(old) + sum16(new)) & 0xFFFF)
    ke2eHeal()
end

-- Errors if the player is back home without the test having walked there (a blackout).
function he2eNotHome(what)
    expect(map() ~= C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, what .. ": no blackout")
end

-- Mr. Stone's Match Call tutorial after the first PokeNav: the scripted start menu must have POKeNAV
-- chosen, then the player calls him. Set ke2eHook = he2ePokenavTutorial while leaving Devon.
function he2ePokenavTutorial()
    if ktrInBattle() or not menuopen() or not inscript("RustboroCity_EventScript_MatchCallTutorial") then return false end
    he2eShot("2_pokenav_menu")
    press(KEY.DOWN, 3, 20); press(KEY.A, 1, 120); he2eShot("2_pokenav_open")
    for i = 1, 14 do press(KEY.A, 1, 60) end
    he2eShot("2_pokenav_call")
    for i = 1, 14 do
        if overworld() then break end
        press(KEY.B, 1, 80)
    end
    return true
end

-- Talks to a wandering NPC (by local id), following him until the conversation starts.
function he2eChase(localId)
    for _ = 1, 8 do
        wait(20)
        local x, y = ka1Object(localId)
        if x and ke2eTalk(x, y) then return true end
    end
    return false
end

-- Briney's destination menu in Dewford starts on CANCEL: choose SLATEPORT (one up).
function he2eBrineySlateport()
    if not menuopen() or not inscript("DewfordTown_EventScript_Briney") then return false end
    press(KEY.UP, 1, 20); press(KEY.A, 1, 60)
    return true
end

-- Loads part n-1's save for the late parts: khrRun's battle aid (the lead is healed each turn) needs
-- the party lead to be able to hit anything.
function he2eLate(n)
    he2eLoad(n)
    ke2eAdvanceLimit = 2500
    repel()
end

-- The Kanto, Sevii and Johto story as a player has it on walking back into Hoenn (test aid).
function he2eKantoJohtoDone()
    for i = 1, 8 do setflag(C["FLAG_BADGE_KANTO_" .. i .. "_GET"]); setflag(C["FLAG_BADGE_JOHTO_" .. i .. "_GET"]) end
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_KANTO_STORY_SEVII_QUEST_DONE)
    setflag(C.FLAG_DITTO_RECEIVED_HM11)
    giveitem(C.ITEM_HM07); giveitem(C.ITEM_HM11)
end

function he2eCheck(what, cond)
    expect(cond, what .. " (" .. where() .. ")")
end

-- partymove() for a save with the Pokedex: START, down to POKéMON, then the same.
function he2ePartyMove(slot, index)
    hold(KEY.START, 4); wait(40)
    hold(KEY.DOWN, 4); wait(16)
    hold(KEY.A, 4); wait(100)
    for _ = 1, slot do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(50)
    for _ = 1, index + 1 do hold(KEY.DOWN, 4); wait(16) end
    hold(KEY.A, 4); wait(90)
end

-- Test aid: swaps party Pokemon a and b (0-based) in memory, so a sturdy one leads.
function he2eSwap(a, b)
    local p = sym("gPlayerParty")
    for i = 0, 99, 4 do
        local x, y = emu:read32(p + a * 100 + i), emu:read32(p + b * 100 + i)
        emu:write32(p + a * 100 + i, y); emu:write32(p + b * 100 + i, x)
    end
end

-- khrRun for double and multi battles: keeps both of the player's side (battlers 0 and 2, 0x58 bytes
-- each) alive and in PP, so no switch screen comes up. Test aid.
function he2eDouble(limit, yes)
    local battles, inb, calm = 0, false, 0
    for _ = 1, limit or 3000 do
        if (emu:read32(SYM.gMain + 4) & ~1) == (sym("CB2_UpdatePartyMenu") & ~1) and inb then
            -- a Pokemon fainted: pick the next one down
            hold(KEY.DOWN, 4); wait(16); hold(KEY.A, 4); wait(24); hold(KEY.A, 4); wait(60)
        elseif ktrInBattle() then
            if not inb then inb = true; battles = battles + 1 end
            for _, k in ipairs({0, 2}) do
                local m = sym("gBattleMons") + k * 0x58
                emu:write8(m + 0x24, 30)
                if emu:read16(m + 0x28) > 0 then emu:write16(m + 0x28, emu:read16(m + 0x2C)) end
            end
            hold(KEY.A, 4); wait(14); calm = 0
        else
            inb = false
            if hascontrol() then
                calm = calm + 1
                if calm >= 3 then return battles end
                wait(20)
            else
                calm = 0; hold(yes and KEY.A or KEY.B, 4); wait(14)
            end
        end
    end
    shot("he2e_double_stuck")
    error("never got control back")
end
