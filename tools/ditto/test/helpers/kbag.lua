-- Helpers for the bag tests (tests/kbag_*.lua): sorting and overflow to the item PC.

-- The item PC's slots: { {id, qty}, ... }. PC quantities are not encrypted.
function kbagPC()
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    local out = {}
    for i = 0, 49 do
        local a = sb1 + 0x498 + i * 4
        local id = emu:read16(a)
        if id ~= 0 then out[#out + 1] = {id, emu:read16(a + 2)} end
    end
    return out
end

function kbagPCCount(item)
    for _, s in ipairs(kbagPC()) do if s[1] == item then return s[2] end end
    return 0
end

-- The ids of a bag pocket in slot order, as one string, for comparing.
function kbagOrder(name)
    local ids = {}
    for _, s in ipairs(kitmSlots(name)) do ids[#ids + 1] = s[1] end
    return table.concat(ids, ",")
end

-- Fills the Items pocket (30 slots) with things no test here picks up or buys.
function kbagFillItems()
    local id = C.ITEM_HP_UP
    while #kitmSlots("items") < 30 do
        giveitem(id, 1)
        id = id + 1
        if id > C.ITEM_HP_UP + 150 then error("could not fill the Items pocket") end
    end
end

-- Fills all 50 slots of the item PC (writes them directly).
function kbagFillPC(item)
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    for i = 0, 49 do
        local a = sb1 + 0x498 + i * 4
        emu:write16(a, item); emu:write16(a + 2, 999)
    end
end

-- Presses A through a script's text, taking a picture of each page, until the player has
-- control again. Returns the text of every page joined together.
function kbagRead(prefix)
    local seen = {}
    hold(KEY.A, 4)
    for page = 1, 10 do
        wait(170)
        shot(prefix .. "_" .. page)
        seen[#seen + 1] = keMessage()
        if hascontrol() then break end
        hold(KEY.A, 4)
        wait(20)
        if hascontrol() then break end
    end
    return (table.concat(seen, " / "):gsub("\n", " "))
end
