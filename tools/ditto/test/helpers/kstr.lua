-- Helpers for the starter gifts (tests/kstr_*.lua). Names start with "kstr".

-- Species, level and egg bit of the Pokemon stored at an address (party or box layout).
function kstrAt(p, party)
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    if personality == 0 and otId == 0 then return nil end
    local order = {0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3}
    local sp = (emu:read32(p + 0x20 + order[(personality % 24) + 1] * 12) ~ (personality ~ otId)) & 0xFFFF
    return {species = sp, egg = emu:read8(p + 0x13) & 4 ~= 0, level = party and emu:read8(p + 0x54) or nil}
end

function kstrMon(i) return kstrAt(sym("gPlayerParty") + (i - 1) * 100, true) end
function kstrCount() return emu:read8(sym("gPlayerPartyCount")) end

local function box(i) return emu:read32(sym("gPokemonStoragePtr")) + 4 + (i - 1) * 80 end
function kstrBox(i) return kstrAt(box(i), false) end

-- Fills every PC slot with a copy of party Pokemon 1 (or empties them all).
function kstrFillBoxes(empty)
    local p = sym("gPlayerParty")
    for w = 0, 19 do
        local v = empty and 0 or emu:read32(p + w * 4)
        for i = 1, 420 do emu:write32(box(i) + w * 4, v) end
    end
end

-- A full party: fill to six with level 5 fillers.
function kstrFillParty()
    while kstrCount() < 6 do givemon(C.SPECIES_ZIGZAGOON, 5) end
end

-- Talks to whatever is in front and waits for a YES/NO box, then answers it.
function kstrAnswer(yes, tag)
    interact()
    local asked = untilmenu(40)
    expect(asked, (tag or "gift") .. ": a YES/NO offer (" .. where() .. ")")
    if tag then shot(tag) end
    if yes then hold(KEY.A, 4) else hold(KEY.B, 4) end
    wait(60)
end

-- Stands below SILVER (local id 3, who wanders) and talks to him until he answers.
function kstrFindSilver()
    for _ = 1, 8 do
        local x, y = ka1Object(3)
        warp(C.MAP_DRAGONS_DEN_B1F, x, y + 1)
        local nx, ny = ka1Object(3)
        if nx == x and ny == y then face(KEY.UP); return end
    end
end

-- Clears the rest of a gift: every later YES/NO (the nickname) is answered NO.
function kstrFinish(tag)
    wait(120)
    if tag then shot(tag) end
    dismiss()
end

-- Walks left and right between two tiles until party slot i is no longer an egg.
function kstrHatch(i, tag)
    local dir = KEY.RIGHT
    local steps, shots = 0, 0
    while kstrMon(i).egg and steps < 9000 do
        if not step(dir) then
            dir = dir == KEY.RIGHT and KEY.LEFT or KEY.RIGHT
            if not step(dir) then break end
        end
        steps = steps + 1
        if steps % 64 == 0 and not hascontrol() then break end
    end
    -- the hatch scene; B also answers NO to the nickname
    for _ = 1, 300 do
        if not kstrMon(i).egg and hascontrol() then break end
        shots = shots + 1
        if shots % 8 == 0 and shots <= 48 then shot(tag .. "_scene" .. shots) end
        hold(KEY.B, 4); wait(40)
    end
    return steps
end

-- Kanto after Indigo, as the lab scene left it: the player's and the rival's balls taken.
function kstrKantoStart(choice)
    newgame()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC)
    setflag(C.FLAG_SYS_POKEMON_GET)
    setflag(C.FLAG_SYS_POKEDEX_GET)
    setvar(C.VAR_KANTO_STARTER, choice)
    setvar(C.VAR_KANTO_OAKS_LAB_SCENE, 6)
    setflag(C.FLAG_KANTO_HIDE_RIVAL_IN_LAB)
    local gone = {
        [C.KANTO_STARTER_BULBASAUR] = {C.FLAG_KANTO_HIDE_BULBASAUR_BALL, C.FLAG_KANTO_HIDE_CHARMANDER_BALL},
        [C.KANTO_STARTER_SQUIRTLE] = {C.FLAG_KANTO_HIDE_SQUIRTLE_BALL, C.FLAG_KANTO_HIDE_BULBASAUR_BALL},
        [C.KANTO_STARTER_CHARMANDER] = {C.FLAG_KANTO_HIDE_CHARMANDER_BALL, C.FLAG_KANTO_HIDE_SQUIRTLE_BALL},
    }
    for _, f in ipairs(gone[choice]) do setflag(f) end
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    repel()
end

