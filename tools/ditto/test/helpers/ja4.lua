-- Helpers for area 4 of the Johto scripting (Ecruteak, Burned Tower, Routes 37-39): tests/ja4_*.lua.
-- Names start with "ja4" so they cannot clash with the other helper files. They lean on
-- helpers/kjt.lua (kjt*), kanto_trainers.lua (ktr*), kanto_events.lua (ke*), kclk.lua (kclk*) and
-- hoenn.lua (advance).

-- A new game with one level-100 lead, Johto's trainers beaten (so walking meets nobody) except the
-- ones a test fights, no wild Pokemon, battle style SET, the badges the player holds on arrival.
function ja4Ready()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_FLAMETHROWER, C.MOVE_EARTHQUAKE, C.MOVE_PSYCHIC)
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05) -- a field move needs its HM in the bag
    kjtBeatAll()
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_MORTY1")))
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE02_GET); setflag(C.FLAG_BADGE03_GET)
    setflag(C.FLAG_BADGE04_GET); setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)
    repel()
    ktrSetBattleStyle()
end

-- How many of an item are in the key items pocket / in every pocket the helpers know.
function ja4KeyCount(item) return ka2KeyItemCount(item) end
function ja4Count(item) return keBagCount(item) + ka2KeyItemCount(item) + hmcount(item) end

-- The text of the message box open now, "\n" joined into " / ", or "".
function ja4Msg() return keMessage():gsub("\n", " / ") end

-- True if an object is drawn at (x, y) on the current map.
function ja4Here(x, y) return keObjectAt(x, y) ~= nil end

-- Talks to the object at (x, y): warps beside it, faces it and presses A.
function ja4TalkFrom(mapConst, x, y, dir)
    warp(mapConst, x, y)
    face(dir); interact()
end

-- Presses A through a scripted intro until a battle starts, then wins it. True if won.
function ja4FightThrough(limit)
    if not ka2ToBattle(limit or 200) then return false end
    return ktrWinBattle(300)
end

-- Presses A through text (answering YES at yes/no boxes) until the player has control again.
-- Returns every distinct message seen, joined by " | ". `snap` names a screenshot taken at message 1.
function ja4Read(snap, limit)
    local seen, last = {}, nil
    wait(30)
    if snap then wait(120); shot(snap) end
    for _ = 1, (limit or 60) do
        local m = ja4Msg()
        if m ~= last then seen[#seen + 1] = m; last = m end
        if hascontrol() then break end
        wait(60); hold(KEY.A, 4); wait(30)
    end
    return table.concat(seen, " | ")
end

-- Presses A in front and reads the whole talk.
function ja4Talk(snap, limit) hold(KEY.A, 4); wait(40); return ja4Read(snap, limit) end

function ja4Has(s, part) return s:find(part, 1, true) ~= nil end
