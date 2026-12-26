-- The Hoenn-Kanto sea link, played westward: Route 106 -> Route 135 -> Tidal Hollow
-- (East, Hall, West) -> Route 21's Tidal Isle -> Route 21 North -> Pallet Town.
test(function()
    newgame()
    fieldparty(); repel()
    setflag(C.FLAG_BADGE05_GET)
    beaten("TRAINER_DOUGLAS", "TRAINER_KYLA", "TRAINER_ELLIOT_1", "TRAINER_NED",
        "TRAINER_DITTO_TIDAL_SAILOR", "TRAINER_DITTO_TIDAL_POKEMANIAC")

    -- Route 106: from the beach north of the cave, surf west across the connection.
    warp(C.MAP_ROUTE106, 30, 13)
    expect(startSurf(KEY.UP), "Surf starts from Route 106's beach (" .. where() .. ")")
    expect(go(0, 10), "surf to Route 106's west edge (" .. where() .. ")")
    shot("sealink_w_01_r106_west_edge")
    expect(cross(KEY.LEFT), "surf west from Route 106 into Route 135")
    expect(at(C.MAP_ROUTE135, 47, 10), "arrive on Route 135 at (47,10) (" .. where() .. ")")
    expect(surfing(), "still surfing after the seam")
    shot("sealink_w_02_r135_east_edge")

    -- Route 135: land on the cave islet and go in.
    expect(go(5, 16), "surf to the cave islet and land on it (" .. where() .. ")")
    expect(not surfing(), "the player has landed")
    expect(step(KEY.UP) and at(C.MAP_ROUTE135, 5, 15), "walk up to the cave mouth (" .. where() .. ")")
    shot("sealink_w_03_r135_islet")
    local m = map()
    step(KEY.UP)
    expect(leftmap(m), "the cave mouth at (5,14) is a warp")
    expect(at(C.MAP_TIDAL_HOLLOW_EAST, 16, 20), "arrive in Tidal Hollow East at (16,20) (" .. where() .. ")")
    shot("sealink_w_04_east_arrive")

    -- Tidal Hollow East: surf across the pool to the west exit at (4,2).
    expect(go(16, 18) and startSurf(KEY.UP), "Surf starts inside Tidal Hollow East (" .. where() .. ")")
    shot("sealink_w_05_east_surfing")
    expect(go(4, 5) and not surfing(), "surf to the west ledge and land (" .. where() .. ")")
    expect(go(4, 3), "walk to the passage at (4,2) (" .. where() .. ")")
    m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_HALL, 11, 22), "the passage leads into the Hall at (11,22) (" .. where() .. ")")
    shot("sealink_w_06_hall_arrive")

    -- Tidal Hollow Hall: surf north to the pocket below the exit at (5,2).
    expect(go(9, 18) and startSurf(KEY.RIGHT), "Surf starts in the Hall (" .. where() .. ")")
    expect(go(6, 7) and not surfing(), "surf to the north-west pocket and land (" .. where() .. ")")
    shot("sealink_w_07_hall_pocket")
    expect(go(5, 3), "walk to the passage at (5,2) (" .. where() .. ")")
    m = map(); step(KEY.UP)
    expect(leftmap(m) and at(C.MAP_TIDAL_HOLLOW_WEST, 23, 16), "the passage leads into Tidal Hollow West at (23,16) (" .. where() .. ")")
    shot("sealink_w_08_west_arrive")

    -- Tidal Hollow West: surf west to the exit at (7,16).
    expect(go(20, 15) and startSurf(KEY.LEFT), "Surf starts in Tidal Hollow West (" .. where() .. ")")
    expect(go(10, 15) and not surfing(), "surf to the west shore and land (" .. where() .. ")")
    expect(go(7, 16), "walk onto the exit at (7,16) (" .. where() .. ")")
    shot("sealink_w_09_west_exit")
    m = map(); hold(KEY.DOWN, 20)
    expect(leftmap(m) and at(C.MAP_ROUTE21_TIDAL_ISLE, 9, 13), "the exit leads out of the cave mouth on Route 21's Tidal Isle, to (9,13) (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_SEA_LINK_VISITED), "FLAG_DITTO_SEA_LINK_VISITED is set on arrival in Kanto")
    shot("sealink_w_10_isle_arrive")

    -- The sign beside the cave mouth.
    expect(go(5, 13), "walk to the sign (" .. where() .. ")")
    face(KEY.UP); interact()
    shot("sealink_w_11_isle_sign")
    expect(dismiss() > 0, "the Tidal Hollow sign can be read")

    -- Surf east across the connection into Route 21 North, then north to Pallet Town.
    expect(go(15, 12) and startSurf(KEY.RIGHT), "Surf starts from the Tidal Isle beach (" .. where() .. ")")
    expect(go(19, 10), "surf to the isle's east edge (" .. where() .. ")")
    shot("sealink_w_12_isle_east_edge")
    expect(cross(KEY.RIGHT), "surf east into Route 21")
    expect(at(C.MAP_ROUTE21_NORTH, 0, 32), "arrive on Route 21 North at (0,32) (" .. where() .. ")")
    shot("sealink_w_13_r21_west_edge")
    expect(go(8, 0), "surf up Route 21 to Pallet Town's shore (" .. where() .. ")")
    expect(cross(KEY.UP), "surf north into Pallet Town")
    expect(at(C.MAP_PALLET_TOWN), "arrive in Pallet Town (" .. where() .. ")")
    shot("sealink_w_14_pallet")
end)
