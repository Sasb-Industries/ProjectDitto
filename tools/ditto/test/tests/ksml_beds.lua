-- The other two homes' beds, the wrong house, and healing.
local function hp() cmd(15, 0); return emu:read16(SYM.gDittoTest + 8 + 10) end

local function try(name, map, x, y, dir, days)
    warp(map, x, y)
    face(dir)
    ksmlClock(days, 20, 0)
    wait(20)
    ksmlSleep("ksml_beds_" .. name)
    local _, _, h = kclkRead()
    expect(h == 8 and var(C.VAR_DAYS) == days + 1, name .. ": slept to 8:00 (" .. h .. " " .. var(C.VAR_DAYS) .. ")")
end

test(function()
    newgame()
    givemon(C.SPECIES_TORCHIC, 10)
    ksmlStartClock(20, 20)

    -- Damage the lead, then check the bed heals it.
    local full = hp()
    emu:write16(SYM.gPlayerParty + 86, 1) -- hurt the lead
    expect(hp() == 1, "the lead is hurt")
    try("pallet", C.MAP_PALLET_TOWN_PLAYERS_HOUSE_2F, 3, 6, KEY.LEFT, 20)
    try("newbark", C.MAP_PLAYERS_HOUSE_2F, 1, 4, KEY.LEFT, 30)
    expect(hp() == full, "the party is healthy after sleeping")

    -- May's room is the rival's for a boy: nothing there.
    warp(C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F, 6, 5); face(KEY.RIGHT)
    ksmlClock(40, 20, 0)
    expect(ksmlBedLine() == 0, "the rival's bed does nothing")

    -- And the player's for a girl.
    ksmlSetGender(1)
    setvar(C.VAR_DAYS, 40)
    try("may", C.MAP_LITTLEROOT_TOWN_MAYS_HOUSE_2F, 6, 5, KEY.RIGHT, 40)
    warp(C.MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 2, 5); face(KEY.LEFT)
    ksmlClock(50, 20, 0)
    expect(ksmlBedLine() == 0, "and Brendan's bed does nothing for her")
end)
