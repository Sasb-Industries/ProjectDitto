-- Helpers for the area 2 tests (tests/ja2_*.lua): Azalea, Slowpoke Well, Ilex Forest, Route 32,
-- Union Cave, Ruins of Alph. Names start with "ja2".

-- A player as the Johto skeleton hands them over at the League gate: Hoenn badges 1-5, Kanto 1-7,
-- no Johto badge, the HMs, a level-100 lead whose first move is Psychic and which knows Cut, Surf and Rock Smash, and a
-- second mon with Strength, Flash and Waterfall, Repel, a Totodile starter, and NO Johto trainer beaten (a test marks
-- the ones it wants out of the way with kjtBeat or ja2BeatMost).
function ja2Start(starter)
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC, C.MOVE_CUT, C.MOVE_SURF, C.MOVE_ROCK_SMASH)
    givemon(C.SPECIES_MEW, 100, C.MOVE_STRENGTH, C.MOVE_FLASH, C.MOVE_WATERFALL)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04); giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07) -- a field move needs its HM in the bag
    ktrSetBattleStyle()
    repel()
    for _, f in ipairs({C.FLAG_BADGE01_GET, C.FLAG_BADGE02_GET, C.FLAG_BADGE03_GET, C.FLAG_BADGE04_GET, C.FLAG_BADGE05_GET}) do
        setflag(f)
    end
    kantobadges(7)
    giveitem(C.ITEM_HM01); giveitem(C.ITEM_HM02); giveitem(C.ITEM_HM03); giveitem(C.ITEM_HM04)
    giveitem(C.ITEM_HM05); giveitem(C.ITEM_HM06); giveitem(C.ITEM_HM07)
    setvar(C.VAR_JOHTO_STARTER, starter or C.SPECIES_TOTODILE)
    setflag(C.FLAG_JOHTO_A2_READS_A1_GOT_TOGEPI_EGG)
    keBeatKantoTrainers()
    kclkSet(2, 12)   -- pinned: Tuesday noon, so screenshots are daylight and no weekday event fires
end

-- Marks every Johto trainer beaten except the named ones.
local ja2Ids
function ja2TrainerIds()
    if not ja2Ids then
        ja2Ids = {}
        for line in io.lines(OUT .. "/../../include/constants/opponents_johto.h") do
            local n, v = line:match("^#define (TRAINER_JOHTO_[%w_]+)%s+(%d+)")
            if n then ja2Ids[n] = tonumber(v) end
        end
    end
    return ja2Ids
end

function ja2BeatMost(...)
    local keep = {}
    for _, n in ipairs({...}) do keep[kjtId(n)] = true end
    for _, id in pairs(ja2TrainerIds()) do
        if not keep[id] then setflag(ktrFlag(id)) end
    end
end

-- Presses A through open text until control returns, taking a screenshot of the first message if
-- `shotname` is given. Returns the first message's text.
function ja2Read(shotname, frames)
    wait(frames or 60)
    local text = keMessage()
    if shotname then shot(shotname) end
    dismiss()
    return text
end

-- Talks to the object at (x, y); returns the message text (closed afterwards).
function ja2Talk(x, y, shotname)
    local ok = talkto(x, y)
    expect(ok, "reached a tile beside (" .. x .. "," .. y .. ") (" .. where() .. ")")
    if not ok then return "" end
    return ja2Read(shotname)
end

function ja2Has(text, needle)
    return text:find(needle, 1, true) ~= nil
end

-- How many of an item are in the bag, all pockets.
function ja2Count(item)
    local n = 0
    for _, name in ipairs({"items", "key", "balls", "tmhm", "berries"}) do n = n + kitmCount(name, item) end
    return n
end

-- Walks to (x, y), faces `dir` and presses A; returns the first message (closed afterwards).
function ja2TalkFrom(x, y, dir, shotname)
    local ok = go(x, y, {replans = 12})
    expect(ok, "walked to (" .. x .. "," .. y .. ") (" .. where() .. ")")
    if not ok then return "" end
    face(dir); interact()
    return ja2Read(shotname)
end

-- Warps beside an object, faces it and talks; returns the first message (closed afterwards).
function ja2WarpTalk(mapConst, x, y, dir, shotname)
    warp(mapConst, x, y)
    wait(20)
    face(dir); interact()
    return ja2Read(shotname, 90)
end

-- Presses A through a whole conversation, returning every distinct message seen.
function ja2ReadAll(maxPages)
    local seen, last = {}, ""
    for _ = 1, (maxPages or 14) do
        wait(70)
        local m = keMessage()
        if m ~= last and m ~= "" then seen[#seen + 1] = m; last = m end
        if hascontrol() then break end
        hold(KEY.A, 4)
    end
    return table.concat(seen, " || ")
end
