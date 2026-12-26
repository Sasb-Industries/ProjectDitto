-- The five species given wild spots, one encounter each, and a wild Clamperl holding an item.
local function enemyItem()
    local p = sym("gEnemyParty")
    local personality, otId = emu:read32(p), emu:read32(p + 4)
    local pos = { 0, 0, 0, 0, 0, 0, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3, 1, 1, 2, 3, 2, 3 }
    local g = pos[(personality % 24) + 1]
    return (emu:read32(p + 0x20 + g * 12) ~ (personality ~ otId)) >> 16
end

local function run()
    for _ = 1, 200 do
        if overworld() then break end
        hold(KEY.B, 4); wait(10); hold(KEY.DOWN, 4); hold(KEY.RIGHT, 4); hold(KEY.A, 4); wait(20)
    end
    wait(100)
end

local function hunt(map_, x, y, species, name, item)
    warp(map_, x, y)
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    local found = false
    for i = 1, 250 do
        if not kwildPace(x, x + 1) then break end
        wait(60)
        local sp, lvl = kwildEnemy()
        if sp == species and (not item or enemyItem() == item) then
            found = true
            wait(200)
            shot("khr_wild_" .. name)
            log(name .. " level " .. lvl .. " after " .. i .. " battles")
        end
        run()
        if found then break end
    end
    expect(found, name .. " met in the wild (" .. where() .. ")")
end

test(function()
    khrStart()
    kclkSet(3, 12) -- Route 102 has SURSKIT by day only
    hunt(C.MAP_ROUTE102, 6, 15, C.SPECIES_SURSKIT, "surskit")
    hunt(C.MAP_ROUTE117, 30, 18, C.SPECIES_ROSELIA, "roselia")
    hunt(C.MAP_ROUTE114, 31, 37, C.SPECIES_ZANGOOSE, "zangoose")
    hunt(C.MAP_METEOR_FALLS_1F_1R, 2, 20, C.SPECIES_LUNATONE, "lunatone")
    hunt(C.MAP_VICTORY_ROAD_1F, 7, 28, C.SPECIES_MEDITITE, "meditite")
    hunt(C.MAP_UNDERWATER_ROUTE124, 9, 31, C.SPECIES_CLAMPERL, "clamperl_tooth", C.ITEM_DEEP_SEA_TOOTH)
end)
