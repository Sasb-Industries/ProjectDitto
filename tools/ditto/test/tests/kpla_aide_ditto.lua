-- The aide on Route 15 (Sasha, 2026-12-30): at 50 species an EGG, even in a save that had his old EXP. SHARE.
-- It hatches into a DITTO with every IV 24 or better, he explains it when shown, and its young have three IVs
-- of 27 or better and none under 16. A wild DITTO's young stay as they were.
MAX_FRAMES = 60 * 60 * 20
local function talk(name)
    talkto(5, 5)
    local all, last, n = "", "", 0
    for _ = 1, 80 do
        wait(110)
        local m = kincText()
        if m ~= last then all = all .. m .. " | "; last = m end
        n = n + 1; if name then shot(name .. "_" .. n) end
        if hascontrol() then break end
        hold(KEY.B, 4)
    end
    expect(hascontrol(), "the conversation ends (" .. where() .. ")")
    return all
end
local function has(t, s) expect(t:find(s, 1, true) ~= nil, "says '" .. s .. "'" .. (t:find(s, 1, true) and "" or " [" .. t .. "]")) end
local function lowest(iv) local m = 31; for _, v in ipairs(iv) do m = math.min(m, v) end; return m end
local function strong(iv) local n = 0; for _, v in ipairs(iv) do if v >= 27 then n = n + 1 end end; return n end

test(function()
    newgame(); ka5FastText()
    setflag(C.FLAG_SYS_POKEMON_GET); setflag(C.FLAG_KANTO_GOT_EXP_SHARE_FROM_OAKS_AIDE)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC); repel()
    ka5SetCaught(50)
    warp(C.MAP_ROUTE15_WEST_ENTRANCE_2F, 6, 7)
    talkto(5, 5); ka5PagesThenAnswer(5, true)
    for i = 1, 60 do
        wait(110); shot("kpla_aide_gives_" .. i)
        if hascontrol() then break end
        hold(KEY.B, 4)
    end
    expect(flag(C.FLAG_DITTO_GOT_AIDE_DITTO_EGG) and kincParty() == 2, "an EGG in the party")
    expect(kincIsEgg(kincMon(2)) and kincSpecies(kincMon(2)) == C.SPECIES_DITTO, "it is a DITTO's")
    local iv = kmstIVs(1)
    expect(lowest(iv) >= 24, "every IV 24 or better: " .. table.concat(iv, " "))
    has(talk("kpla_aide_bring"), "Bring me what was inside")
    expect(kincParty() == 2, "only one EGG")

    -- hatch it for real
    kincSetCycles(kincMon(2), 0)
    emu:write8(emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestStepCounterOffset")), 250)
    for _ = 1, 40 do
        if not kincIsEgg(kincMon(2)) then break end
        if hascontrol() then step(KEY.LEFT); step(KEY.RIGHT) else hold(KEY.B, 4); wait(30) end
    end
    for _ = 1, 80 do if hascontrol() then break end; hold(KEY.B, 4); wait(60) end
    expect(not kincIsEgg(kincMon(2)) and kincSpecies(kincMon(2)) == C.SPECIES_DITTO, "it hatched")
    expect(table.concat(kmstIVs(1), " ") == table.concat(iv, " "), "with the same IVs")
    warp(C.MAP_ROUTE15_WEST_ENTRANCE_2F, 6, 7)
    local t = talk("kpla_aide_explains")
    has(t, "So it was a DITTO"); has(t, "27 or better"); has(t, "ROUTE 117"); has(t, "Only this one")

    -- its young, then a wild DITTO's, from Route 117's man
    local ditto = {}
    for i = 0, 76, 4 do ditto[i] = emu:read32(kincMon(2) + i) end
    local function young(marked)
        kincDaycareEgg()
        local base = emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestDaycareOffset"))
        if marked then for i, v in pairs(ditto) do emu:write32(base + i, v) end end
        clearparty(); givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
        warp(C.MAP_ROUTE117, 47, 7); wait(40)
        kincTalk(KEY.UP, "aide")
        expect(kincParty() == 2 and kincSpecies(kincMon(2)) == C.SPECIES_PIDGEY, "a PIDGEY EGG")
        return kmstIVs(1)
    end
    for _ = 1, 6 do
        local y = young(true)
        expect(strong(y) >= 3 and lowest(y) >= 16, "the aide's DITTO's young: " .. table.concat(y, " "))
    end
    local low = false
    for _ = 1, 4 do
        local y = young(false); log("a wild DITTO's young: " .. table.concat(y, " "))
        if lowest(y) < 16 then low = true end
    end
    expect(low, "a wild DITTO's young have no such floor")
end)
