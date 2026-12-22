-- With the Items pocket and the item PC full, the Apricorn tree says the PACK is full and keeps
-- its fruit: the flag stays clear, and once there is room the tree still gives it. (With room in
-- the PC the fruit goes there instead; see kbag_overflow.)
test(function()
    kfruitStart(KFRUIT_ROUTE37)
    local t = KFRUIT_ROUTE37
    kfruitFillItems()
    expect(#kitmSlots("items") == 30, "the Items pocket is full")
    kbagFillPC(C.ITEM_NUGGET)
    kfruitTalk("kfruit_full")
    expect(kfruitCount(t) == 0, "no Apricorn was taken")
    expect(not flag(t.flag), "the tree was not marked as picked")
    -- make room by clearing the pocket's slots, then pick again
    local sb1 = emu:read32(SYM.gSaveBlock1Ptr)
    for i = 0, 29 do emu:write32(sb1 + 0x560 + i * 4, 0) end
    kfruitTalk("kfruit_full_then_room")
    expect(kfruitCount(t) == 1, "with room again the tree still has its Apricorn")
    expect(flag(t.flag), "and is now marked picked")
end)
