-- Kanto's wild Pokemon (tools/ditto/import_frlg_wild.py): walking in Route 1's grass and
-- on Mt. Moon's cave floor, and surfing on Route 21 North, start wild battles whose species
-- and level fit those maps' tables in src/data/wild_encounters.json; running away gives
-- control back.
local function battle(place, label, kind)
    local species, level = kwildEnemy()
    local ok, desc = kwildFits(kwildTable(label, kind), species, level)
    expect(ok, place .. ": the wild Pokemon fits " .. label .. " " .. kind .. " (" .. desc .. ")")
    wait(400) -- the intro and "Wild X appeared!" finish; the action menu is up
    shot("kanto_wild_" .. label:sub(8):lower() .. "_" .. kind)
    expect(fleebattle(), place .. ": ran away and got control back (" .. where() .. ")")
end

test(function()
    newgame()
    kclkSet(3, 12) -- noon: at night these maps use another table
    -- fast enough to always escape; knows Surf for the water half
    giveitem(C.ITEM_HM03)
    givemon(C.SPECIES_LAPRAS, 100, C.MOVE_SURF)
    setflag(C.FLAG_BADGE05_GET)

    expect(#kwildTable("gKanto_Route1", "land_mons") == 12, "Route 1 has a 12-slot land table")
    warp(C.MAP_ROUTE1, 12, 7)
    expect(kwildPace(11, 20, 400), "Route 1: a wild battle started in the grass (" .. where() .. ")")
    if kwildInBattle() then battle("Route 1", "gKanto_Route1", "land_mons") end
    expect(at(C.MAP_ROUTE1), "still on Route 1 (" .. where() .. ")")

    -- cave floors: FireRed marks them with an encounter-type attribute that import_frlg.py
    -- turns into Emerald's MB_CAVE
    warp(C.MAP_MT_MOON_1F, 20, 7)
    expect(kwildPace(19, 22, 400), "Mt. Moon 1F: a wild battle started on the cave floor (" .. where() .. ")")
    if kwildInBattle() then battle("Mt. Moon 1F", "gKanto_MtMoon_1F", "land_mons") end

    -- as in kanto_sea_link.lua: surf off Pallet Town's south shore onto Route 21 North
    warp(C.MAP_PALLET_TOWN, 8, 15)
    repel() -- no battle before the open water
    expect(goany(8, 19) and surfing(), "Pallet Town: surfed onto the water (" .. where() .. ")")
    step(KEY.DOWN); wait(30)
    expect(at(C.MAP_ROUTE21_NORTH) and goany(8, 18), "Route 21 North: surfed into open water (" .. where() .. ")")
    setvar(C.VAR_REPEL_STEP_COUNT, 0)
    -- the emulator is deterministic, so this test's random numbers depend on the ROM's
    -- timing; a few frames' wait picks a sequence in which pacing finds a water battle
    wait(5)
    expect(kwildPace(8, 14, 400), "Route 21 North: a wild battle started on the water (" .. where() .. ")")
    if kwildInBattle() then battle("Route 21 North", "gKanto_Route21_North", "water_mons") end
    expect(surfing() and at(C.MAP_ROUTE21_NORTH), "still surfing on Route 21 North (" .. where() .. ")")
end)
