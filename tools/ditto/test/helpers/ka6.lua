-- Helpers for the area 6 tests (tests/ka6_*.lua: Saffron, Silph Co., the Dojo, Sabrina).
-- Every helper file is loaded into every test, so these all start with "ka6".
-- Area 4's ka4Count, ka4Flag, ka4Lead, ka4Fight and ka4Metatile are reused.

-- True if the tile at (x, y) is impassable (the collision bits of the live map grid).
function ka6Solid(x, y)
    local v = keTile(x, y)
    return v ~= nil and ((v >> 10) & 3) ~= 0
end

-- Gives the CARD KEY the way the 5F item ball does: its pickup flag (what the doors check).
function ka6GiveCardKey()
    setflag(C.FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY)
end

-- Marks every Silph door open or closed (flags only; the floor must be re-entered).
function ka6SetDoorFlags(value)
    local names = {"2F_DOOR_1", "2F_DOOR_2", "3F_DOOR_1", "3F_DOOR_2", "4F_DOOR_1", "4F_DOOR_2",
                   "5F_DOOR_1", "5F_DOOR_2", "5F_DOOR_3", "6F_DOOR", "7F_DOOR_1", "7F_DOOR_2",
                   "7F_DOOR_3", "8F_DOOR", "9F_DOOR_1", "9F_DOOR_2", "9F_DOOR_3", "9F_DOOR_4",
                   "10F_DOOR", "11F_DOOR"}
    for _, n in ipairs(names) do
        local f = C["FLAG_KANTO_STORY_SILPH_" .. n]
        if value then setflag(f) else clearflag(f) end
    end
end

-- Walks next to the object at (nx, ny), faces it and presses A (like talkto, from below first).
function ka6Talk(nx, ny)
    return talkto(nx, ny)
end
