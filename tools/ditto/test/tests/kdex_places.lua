-- The PLACES page with real presses: a night Pokemon, a long list, one only seen, trees, the hidden
-- FEEBAS spots, and one that is not wild. What each row says is checked by kdex_places_all.
test(function()
    newgame()
    kmenNationalDex()
    for _, n in ipairs({1, 129, 198, 204, 349, 364}) do kdexSet(n, true) end
    kdexSet(116, false)

    local function open(num)
        kdexOpen(num, 1)
        for _ = 1, 3 do press(KEY.RIGHT, 1, 40) end
        expect(kdexState().page == 3, num .. ": PLACES is the fourth page")
        return kdexPlaces()
    end
    local function close() press(KEY.B, 1, 150); kdexClose() end

    -- Murkrow lives in Kanto, Sevii and Johto; the player is in Hoenn
    local l = open(198)
    expect(l.first[1] == 0 and l.region == 1, "MURKROW: opens on KANTO, the first region that has it")
    shot("kdex_places_murkrow_kanto")
    press(256, 1, 20); expect(kdexPlaces().region == 2, "R: SEVII")
    shot("kdex_places_murkrow_sevii")
    press(256, 1, 20); l = kdexPlaces()
    expect(l.region == 3, "R: JOHTO")
    local row = l.rows[l.first[3]]
    expect(row.morning == 0 and row.day == 0 and row.night == 10 and row.min == 51, "MURKROW: at night only, 10%, Lv 51")
    shot("kdex_places_murkrow_johto")
    press(256, 1, 20); expect(kdexPlaces().region == 1, "R again: past HOENN, which has none, back to KANTO")
    press(512, 1, 20); expect(kdexPlaces().region == 3, "L: JOHTO")
    close()

    -- Magikarp has the longest list
    l = open(129)
    expect(l.region == 0 and l.count > 60, "MAGIKARP: opens on HOENN, where the player is, " .. l.count .. " rows")
    for _ = 1, 6 do press(KEY.DOWN, 1, 14) end
    l = kdexPlaces(); expect(l.cursor == 6 and l.scroll == 1, "DOWN six times scrolls by one")
    shot("kdex_places_magikarp")
    for _ = 1, 7 do press(KEY.UP, 1, 14) end
    l = kdexPlaces(); expect(l.cursor == l.count - 1 and l.scroll == l.count - 6, "UP from the top goes to the end")
    shot("kdex_places_magikarp_end")
    press(KEY.DOWN, 1, 14); l = kdexPlaces(); expect(l.cursor == 0 and l.scroll == 0, "DOWN from the end goes to the top")
    press(KEY.LEFT, 1, 30); expect(kdexState().page == 2, "LEFT: TYPES")
    press(KEY.RIGHT, 1, 30); press(KEY.SELECT, 1, 30); shot("kdex_places_chart")
    press(KEY.B, 1, 30); expect(kdexState() and kdexState().page == 3, "the type chart closes back to PLACES")
    close()

    l = open(116); expect(l.count > 0, "HORSEA, seen but not caught: its places are shown")
    shot("kdex_places_seen"); close()
    l = open(204); while kdexPlaces().region ~= 3 do press(256, 1, 20) end
    shot("kdex_places_trees"); close()
    l = open(349); shot("kdex_places_feebas")
    row = l.rows[l.first[0]]
    expect(l.first[1] == 1 and row.method == 7 and row.day == 50 and row.min == 82, "FEEBAS: any rod, half the bites, Lv 82")
    close()
    l = open(1); expect(l.first[4] == 0, "BULBASAUR: no wild place")
    press(256, 1, 20); press(KEY.DOWN, 1, 20); press(KEY.A, 1, 20)
    expect(kdexState().page == 3, "an empty page takes no buttons")
    shot("kdex_places_none"); close()
    expect(hascontrol(), "back in the field")

    -- the region the player stands in comes first
    warp(C.MAP_ROUTE_35, 12, 9); wait(60)
    l = open(129); expect(l.region == 3, "on Route 35 the page opens on JOHTO"); close()
end)
