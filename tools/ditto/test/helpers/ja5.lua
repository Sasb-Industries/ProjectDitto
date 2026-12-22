-- Helpers for area 5 of the Johto scripting (Olivine, Cianwood, Routes 40-41): tests/ja5_*.lua.
-- Names start with "ja5" so they cannot clash with the other helper files. They lean on
-- helpers/kjt.lua (kjt*), kanto_trainers.lua (ktr*), ka2.lua (ka2*) and hoenn.lua (advance).

-- Replaces the party with one level-100 Mewtwo whose first move is Flamethrower (strong against
-- Jasmine's steel team, and 15 PP is plenty); a second one is Earthquake.
function ja5Lead()
    clearparty()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_FLAMETHROWER, C.MOVE_EARTHQUAKE, C.MOVE_PSYCHIC)
end

-- A new game with one level-100 lead, Johto's trainers beaten (so walking meets nobody) except
-- the two gym leaders this area makes real, no wild Pokemon, battle style SET, Kanto's seven
-- badges and Hoenn's five (what the player holds on arrival).
function ja5Ready()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    ja5Lead()
    givemon(C.SPECIES_BLISSEY, 100, C.MOVE_SURF, C.MOVE_CUT, C.MOVE_STRENGTH, C.MOVE_FLASH)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05) -- a field move needs its HM in the bag
    kjtBeatAll()
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_JASMINE1")))
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_CHUCK1")))
    clearflag(ktrFlag(kjtId("TRAINER_JOHTO_MYSTICALMAN_EUSINE")))
    setflag(C.FLAG_BADGE01_GET); setflag(C.FLAG_BADGE02_GET); setflag(C.FLAG_BADGE03_GET)
    setflag(C.FLAG_BADGE04_GET); setflag(C.FLAG_BADGE05_GET)
    kantobadges(7)
    repel()
    ktrSetBattleStyle()
end

-- How many of an item are in the key items pocket (30 slots at SaveBlock1 + 0x5D8).
function ja5KeyCount(item) return ka2KeyItemCount(item) end

-- Total of an item over every bag pocket the helpers know.
function ja5Count(item) return keBagCount(item) + ka2KeyItemCount(item) + hmcount(item) end

-- Talks to the object at (x, y) from the tile beside it that the player is warped next to:
-- faces `dir` and presses A. For tests that put the player exactly where they want.
function ja5TalkFrom(x, y, dir)
    warp(map(), x, y)
    face(dir); interact()
end

-- Presses A through a scripted intro until a battle starts, then wins it. True if won.
function ja5FightThrough(limit)
    if not ka2ToBattle(limit or 200) then return false end
    return ktrWinBattle(300)
end

-- The text of the message box open now, "\n" joined, or "" (reads gStringVar4).
function ja5Msg() return keMessage():gsub("\n", " / ") end

-- True if an object is drawn at (x, y) on the current map.
function ja5Here(x, y) return keObjectAt(x, y) ~= nil end
