-- The Hoenn-Kanto sea link, played eastward (the way home): Pallet Town -> Route 21
-- North -> Tidal Isle -> Tidal Hollow (West, Hall, East) -> Route 135 -> Route 106.
test(function()
    newgame()
    fieldparty(); repel()
    setflag(C.FLAG_BADGE05_GET)
    beaten("TRAINER_DOUGLAS", "TRAINER_KYLA", "TRAINER_ELLIOT_1", "TRAINER_NED",
        "TRAINER_DITTO_TIDAL_SAILOR", "TRAINER_DITTO_TIDAL_POKEMANIAC")

    -- Pallet Town's pond leads south onto Route 21.
    warp(C.MAP_PALLET_TOWN, 8, 16)
    expect(startSurf(KEY.DOWN), "Surf starts at Pallet Town's pond (" .. where() .. ")")
    expect(go(8, 19), "surf to the bottom of Pallet Town (" .. where() .. ")")
    expect(cross(KEY.DOWN) and at(C.MAP_ROUTE21_NORTH, 8, 0), "surf south into Route 21 North at (8,0) (" .. where() .. ")")
    expect(go(0, 32), "surf to Route 21's west edge (" .. where() .. ")")
    expect(cross(KEY.LEFT) and at(C.MAP_ROUTE21_TIDAL_ISLE, 19, 10), "surf west into the Tidal Isle at (19,10) (" .. where() .. ")")
    shot("sealink_e_01_isle_from_east")

    -- Into the cave mouth.
    expect(go(15, 10) and not surfing(), "land on the Tidal Isle beach (" .. where() .. ")")
    expect(go(9, 13), "walk below the cave mouth (" .. where() .. ")")
    local m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_WEST, 7, 16), "the cave mouth leads into Tidal Hollow West at (7,16) (" .. where() .. ")")
    shot("sealink_e_02_west_arrive")

    -- Tidal Hollow West, eastward.
    expect(go(10, 15) and startSurf(KEY.RIGHT), "Surf starts in Tidal Hollow West (" .. where() .. ")")
    expect(go(20, 15) and not surfing(), "surf to the east shore and land (" .. where() .. ")")
    expect(go(23, 16), "walk onto the exit at (23,16) (" .. where() .. ")")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_HALL), "the exit leads into the Hall (" .. where() .. ")")
    shot("sealink_e_03_hall_arrive")
    local x, y = pos()
    local _, coll = tile(x, y)
    expect(coll == 0 and y <= 3, "and the player stands on a walkable tile by the passage (" .. where() .. ")")

    -- Tidal Hollow Hall, south-east.
    expect(go(6, 7) and startSurf(KEY.RIGHT), "Surf starts in the Hall's north-west pocket (" .. where() .. ")")
    expect(go(9, 18) and not surfing(), "surf south and land (" .. where() .. ")")
    expect(go(11, 22), "walk onto the exit at (11,22) (" .. where() .. ")")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_EAST), "the exit leads into Tidal Hollow East (" .. where() .. ")")
    shot("sealink_e_04_east_arrive")
    x, y = pos(); _, coll = tile(x, y)
    expect(coll == 0 and y <= 3, "and the player stands on a walkable tile by the passage (" .. where() .. ")")

    -- Tidal Hollow East, out to Route 135.
    expect(go(4, 5) and startSurf(KEY.RIGHT), "Surf starts in Tidal Hollow East (" .. where() .. ")")
    expect(go(16, 18) and not surfing(), "surf south and land (" .. where() .. ")")
    expect(go(16, 20), "walk onto the exit at (16,20) (" .. where() .. ")")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_ROUTE135, 5, 15), "the exit leads out of the cave mouth on Route 135, to (5,15) (" .. where() .. ")")
    shot("sealink_e_05_r135_arrive")
    expect(not flag(C.FLAG_DITTO_RAILWAY_OPEN) and not flag(C.FLAG_DITTO_RETURNED_TO_HOENN),
        "without the eighth Johto badge, coming back does not open the railway")

    -- Route 135, east into Route 106.
    expect(go(5, 16) and startSurf(KEY.DOWN), "Surf starts from the cave islet (" .. where() .. ")")
    expect(go(47, 10), "surf to Route 135's east edge (" .. where() .. ")")
    shot("sealink_e_06_r135_east_edge")
    expect(cross(KEY.RIGHT) and at(C.MAP_ROUTE106, 0, 10), "surf east into Route 106 at (0,10) (" .. where() .. ")")
    shot("sealink_e_07_r106")

    -- The Hall's second passage: Tidal Hollow East (23,2) <-> Hall (35,22), on foot.
    warp(C.MAP_TIDAL_HOLLOW_EAST, 16, 20)
    expect(go(23, 3), "Tidal Hollow East's east passage is reachable on foot (" .. where() .. ")")
    m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_HALL, 35, 22), "it leads into the Hall at (35,22) (" .. where() .. ")")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_EAST), "and back (" .. where() .. ")")
    x, y = pos(); _, coll = tile(x, y)
    expect(x == 23 and y <= 3 and coll == 0, "to a walkable tile at the east passage (" .. where() .. ")")
end)
