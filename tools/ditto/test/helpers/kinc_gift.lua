-- Helpers for the gift-egg tests (tests/kinc_6_gifts.lua, kinc_7_gifts_pc.lua). Names start with "kinc".

local DAYCARE = 13044        -- offsetof(struct SaveBlock1, daycare)
local DAYCARE_MON = 140      -- sizeof(struct DaycareMon)
local OFFSPRING = 280        -- offsetof(struct DayCare, offspringPersonality)

-- Six Pokemon in the party and an empty incubator.
function kincFullParty()
    for i = 0, 6 * 80 - 4, 4 do emu:write32(kincSlot(1) + i, 0) end
    clearparty()
    for _ = 1, 6 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
end

-- Puts DITTO and PIDGEY in the Day-Care with an egg waiting (set-up only).
function kincDaycareEgg()
    clearparty()
    givemon(C.SPECIES_DITTO, 20, C.MOVE_TRANSFORM)
    givemon(C.SPECIES_PIDGEY, 20, C.MOVE_TACKLE)
    local base = emu:read32(SYM.gSaveBlock1Ptr) + DAYCARE
    for n = 0, 1 do
        for i = 0, 76, 4 do emu:write32(base + n * DAYCARE_MON + i, emu:read32(kincMon(n + 1) + i)) end
    end
    emu:write32(base + OFFSPRING, 0x12345678)
    setflag(C.FLAG_PENDING_DAYCARE_EGG)
end

local function pcMon(box, i) return emu:read32(sym("gPokemonStoragePtr")) + 4 + (box * 30 + i) * 80 end

-- Eggs, and Pokemon of any kind, in the PC.
function kincPcCount()
    local mons, eggs = 0, 0
    for box = 0, 15 do
        for i = 0, 29 do
            local p = pcMon(box, i)
            if emu:read8(p + 19) & 2 ~= 0 then
                mons = mons + 1
                if kincIsEgg(p) then eggs = eggs + 1 end
            end
        end
    end
    return mons, eggs
end

-- Every PC box filled with copies of party Pokemon 1.
function kincFillPc()
    local mon = {}
    for i = 0, 76, 4 do mon[i] = emu:read32(kincMon(1) + i) end
    for box = 0, 15 do
        for i = 0, 29 do
            for j = 0, 76, 4 do emu:write32(pcMon(box, i) + j, mon[j]) end
        end
    end
end

-- Faces `dir`, presses A, and answers everything with A until control returns. Returns all the
-- text shown, and takes a screenshot of the first box holding each word in `shots`.
function kincTalk(dir, tag, shots)
    local seen, taken = {}, {}
    face(dir); interact()
    for _ = 1, 80 do
        if hascontrol() then break end
        wait(60)
        local text = kincText()
        if seen[#seen] ~= text then seen[#seen + 1] = text end
        for _, word in ipairs(shots or {}) do
            if not taken[word] and text:find(word, 1, true) then
                taken[word] = true
                wait(120)
                shot("kinc_" .. tag .. "_" .. word:gsub("%s", ""))
            end
        end
        if not hascontrol() then hold(KEY.A, 4); wait(30) end
    end
    return table.concat(seen, " | ")
end

-- Every giver: name, set-up, then where to stand and face.
function kincGivers()
    return {
        {name = "route117", daycare = true, map = C.MAP_ROUTE117, x = 47, y = 7, dir = KEY.UP,
         species = C.SPECIES_PIDGEY},
        {name = "route34", daycare = true, map = C.MAP_ROUTE_34, x = 15, y = 17, dir = KEY.UP,
         species = C.SPECIES_PIDGEY},
        {name = "fourisland", daycare = true, map = C.MAP_FOUR_ISLAND, x = 16, y = 14, dir = KEY.UP,
         species = C.SPECIES_PIDGEY, setup = function() setflag(C.FLAG_KANTO_STORY_FOUR_ISLAND_RIVAL) end},
        {name = "oddegg", map = C.MAP_DAY_CARE, x = 3, y = 3, dir = KEY.LEFT},
        {name = "lavaridge", map = C.MAP_LAVARIDGE_TOWN, x = 4, y = 8, dir = KEY.UP, species = C.SPECIES_WYNAUT},
        {name = "fiveisland", map = C.MAP_FIVE_ISLAND_WATER_LABYRINTH, x = 14, y = 12, dir = KEY.UP,
         species = C.SPECIES_TOGEPI, friend = true},
    }
end

-- Party as asked (and the giver's own set-up), standing in front of the giver.
function kincGiverReady(g)
    if g.daycare then
        kincDaycareEgg()
        for _ = kincParty() + 1, 6 do givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE) end
    else
        kincFullParty()
    end
    for i = 0, 6 * 80 - 4, 4 do emu:write32(kincSlot(1) + i, 0) end
    if g.friend then ksltFriend() end
    if g.setup then g.setup() end
    warp(g.map, g.x, g.y); wait(40)
end
