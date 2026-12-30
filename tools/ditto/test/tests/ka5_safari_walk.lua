-- A paid Safari game, walked within its 600 steps: from the entrance counter through
-- the Center, East, North and West areas (FireRed's ledges only let you go from one area
-- to the next by those doors) to the item ball where FireRed has the GOLD TEETH (3 PP UPs here) and
-- the Secret House, whose prize is the GOLD TEETH.
-- The log gives the steps used.
local function hop(tx, ty, dir, dest, name)
    local ok = go(tx, ty, {replans = 80})
    expect(ok, name .. ": walked to the door at (" .. tx .. "," .. ty .. ") (" .. where() .. ")")
    expect(ok and pushwarp(dir) and at(dest), name .. ": through the door (" .. where() .. ")")
    return ok and at(dest)
end

test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    repel()
    keBeatKantoTrainers()
    givemon(C.SPECIES_MEWTWO, 100, C.MOVE_PSYCHIC) -- so REPEL holds
    ksafSetMoney(500)
    warp(C.MAP_FUCHSIA_CITY_SAFARI_ZONE_ENTRANCE, 4, 4)
    expect(ksafEnter(), "entrance: paid and in (" .. where() .. ")")
    shot("ka5_safari_walk_center")
    if not hop(42, 16, KEY.RIGHT, C.MAP_SAFARI_ZONE_EAST, "center to east") then return end
    shot("ka5_safari_walk_east")
    if not hop(9, 10, KEY.LEFT, C.MAP_KANTO_SAFARI_ZONE_NORTH, "east to north") then return end
    if not hop(11, 33, KEY.DOWN, C.MAP_SAFARI_ZONE_WEST, "north to west") then return end
    shot("ka5_safari_walk_west")
    local x0 = ksafSteps()
    expect(go(28, 15, {replans = 80}), "walked to the PP UPs (" .. where() .. ")")
    local teeth = 600 - ksafSteps()
    log("steps to the PP UPs: " .. teeth)
    face(KEY.UP); interact(); dismiss(100)
    if not hop(12, 8, KEY.UP, C.MAP_SAFARI_ZONE_SECRET_HOUSE, "west to the secret house") then return end
    log("steps to the SECRET HOUSE by way of the PP UPs: " .. 600 - ksafSteps())
    expect(ksafInGame() and ksafSteps() > 0, "both within one game, " .. ksafSteps() .. " steps to spare")
    expect(ka1BagCount(C.ITEM_PP_UP) == 3 and ka1BagCount(C.ITEM_GOLD_TEETH) == 0, "found 3 PP UPs outside, and no teeth")
    shot("ka5_safari_walk_secret_house")
    talkto(6, 5); dismiss(200)
    expect(ka1BagCount(C.ITEM_GOLD_TEETH) == 1, "the SECRET HOUSE's prize is the GOLD TEETH")
end)
