-- One bike only: R does nothing, an ACRO owner is given the MACH BIKE, and Cerulean's clerk
-- speaks to a player without a bike and with one.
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
    warp(C.MAP_CERULEAN_CITY_BIKE_SHOP, 9, 4); face(KEY.UP)
    interact(); hold(KEY.A, 4); wait(90); hold(KEY.A, 4); wait(90); shot("kqol_bike_cerulean_none")
    finishtalk()

    giveitem(C.ITEM_ACRO_BIKE)
    register(C.ITEM_ACRO_BIKE)
    warp(C.MAP_CERULEAN_CITY_BIKE_SHOP, 9, 4); face(KEY.UP)
    interact(); hold(KEY.A, 4); wait(90); hold(KEY.A, 4); wait(90); shot("kqol_bike_cerulean_has")
    finishtalk()

    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    hold(KEY.SELECT, 4); wait(60)
    hold(KEY.R, 4); wait(30)
    expect(riding() == 4, "with one bike R changes nothing")
    hold(KEY.SELECT, 4); wait(60)
    rydel("kqol_bike_rydel_acro")
    finishtalk()
    expect(mach() == 1 and acro() == 1, "an ACRO owner is given the MACH BIKE")
end)
