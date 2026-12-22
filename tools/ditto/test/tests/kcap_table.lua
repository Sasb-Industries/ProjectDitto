-- The cap at every story step (src/data/ditto_level_cap.h; update these numbers when teams
-- are re-tuned and tools/ditto/gen_level_cap.py is re-run), that the furthest step reached
-- counts, and that tests run with the cap off unless they turn it on.
test(function()
    newgame()
    givemon(C.SPECIES_MAGIKARP, 5)
    local cap, d, n = kcapRead()
    expect(cap == 25, "start cap 25, got " .. cap)
    local steps = {
        {C.FLAG_BADGE01_GET, 29}, {C.FLAG_BADGE02_GET, 34}, {C.FLAG_BADGE03_GET, 39},
        {C.FLAG_BADGE04_GET, 41}, {C.FLAG_BADGE05_GET, 44},
        {C.FLAG_BADGE_KANTO_1_GET, 48}, {C.FLAG_BADGE_KANTO_2_GET, 52}, {C.FLAG_BADGE_KANTO_3_GET, 55},
        {C.FLAG_BADGE_KANTO_4_GET, 58}, {C.FLAG_BADGE_KANTO_5_GET, 61}, {C.FLAG_BADGE_KANTO_6_GET, 64},
        {C.FLAG_BADGE_KANTO_7_GET, 68},
        {C.FLAG_BADGE_JOHTO_1_GET, 70}, {C.FLAG_BADGE_JOHTO_2_GET, 72}, {C.FLAG_BADGE_JOHTO_3_GET, 74},
        {C.FLAG_BADGE_JOHTO_4_GET, 76}, {C.FLAG_BADGE_JOHTO_5_GET, 78}, {C.FLAG_BADGE_JOHTO_6_GET, 80},
        {C.FLAG_BADGE_JOHTO_7_GET, 82}, {C.FLAG_BADGE_JOHTO_8_GET, 88},
        {C.FLAG_BADGE_KANTO_8_GET, 92}, {C.FLAG_DITTO_INDIGO_CLEARED, 94},
        {C.FLAG_BADGE06_GET, 96}, {C.FLAG_BADGE07_GET, 98}, {C.FLAG_BADGE08_GET, 100},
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
    expect(kcapCap() == 68, "only Blaine's badge: cap 68, got " .. kcapCap())
end)
