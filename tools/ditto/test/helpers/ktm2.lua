-- Helpers for the second round of TM and tutor tests (tests/ktm2_*.lua). Uses kitm.lua.
function ktm2Money(n)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    emu:write32(sb1 + 0x490, n ~ emu:read32(emu:read32(SYM.gSaveBlock2Ptr) + 0xAC))
end
-- A screenshot after the text has had time to print.
function ktm2Shot(name) wait(90); shot("ktm2_" .. name) end

-- Talks to the tutor at (x, y) and takes one lesson for party slot 1. Returns the line asking to
-- confirm it (nil if he offered no lesson) and whether the party menu opened.
-- `id` is the local id of a tutor who walks about.
function ktm2Lesson(map, x, y, tag, id)
    warp(map, x, y + 2); wait(30)
    local found
    if id then found = kextTalk(map, id, x, y) else found = talkto(x, y) end
    if not found then return nil, false end
    local confirm = nil
    for _ = 1, 16 do
        if kansInParty() then break end
        wait(60)
        local t = keMessage():gsub("%s+", " ")
        if not confirm and t:find("Is that okay") then confirm = t; shot(tag .. "_confirm") end
        hold(KEY.A, 4); wait(60)
        if hascontrol() then return confirm, false end
    end
    if not kansInParty() then return confirm, false end
    wait(60); hold(KEY.A, 4); wait(200)
    shot(tag .. "_learned")
    -- the tutor's lines after the lesson
    local spent = false
    for _ = 1, 40 do
        local t = keMessage():gsub("%s+", " ")
        if not spent and t:find("taught three times") then spent = true; wait(90); shot(tag .. "_spent") end
        if hascontrol() then break end
        hold(KEY.A, 4); wait(60)
    end
    return confirm, true, spent
end

-- Takes `from`..3 lessons at a tutor, then checks he offers no more.
function ktm2Three(map, x, y, species, move, tag, from, id)
    local words = {"only three times", "only twice more", "only once more"}
    for n = from or 1, 3 do
        cmd(7); givemon(species, 5, C.MOVE_SPLASH)
        expect(not kitmHasMove(0, move), tag .. ": not known before lesson " .. n)
        local confirm, taught, spent = ktm2Lesson(map, x, y, tag .. n, id)
        expect(taught and kitmHasMove(0, move), tag .. ": lesson " .. n .. " taught")
        expect(confirm and confirm:find(words[n]), tag .. ": line before lesson " .. n .. ": " .. tostring(confirm))
        expect(spent == (n == 3), tag .. ": spent line after lesson " .. n .. " is " .. tostring(spent))
    end
    cmd(7); givemon(species, 5, C.MOVE_SPLASH)
    local confirm, taught = ktm2Lesson(map, x, y, tag .. "4", id)
    expect(not confirm and not taught and not kitmHasMove(0, move), tag .. ": refuses a fourth")
    expect(hascontrol(), tag .. ": control back")
end

-- How many items stand above `item` in the open shop's list; nil if it is not sold.
function ktm2ShopPlace(item)
    local list = emu:read32(sym("sMartInfo") + 8)
    for n = 0, 39 do
        local id = emu:read16(list + n * 2)
        if id == item then return n end
        if id == 0 then return nil end
    end
end
