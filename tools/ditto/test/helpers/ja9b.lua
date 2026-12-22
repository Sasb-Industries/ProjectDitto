-- Helpers for the GS BALL and CELEBI chain tests (tests/ja9b_*.lua). Names start with "ja9b".
-- They lean on ja2.lua, ja9.lua, kanto_events.lua and kitm.lua.

function ja9bStart()
    ja2Start()
    ja2BeatMost()
    kjtBeatAll()
    for _, f in ipairs({C.FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, C.FLAG_JOHTO_A2_KURT_GAVE_LURE_BALL,
                        C.FLAG_JOHTO_A2_HERDED_FARFETCHD, C.FLAG_JOHTO_A2_GOT_CUT_GIFT}) do
        setflag(f)
    end
    clearflag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1)
    clearflag(C.FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_1)
end

function ja9bChain() return var(C.VAR_JOHTO_CELEBI_CHAIN) end

-- Reads a whole scene with A, returning every message joined. Screenshots each new page if asked.
function ja9bScene(name, limit)
    local seen, last, n = {}, "", 0
    for _ = 1, (limit or 40) do
        wait(70)
        if hascontrol() and n > 0 then break end
        local m = keMessage()
        if m ~= last and m ~= "" then
            seen[#seen + 1] = m; last = m; n = n + 1
        end
        if name then n = n + 0; shot(name .. "_" .. string.format("%02d", #seen)) end
        hold(KEY.A, 4)
    end
    return table.concat(seen, " || ")
end

-- Kurt's APRICORN menu works: a red one becomes a LEVEL BALL. Talks to the Kurt at (x, y) from
-- below (or from `from` = {x, y, dir}), pressing A through every line and YES.
function ja9bApricorn(x, y, when)
    local before = ja2Count(C.ITEM_LEVEL_BALL)
    giveitem(C.ITEM_RED_APRICORN, 1)
    expect(talkto(x, y), "reached KURT " .. when .. " (" .. where() .. ")")
    for _ = 1, 20 do
        wait(90)
        if hascontrol() then break end
        hold(KEY.A, 4)
    end
    expect(ja2Count(C.ITEM_LEVEL_BALL) == before + 1, "KURT made a LEVEL BALL " .. when)
end

-- A real save from the START menu, a reset and CONTINUE.
local function ja9bCb2() return emu:read32(sym("gMain") + 4) & ~1 end
function ja9bSaveContinue()
    local counter = emu:read32(sym("gSaveCounter"))
    hold(KEY.START, 4); wait(40)
    local list, n = sym("sCurrentStartMenuActions"), emu:read8(sym("sNumStartMenuActions"))
    local cur, want = emu:read8(sym("sStartMenuCursorPos")), nil
    for i = 0, n - 1 do if emu:read8(list + i) == 5 then want = i end end -- MENU_ACTION_SAVE
    expect(want ~= nil, "SAVE is in the START menu")
    press(KEY.DOWN, (want - cur) % n)
    hold(KEY.A, 4)
    -- Say yes to each question until the save counter moves. newgame() leaves the flash marked as
    -- another game's, whose overwrite question starts on NO: UP first.
    for _ = 1, 30 do
        wait(100)
        if emu:read32(sym("gSaveCounter")) ~= counter then break end
        press(KEY.UP, 1, 8); hold(KEY.A, 4)
    end
    expect(emu:read32(sym("gSaveCounter")) ~= counter, "the game saved")
    wait(240)
    for _ = 1, 12 do
        if hascontrol() then break end
        hold(KEY.B, 4); wait(60)
    end
    wait(120)
    shot("ja9b_before_reset_" .. (ja9bSaves or 0))
    emu:write32(SYM.gDittoTest, 0); emu:write16(SYM.gDittoTest + 4, 0)
    emu:reset(); wait(60)
    for _ = 1, 40 do
        if ja9bCb2() == (sym("CB2_MainMenu") & ~1) then break end
        hold(KEY.START, 4); wait(40)
    end
    wait(90); hold(KEY.A, 4)
    for _ = 1, 90 do
        wait(10)
        if ja9bCb2() == (sym("CB2_Overworld") & ~1) then break end
    end
    for _ = 1, 120 do if hascontrol() then break end; wait(10) end
    wait(30)
    ktrSetBattleStyle()
    kclkSet(2, 12)
    repel()
    ja9bSaves = (ja9bSaves or 0) + 1
    shot("ja9b_after_continue_" .. ja9bSaves)
    log("continued at " .. where() .. " chain " .. ja9bChain() .. " control " .. tostring(hascontrol()))
end

-- Fills the KEY ITEMS pocket to the brim; ja9bFreeKeySlot() opens one place again.
function ja9bFillKeyPocket()
    local items = sym("gItems")
    for id = 1, C.ITEMS_COUNT - 1 do
        if id ~= C.ITEM_GS_BALL and emu:read8(items + id * 44 + 26) == 5 and kitmCount("key", id) == 0 then
            giveitem(id, 1)
        end
    end
end
function ja9bFreeKeySlot()
    local slots = kitmSlots("key")
    local last = slots[#slots][1]
    local base = emu:read32(sym("gBagPockets") + 4 * 8)
    local cap = emu:read8(sym("gBagPockets") + 4 * 8 + 4)
    for i = 0, cap - 1 do
        if emu:read16(base + i * 4) == last then emu:write16(base + i * 4, 0); return end
    end
end

-- From the action menu: throws the MASTER BALL, which sits below KURT's LEVEL BALLs.
function ja9bCatch()
    for i = 5, 27 do emu:write8(sym("gBagPosition") + i, 0) end
    press(KEY.RIGHT, 1, 20)
    hold(KEY.A, 4); wait(90)
    press(KEY.RIGHT, 1, 24)
    press(KEY.DOWN, 1, 16)
    shot("ja9b_2_ball_chosen")
    hold(KEY.A, 4); wait(40)
    hold(KEY.A, 4); wait(60)
    for _ = 1, 120 do
        if not ktrInBattle() then break end
        hold(KEY.B, 4); wait(30) -- B: no nickname, and it pages the text
    end
end
