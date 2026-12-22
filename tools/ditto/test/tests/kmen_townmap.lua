-- The Town Map (key item) opens the map of the region the player is in, from the bag and from
-- SELECT, and returns to where it was opened: Hoenn, Kanto and Johto.
local function cb2() return emu:read32(sym("gMain") + 4) & ~1 end
local function fn(n) return sym(n) & ~1 end

local function registerAndUse(tag)
    -- From the bag: key items pocket, USE.
    kitmOpenBag(false)
    kitmGoPocket(4)
    hold(KEY.A, 4); wait(40)
    shot(tag .. "_itemmenu")
    hold(KEY.A, 4); wait(200)          -- USE
    shot(tag .. "_frombag")
    expect(cb2() == fn("MCB2_FieldUpdateRegionMap"), tag .. ": the region map is up")
    hold(KEY.B, 4); wait(200)
    shot(tag .. "_backinbag")
    expect(cb2() == fn("CB2_BagMenuRun"), tag .. ": B returns to the bag (" .. string.format("%x", cb2()) .. ")")
    kitmCloseBag()
    expect(hascontrol(), tag .. ": back in the field")
    -- Register it and press SELECT.
    kitmOpenBag(false)
    kitmGoPocket(4)
    hold(KEY.A, 4); wait(40)
    press(KEY.RIGHT, 1, 12)            -- REGISTER (USE REGISTER / CANCEL)
    hold(KEY.A, 4); wait(40)
    kitmCloseBag()
    local x, y = pos()
    press(KEY.SELECT, 1, 200)
    shot(tag .. "_select")
    expect(cb2() == fn("MCB2_FieldUpdateRegionMap"), tag .. ": SELECT opens the region map")
    hold(KEY.A, 4); wait(200)
    shot(tag .. "_closed")
    local x2, y2 = pos()
    expect(cb2() == fn("CB2_Overworld") and x == x2 and y == y2 and hascontrol(), tag .. ": A returns to the field where the player stood")
    emu:write16(emu:read32(SYM.gSaveBlock1Ptr) + 0x496, 0) -- unregister
end

test(function()
    newgame()
    giveitem(C.ITEM_TOWN_MAP, 1)
    registerAndUse("kmen_townmap_hoenn")
    warp(C.MAP_PALLET_TOWN, 9, 9); wait(60)
    registerAndUse("kmen_townmap_kanto")
    warp(C.MAP_NEW_BARK_TOWN, 12, 12); wait(60)
    registerAndUse("kmen_townmap_johto")
end)