-- Johto after Clair: the player's ball and SILVER's are gone from Elm's table.
function kstrJohtoStart(choice, weekday)
    ja8Ready(weekday or 2, 12)
    setflag(C.FLAG_BADGE_JOHTO_8_GET)
    setvar(C.VAR_JOHTO_STARTER, choice)
    setvar(C.VAR_JOHTO_A1_PROGRESS, 6)
    local balls = {
        [C.SPECIES_CHIKORITA] = {C.FLAG_JOHTO_HIDE_CHIKORITA_POKEBALL_IN_ELMS_LAB, C.FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB},
        [C.SPECIES_CYNDAQUIL] = {C.FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB, C.FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB},
        [C.SPECIES_TOTODILE] = {C.FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB, C.FLAG_JOHTO_HIDE_CHIKORITA_POKEBALL_IN_ELMS_LAB},
    }
    for _, f in ipairs(balls[choice]) do setflag(f) end
end

-- One Johto playthrough's end: SILVER's egg (NO, then later YES) and Elm's third starter.
-- full: nil, "party" (to the PC) or "boxes" (no room at all the first time).
function kstrJohtoRun(tag, choice, eggSpecies, thirdSpecies, full)
    kstrJohtoStart(choice, full == "party" and 4 or 2)
    if full then kstrFillParty() end
    if full == "boxes" then kstrFillBoxes() end
    local n = kstrCount()
    local function den(talk)
        warp(C.MAP_DRAGONS_DEN_B1F, 20, 25); wait(30)
        expect(ka1Object(3) ~= nil, tag .. ": SILVER is in the Den")
    end
    den(); kstrFindSilver()
    kstrAnswer(false, tag .. "_egg_offer"); kstrFinish()
    expect(kstrCount() == n and not flag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG), tag .. ": NO keeps the offer")
    den(); kstrFindSilver()
    kstrAnswer(true); kstrFinish(tag .. "_egg_yes")
    if full == "boxes" then
        expect(not flag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG), tag .. ": no room, offer open")
        kstrFillBoxes(true)
        den(); kstrFindSilver()
        kstrAnswer(true); kstrFinish(tag .. "_egg_room")
    end
    local egg = full and kstrBox(1) or kstrMon(n + 1)
    expect(egg and egg.egg and egg.species == eggSpecies, tag .. ": the right egg (" .. tostring(egg and egg.species) .. ")")
    expect(flag(C.FLAG_JOHTO_STORY_GOT_RIVAL_EGG), tag .. ": egg flag")
    den(); kstrFindSilver(); interact(); wait(120); shot(tag .. "_den_after"); dismiss()
    if full == "boxes" then kstrFillBoxes() end
    warp(C.MAP_ELMS_LAB, 5, 3); wait(30)
    face(KEY.UP); interact(); wait(60); shot(tag .. "_elm_offer"); dismiss()
    if full == "boxes" then
        expect(not flag(C.FLAG_JOHTO_A8_GOT_THIRD_STARTER), tag .. ": no room, Elm keeps it")
        kstrFillBoxes(true)
        face(KEY.UP); interact(); dismiss()
    end
    local third = full and kstrBox(full == "boxes" and 1 or 2) or kstrMon(n + 2)
    expect(third and third.species == thirdSpecies and not third.egg, tag .. ": Elm's third (" .. tostring(third and third.species) .. ")")
    expect(flag(C.FLAG_JOHTO_A8_GOT_THIRD_STARTER), tag .. ": third flag")
    face(KEY.UP); interact(); wait(60); shot(tag .. "_elm_after"); dismiss()
    expect(full or kstrCount() == n + 2, tag .. ": each once")
    shot(tag .. "_lab")
end
