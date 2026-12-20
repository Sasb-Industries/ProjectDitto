-- Hoenn's and Johto's tile animations still run after Kanto's were added.
-- Hoenn: Littleroot's flowers (4 tiles at VRAM tile 508) must always be one of Emerald's
-- flower frames, and more than one of them over time. Johto: the whole primary tile area
-- must change over time on New Bark Town (it has animated water and flowers).
test(function()
    newgame()
    warp(C.MAP_LITTLEROOT_TOWN, 10, 10)
    shot("kanim_regress_hoenn")
    local fr = kanim_load("build/assets/data/tilesets/primary/general/anim/flower", 3, 4 * 32, ".png.4bpp")
    local known, seen, n = {}, {}, 0
    for i = 0, 2 do known[fr[i]] = i end
    local bad = 0
    for _ = 1, 200 do
        local s = kanim_snap(508, 4)
        if known[s] then if not seen[known[s]] then seen[known[s]] = true; n = n + 1 end else bad = bad + 1 end
        wait(1)
    end
    expect(bad == 0, "Hoenn flowers always match one of Emerald's frames (" .. bad .. " do not)")
    expect(n >= 2, "Hoenn flowers change over time (" .. n .. " distinct frames seen)")

    warp(C.MAP_NEW_BARK_TOWN, 12, 16)
    shot("kanim_regress_johto_a")
    local sums, count = {}, 0
    for _ = 1, 200 do
        local c = kanim_checksum(0, 512)
        if not sums[c] then sums[c] = true; count = count + 1 end
        wait(1)
    end
    shot("kanim_regress_johto_b")
    expect(count >= 2, "Johto's tile area changes over time (" .. count .. " distinct states)")
end)
