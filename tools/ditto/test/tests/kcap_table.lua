-- The cap at every story step (src/data/ditto_level_cap.h; update these numbers when teams
-- are re-tuned and tools/ditto/gen_level_cap.py is re-run), that the furthest step reached
-- counts, and that tests run with the cap off unless they turn it on.
test(function()
    newgame()
    givemon(C.SPECIES_MAGIKARP, 5)
    local cap, d, n = kcapRead()
    expect(cap == 30, "start cap 30, got " .. cap)
    local steps = {
        {C.FLAG_BADGE01_GET, 34}, {C.FLAG_BADGE02_GET, 39}, {C.FLAG_BADGE03_GET, 44},
        {C.FLAG_BADGE04_GET, 46}, {C.FLAG_BADGE05_GET, 46},
        {C.FLAG_BADGE_KANTO_1_GET, 50}, {C.FLAG_BADGE_KANTO_2_GET, 56}, {C.FLAG_BADGE_KANTO_3_GET, 60},
        {C.FLAG_BADGE_KANTO_4_GET, 63}, {C.FLAG_BADGE_KANTO_5_GET, 66}, {C.FLAG_BADGE_KANTO_6_GET, 69},
        {C.FLAG_BADGE_KANTO_7_GET, 73},
        {C.FLAG_BADGE_JOHTO_1_GET, 75}, {C.FLAG_BADGE_JOHTO_2_GET, 77}, {C.FLAG_BADGE_JOHTO_3_GET, 79},
        {C.FLAG_BADGE_JOHTO_4_GET, 81}, {C.FLAG_BADGE_JOHTO_5_GET, 83}, {C.FLAG_BADGE_JOHTO_6_GET, 85},
        {C.FLAG_BADGE_JOHTO_7_GET, 87}, {C.FLAG_BADGE_JOHTO_8_GET, 89},
        {C.FLAG_BADGE_KANTO_8_GET, 93}, {C.FLAG_DITTO_INDIGO_CLEARED, 95},
        {C.FLAG_BADGE06_GET, 100}, {C.FLAG_BADGE07_GET, 100}, {C.FLAG_BADGE08_GET, 100},
        {C.FLAG_SYS_GAME_CLEAR, 100},
    }
    for i, s in ipairs(steps) do
        setflag(s[1])
        local c = kcapCap()
        expect(c == s[2], "step " .. i .. ": cap " .. s[2] .. ", got " .. c)
    end
    -- furthest step reached: an earlier flag missing does not lower the cap
    for _, s in ipairs(steps) do clearflag(s[1]) end
    setflag(C.FLAG_BADGE_KANTO_7_GET)
    expect(kcapCap() == 73, "only Blaine's badge: cap 73, got " .. kcapCap())
end)
