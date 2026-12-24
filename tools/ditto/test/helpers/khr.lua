-- Helpers for the Hoenn-return tests (khr_*). Names start with khr.

-- A new game as a player is when they walk back into Hoenn on leg 5: badges 1-5, the Kanto and Johto
-- moves, and a strong party (level 100 Kyogre and Rayquaza so every fight ends). Only the party and the
-- badge flags are set up; story flags and vars are what a new game gives, plus what each test sets.
function khrStart()
    newgame()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET,
                        C.FLAG_BADGE05_GET, C.FLAG_SYS_POKEMON_GET, C.FLAG_SYS_POKEDEX_GET, C.FLAG_SYS_B_DASH,
                        C.FLAG_DITTO_EAST_HOENN_OPEN, C.FLAG_DITTO_RETURNED_TO_HOENN, C.FLAG_DITTO_SEA_LINK_VISITED}) do
        setflag(f)
    end
    ktrSetBattleStyle()
    givemon(C.SPECIES_KYOGRE, 100, C.MOVE_SURF, C.MOVE_WATERFALL, C.MOVE_DIVE, C.MOVE_STRENGTH)
    givemon(C.SPECIES_RAYQUAZA, 100, C.MOVE_DRAGON_CLAW, C.MOVE_FLY, C.MOVE_CUT, C.MOVE_ROCK_SMASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag (Steven gives HM08)
    repel()
end

-- The lead is topped up (PP and HP) each turn, so these tests show the story steps, not the difficulty.
-- Plays whatever is running (dialogue, battles) until the player has control, pressing A in battle and
-- B outside it (B advances text and answers NO, e.g. to nicknames). Returns how many battles it fought.
function khrRun(limit, yes)
    local battles, inb, calm, fainted = 0, false, 0, 0
    for i = 1, (limit or 1800) do
        if ktrInBattle() then
            if not inb then inb = true; battles = battles + 1 end
            -- keep the lead's first move from running out of PP (gBattleMons[0].pp[0], offset 0x24)
            emu:write8(sym("gBattleMons") + 0x24, 30)
            local m = sym("gBattleMons")
            if emu:read16(m + 0x28) > 0 then -- and healthy, hard to hurt and not confused
                fainted = 0
                emu:write16(m + 0x28, emu:read16(m + 0x2C))
                emu:write16(m + 0x04, 999); emu:write16(m + 0x0A, 999)
            else
                fainted = fainted + 1
                if fainted % 15 == 0 then hold(KEY.DOWN, 4); wait(16) end -- "Choose a POKeMON."
            end
            emu:write32(m + 0x50, emu:read32(m + 0x50) & 0x7FFFFFF8) -- no Torment: it only ever picks move 1
            hold(KEY.A, 4); wait(14)
            calm = 0
        else
            inb = false
            if hascontrol() then
                calm = calm + 1
                if calm >= 3 then return battles end
                wait(20)
            else
                calm = 0
                hold(yes and KEY.A or KEY.B, 4); wait(14)
            end
        end
    end
    log("khrRun gave up at " .. where()); shot("khr_stuck")
    error("never got control back")
end

-- Steps `dir` until a script takes over, then plays it out.
function khrStepInto(dir, n)
    for _ = 1, (n or 3) do
        step(dir)
        if not hascontrol() then break end
    end
    return khrRun()
end

-- Walks next to the object and talks, fighting trainers that stop the player on the way, until cond().
function khrTalk(nx, ny, cond)
    for _ = 1, 8 do
        if cond() then return true end
        if talkto(nx, ny) then khrRun() else khrRun() end
        if cond() then return true end
    end
    return cond()
end

function khrShot(name) wait(60); shot("khr_" .. name) end
