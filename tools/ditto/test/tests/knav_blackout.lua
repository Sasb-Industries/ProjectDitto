-- Blacking out in RAIKOU's battle wakes at the last POKéMON CENTER used, with RAIKOU still there; the same
-- after a reset (knav_save_blackout).
test(function()
    knavReady(true); knavOpen()
    warp(C.MAP_VERMILION_CITY_POKEMON_CENTER_1F, 7, 6); wait(60)
    warp(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16)
    knavScene(C.SPECIES_RAIKOU, "blackout_raikou")
    for _ = 1, 80 do
        if not ktrInBattle() and hascontrol() then break end
        hold(KEY.A, 4); wait(60)
    end
    wait(200); shot("knav_blackout_wake")
    expect(at(C.MAP_VERMILION_CITY, 15, 7), "woke at Vermilion's center door (" .. where() .. ")")
    expect(not flag(C.FLAG_JOHTO_STORY_FOUGHT_RAIKOU) and not flag(C.FLAG_JOHTO_STORY_CAUGHT_RAIKOU), "not used up")
    warp(C.MAP_NAVEL_ROCK_SUMMIT, 9, 16)
    knavScene(C.SPECIES_RAIKOU, "blackout_again")
end)
