-- The Johto pass: scenes that branch on where the player stands, from the sides the older tests
-- do not use: curing AMPHY from above and from the left (JASMINE's other two ways out), and
-- EUSINE's goodbye under the BURNED TOWER from beside and above him.
local function cure(name, x, y, dir)
    setflag(C.FLAG_JOHTO_STORY_JASMINE_EXPLAINED_AMPHY)
    clearflag(C.FLAG_JOHTO_STORY_AMPHY_CURED)
    clearflag(C.FLAG_JOHTO_HIDE_OLIVINE_LIGHTHOUSE_JASMINE)
    giveitem(C.ITEM_SECRET_POTION)
    warp(C.MAP_OLIVINE_LIGHTHOUSE_1F, 10, 10); wait(20)
    warp(C.MAP_OLIVINE_LIGHTHOUSE_6F, x, y); wait(30)
    face(dir); interact(); wait(60)
    local i = 0
    for _ = 1, 100 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(30); i = i + 1
        if i % 3 == 0 then shot("jp4_cure_" .. name .. "_" .. i) end
    end
    expect(flag(C.FLAG_JOHTO_STORY_AMPHY_CURED) and hascontrol() and not ja5Here(8, 8), "cured from " .. name)
end

local function eusine(name, x, y, dir)
    clearflag(C.FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER)
    setflag(C.FLAG_JOHTO_STORY_BEASTS_RELEASED); setflag(C.FLAG_JOHTO_STORY_BURNED_TOWER_HOLE)
    warp(C.MAP_ECRUTEAK_CITY, 20, 21); wait(20)
    warp(C.MAP_BURNED_TOWER_B1F, x, y); wait(30)
    face(dir); interact(); wait(30)
    local i = 0
    for _ = 1, 60 do
        if hascontrol() then break end
        hold(KEY.A, 4); wait(30); i = i + 1
        if i % 2 == 0 then shot("jp4_eusine_" .. name .. "_" .. i) end
    end
    expect(flag(C.FLAG_JOHTO_HIDE_EUSINE_IN_BURNED_TOWER) and hascontrol(), "EUSINE leaves, asked from " .. name)
end

test(function()
    ja5Ready()
    cure("above", 8, 7, KEY.DOWN)
    cure("left", 7, 8, KEY.RIGHT)
    eusine("left", 9, 12, KEY.RIGHT)
    eusine("above", 10, 11, KEY.DOWN)
end)
