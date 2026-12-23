-- Helpers for the story-small tests (tests/ksml_*.lua). Names start with "ksml".

local function ksmlS8(a) local v = emu:read8(a); if v >= 128 then v = v - 256 end; return v end

-- Pins the real local clock (not the test override): `days` as VAR_DAYS counts them, via command 19.
function ksmlClock(days, hours, minutes) cmd(19, days, hours, minutes or 0) end

-- Sets the clock as a player would have it: the wall clock set, today already processed.
function ksmlStartClock(days, hours, minutes)
    setflag(C.FLAG_SYS_CLOCK_SET)
    setvar(C.VAR_DAYS, days)
    ksmlClock(days, hours, minutes)
end

-- Makes today the given weekday (0 = Sunday).
function ksmlWeekday(wanted)
    local _, now = kclkRead()
    setvar(C.VAR_DITTO_SLEPT_DAYS, (var(C.VAR_DITTO_SLEPT_DAYS) + wanted - now) % 7)
end

-- SaveBlock2's lastBerryTreeUpdate: days, hours, minutes.
function ksmlBerryTime()
    local sb = emu:read32(SYM.gSaveBlock2Ptr)
    return emu:read16(sb + 0xA0), ksmlS8(sb + 0xA2), ksmlS8(sb + 0xA3)
end

function ksmlSetGender(g) emu:write8(emu:read32(SYM.gSaveBlock2Ptr) + 8, g) end

-- Presses A at what is in front, answers YES to the bed's question and waits for the morning.
function ksmlSleep(shotName)
    hold(KEY.A, 4); wait(200)
    if shotName then shot(shotName .. "_ask") end
    hold(KEY.A, 4); wait(130)   -- second page (the question)
    if shotName then shot(shotName .. "_yesno") end
    hold(KEY.A, 4); wait(60)    -- YES
    if shotName then shot(shotName .. "_fade") end
    wait(500)
    if shotName then shot(shotName .. "_morning") end
    dismiss()
end

-- A at the bed, then close whatever it says.
function ksmlBedLine(shotName)
    hold(KEY.A, 4); wait(150)
    if shotName then shot(shotName) end
    return dismiss()
end

-- Wins the battle in progress with the lead's first move, keeping its HP and PP full.
function ksmlWin(limit)
    local mons = sym("gBattleMons")
    for i = 1, (limit or 600) do
        if not ktrInBattle() and hascontrol() then return true end
        if ktrInBattle() then
            emu:write8(mons + 0x24, 30)
            emu:write16(mons + 0x28, emu:read16(mons + 0x2C))
            emu:write32(mons + 0x4C, 0)
            emu:write16(sym("gDisableStructs") + 4, 0)
            -- a foe that heals itself for ever: the scene is under test, not the fight
            if i % 300 == 0 and emu:read16(mons + 0x58 + 0x28) > 1 then emu:write16(mons + 0x58 + 0x28, 1) end
        end
        hold(KEY.A, 4); wait(16)
    end
    return false
end
