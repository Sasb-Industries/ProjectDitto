-- Celio's errand, the end: the SAPPHIRE (getting it is kslt_sapphire / kslt_warehouse) handed over, FireRed's
-- ending, the Network Machine lit, and Celio's later lines.
local function celio()
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 11, 8)
    expect(talkto(15, 6), "reached Celio")
end

test(function()
    ksstStart(7)
    setvar(C.VAR_KANTO_SEVII, 10)
    setflag(C.FLAG_DITTO_INDIGO_CLEARED)
    setflag(C.FLAG_DITTO_SEVII_4567_OPEN)
    setflag(C.FLAG_KANTO_HIDE_RUBY)
    giveitem(C.ITEM_RAINBOW_PASS)

    celio()
    ksstRun("ksrb_pass_again", 2)
    expect(not flag(C.FLAG_DITTO_SAPPHIRE_DELIVERED), "without the SAPPHIRE he only repeats the favour")

    setflag(C.FLAG_KANTO_STORY_RECOVERED_SAPPHIRE)
    giveitem(C.ITEM_SAPPHIRE)
    celio()
    ksstRun("ksrb_ending", 1)
    expect(flag(C.FLAG_DITTO_SAPPHIRE_DELIVERED) and ksstKey(C.ITEM_SAPPHIRE) == 0, "SAPPHIRE delivered")
    shot("ksrb_machine_on")
    celio()
    ksstRun("ksrb_luck", 1)
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 11, 8) -- re-entering: the machine stays lit, a BILL fact
    shot("ksrb_machine_reload")
    celio()
    ksstRun("ksrb_fact", 1)
    warp(C.MAP_ONE_ISLAND_POKEMON_CENTER_1F, 14, 6)
    face(KEY.UP); interact(); wait(60)
    shot("ksrb_machine_text")
end)
