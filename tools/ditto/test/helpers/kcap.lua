-- Badge level cap (disobedience), src/battle_util.c. Tests run with the cap off (newgame);
-- kcapOn() turns it on. Command 18 (DITTO_TEST_LEVEL_CAP): 1 on, 0 off, 2 just read.
local function kcapCmd(mode)
    cmd(18, mode)
    local mb = SYM.gDittoTest
    return emu:read16(mb + 10), emu:read16(mb + 12), emu:read16(mb + 14) -- cap, disobeyed, checks
end

function kcapOn() return (kcapCmd(1)) end
function kcapRead() return kcapCmd(2) end
function kcapCap() return (kcapCmd(2)) end

-- Fights `turns` turns with one party Pokemon of `level` (four Splashes, against a sleeping
-- level 2 Magikarp, which can do nothing), then runs. Returns how many obedience checks were
-- made and how many came out disobedient. `tag` names the screenshots.
function kcapFight(tag, level, turns)
    cmd(7)
    givemon(C.SPECIES_BLISSEY, level, C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH, C.MOVE_SPLASH)
    kcapOn() -- also zeroes the counters
    SYM_BCF = sym("gBattlerControllerFuncs")
    cmd(14, C.SPECIES_MAGIKARP, 2, 0)
    local counter, shots, last = sym("gDittoTestDisobeyed"), 0, 0
    for turn = 1, turns do
        if not kitmWaitBattleMenu() then expect(false, tag .. ": battle menu on turn " .. turn); break end
        hold(KEY.A, 4); wait(30) -- FIGHT
        hold(KEY.A, 4)           -- the first move
        for _ = 1, 20 do
            wait(4)
            local n = emu:read16(counter)
            if n ~= last then
                last = n
                if shots < 3 then shots = shots + 1; wait(100); shot(tag .. "_disobeyed_" .. shots) end
                break
            end
        end
    end
    expect(kitmWaitBattleMenu(), tag .. ": still in the battle after " .. turns .. " turns")
    shot(tag .. "_end")
    press(KEY.RIGHT, 1, 16); press(KEY.DOWN, 1, 16) -- RUN
    hold(KEY.A, 4)
    for _ = 1, 100 do
        wait(20)
        if emu:read8(SYM.gMain + 0x439) & 2 == 0 then break end
        hold(KEY.A, 2)
    end
    wait(120)
    local _, disobeyed, checks = kcapRead()
    log(string.format("%s: level %d, cap %d: %d of %d disobeyed", tag, level, kcapCap(), disobeyed, checks))
    return disobeyed, checks
end

-- Under, at and just above the cap, then far above, with the story flags already set.
function kcapStep(tag, cap)
    expect(kcapOn() == cap, tag .. ": cap is " .. cap .. ", got " .. kcapCap())
    local d, n = kcapFight(tag .. "_under", cap - 1, 8)
    expect(n >= 6 and d == 0, tag .. ": one under the cap never disobeys (" .. d .. "/" .. n .. ")")
    d, n = kcapFight(tag .. "_at", cap, 25)
    expect(n >= 20 and d == 0, tag .. ": at the cap never disobeys (" .. d .. "/" .. n .. ")")
    d, n = kcapFight(tag .. "_above", cap + 1, 20)
    expect(n >= 8 and d > 0 and d < n, tag .. ": one above the cap sometimes disobeys (" .. d .. "/" .. n .. ")")
end
