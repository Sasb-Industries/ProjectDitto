-- Both bikes can be owned: Rydel gives the second one on a later visit, and R switches
-- between them while riding, except where getting off is refused too.
local function mach() return kitmCount("key", C.ITEM_MACH_BIKE) end
local function acro() return kitmCount("key", C.ITEM_ACRO_BIKE) end
local function riding() return emu:read8(SYM.gPlayerAvatar) & 6 end -- 2 MACH, 4 ACRO
local function registered() return emu:read16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496) end
local function register(item) emu:write16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496, item) end

local function rydel(tag)
    warp(C.MAP_MAUVILLE_CITY_BIKE_SHOP, 3, 5); face(KEY.LEFT)
    interact()
    shot(tag)
end

local function finishtalk()
    for _ = 1, 60 do
        wait(60)
        if control() then return end
        hold(KEY.A, 4)
    end
end

test(function()
    newgame()
    repel()

    -- First visit: the player picks the MACH BIKE (the first entry).
    rydel("kqol_bike_rydel_1")
    finishtalk()
    expect(mach() == 1 and acro() == 0, "Rydel's first gift is one bike")

    rydel("kqol_bike_rydel_2")
    finishtalk()
    expect(mach() == 1 and acro() == 1, "the next visit gives the other bike")
    rydel("kqol_bike_rydel_3")
    finishtalk()
    expect(mach() == 1 and acro() == 1, "with both, nothing more is given")

    -- Riding: SELECT mounts the registered bike, R switches, SELECT dismounts.
    register(C.ITEM_MACH_BIKE)
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    hold(KEY.SELECT, 4); wait(60)
    expect(riding() == 2, "SELECT mounts the MACH BIKE")
    shot("kqol_bike_mach")
    hold(KEY.R, 4); wait(30)
    expect(riding() == 4, "R switches to the ACRO BIKE")
    expect(registered() == C.ITEM_ACRO_BIKE, "SELECT follows the bike chosen")
    shot("kqol_bike_acro")
    step(KEY.RIGHT)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 2, "R switches back after riding")
    hold(KEY.SELECT, 4); wait(60)
    expect(riding() == 0, "SELECT still gets off")
    hold(KEY.R, 4); wait(30)
    expect(riding() == 0, "R does nothing on foot")
    hold(KEY.SELECT, 4); wait(60)
    expect(riding() == 2, "SELECT gets back on")

    -- Refused: Cycling Road, a bumpy slope, a rail, a muddy slope.
    setflag(C.FLAG_SYS_CYCLING_ROAD)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 2, "no switching on Cycling Road")
    clearflag(C.FLAG_SYS_CYCLING_ROAD)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 4, "switching works again")
    warp(C.MAP_JAGGED_PASS, 18, 8)
    register(C.ITEM_ACRO_BIKE)
    hold(KEY.SELECT, 4); wait(60)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 4, "no switching on a bumpy slope")
    warp(C.MAP_ROUTE119, 8, 5)
    -- Rails are only reached by jumping, so just mark the player as riding the ACRO BIKE here.
    emu:write8(SYM.gPlayerAvatar, (emu:read8(SYM.gPlayerAvatar) & ~1) | 4)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 4, "no switching on a rail")
    shot("kqol_bike_rail")

end)
