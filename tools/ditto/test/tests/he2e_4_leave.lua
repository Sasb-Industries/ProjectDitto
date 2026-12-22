-- Hoenn end to end, part 4: leaving for Kanto by the sea link (after Norman), and what stays shut
-- behind: the storm on Route 118. From part 3's end state (in Wally's house with Surf).
test(function()
    he2eLoad(3)
    ke2eAdvanceLimit = 2500
    he2eSetMove(0, 3, C.MOVE_SURF) -- test aid: the lead knows Surf, instead of teaching HM03
    repel()

    -- what stays shut before leaving: the storm debris on Route 118 (see hoenn_debris for the moves)
    warp(C.MAP_ROUTE118, 58, 2)
    face(KEY.UP); step(KEY.UP); he2eRun()
    local _, y = pos()
    expect(map() == C.MAP_ROUTE118 and y == 2, "the storm still shuts the way north (" .. where() .. ")")
    expect(not flag(C.FLAG_DITTO_EAST_HOENN_OPEN) and not flag(C.FLAG_DITTO_RETURNED_TO_HOENN), "eastern Hoenn not open")
    he2eShot("4_01_storm")
    warp(C.MAP_PETALBURG_CITY, 7, 6)

    -- out of Petalburg to Route 104's beach and into the sea
    expect(ke2eTo("Route104", 16, 72), "to the beach on Route 104 (" .. where() .. ")"); he2eRun()
    expect(surfon(KEY.LEFT), "surfing off Route 104 (" .. where() .. ")")
    ke2eGo(12, 79, {noclear = true}); he2eRun()
    expect(cross(KEY.DOWN), "into Route 105 (" .. where() .. ")"); he2eRun()
    ke2eGo(12, 79, {noclear = true}); he2eRun()
    expect(cross(KEY.DOWN) and map() == C.MAP_ROUTE106, "into Route 106 (" .. where() .. ")"); he2eRun()
    ke2eGo(0, 10, {noclear = true}); he2eRun()
    expect(cross(KEY.LEFT) and map() == C.MAP_ROUTE135, "west into Route 135 (" .. where() .. ")"); he2eRun()
    he2eShot("4_02_route135")

    -- the sea cave
    ke2eGo(5, 16, {noclear = true}); he2eRun()
    step(KEY.UP); local m = map(); step(KEY.UP); leftmap(m); he2eRun()
    expect(map() == C.MAP_TIDAL_HOLLOW_EAST, "into Tidal Hollow (" .. where() .. ")")
    ke2eGo(16, 18, {noclear = true}); he2eRun()
    surfon(KEY.UP); ke2eGo(4, 5, {noclear = true}); he2eRun(); ke2eGo(4, 3, {noclear = true}); he2eRun()
    m = map(); step(KEY.UP); leftmap(m); he2eRun()
    expect(map() == C.MAP_TIDAL_HOLLOW_HALL, "the Hall (" .. where() .. ")")
    ke2eGo(9, 18, {noclear = true}); he2eRun(); surfon(KEY.RIGHT); ke2eGo(6, 7, {noclear = true}); he2eRun(); ke2eGo(5, 3, {noclear = true}); he2eRun()
    m = map(); step(KEY.UP); leftmap(m); he2eRun()
    expect(map() == C.MAP_TIDAL_HOLLOW_WEST, "Tidal Hollow West (" .. where() .. ")")
    ke2eGo(20, 15, {noclear = true}); he2eRun(); surfon(KEY.LEFT); ke2eGo(10, 15, {noclear = true}); he2eRun(); ke2eGo(7, 16, {noclear = true}); he2eRun()
    m = map(); hold(KEY.DOWN, 20); leftmap(m); he2eRun()
    he2eShot("4_03_tidal_isle")
    expect(map() == C.MAP_ROUTE21_TIDAL_ISLE, "out on the Tidal Isle (" .. where() .. ")")
    expect(flag(C.FLAG_DITTO_SEA_LINK_VISITED), "arrived in Kanto")
    local r, rx, ry = he2eRespawn()
    expect(r == C.MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, "respawn moved to the Pallet home (map " .. (r >> 8) .. "." .. (r & 0xFF) .. " " .. rx .. "," .. ry .. ")")
    he2eState("end of part 4")
    he2eSave(4)
end)
