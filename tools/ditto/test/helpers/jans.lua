-- Helpers for the tests of Sasha's Johto answers of 2026-12-21 (tests/jans_*.lua). Every name starts
-- with "jans". They lean on ja9.lua.

local JANS_KEYS = {U = KEY.UP, D = KEY.DOWN, L = KEY.LEFT, R = KEY.RIGHT}
function jansKeys(s)
    for k in s:gmatch(".") do
        step(JANS_KEYS[k]); wait(10)
    end
    wait(30)
end

-- Facing a static Pokemon: talk, wait for the battle and check it.
function jansMeet(species, level, name)
    interact()
    ja9ToBattle()
    local sp, lvl = ktrEnemy(1)
    expect(sp == species and lvl == level, name .. " Lv " .. level .. " (" .. tostring(sp) .. " " .. tostring(lvl) .. ")")
    shot("jans_" .. name .. "_battle")
end

