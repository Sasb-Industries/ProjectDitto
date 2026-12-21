-- Key items cannot be tossed: the item menu for a Johto key item offers no TOSS (and a
-- tossable item shows it, for comparison). Screenshots: kitm_key_*.png.
test(function()
    newgame()
    giveitem(C.ITEM_SQUIRT_BOTTLE)
    giveitem(C.ITEM_PASS)
    giveitem(C.ITEM_POTION)

    -- A potion: USE / TOSS / CANCEL.
    kitmOpenBag(false)
    hold(KEY.A, 4); wait(30)
    shot("kitm_key_potion_menu")
    -- Tossing: down to TOSS, A, and the quantity box appears.
    press(KEY.DOWN, 1, 10)
    hold(KEY.A, 4); wait(40)
    shot("kitm_key_potion_toss")
    hold(KEY.B, 4); wait(30); hold(KEY.B, 4); wait(30)
    kitmCloseBag()

    -- A key item: no TOSS.
    kitmOpenBag(false)
    kitmGoPocket(4)
    hold(KEY.A, 4); wait(30)
    shot("kitm_key_squirt_menu")
    press(KEY.DOWN, 1, 10)
    hold(KEY.A, 4); wait(40)
    shot("kitm_key_squirt_after_down_a")
    for _ = 1, 4 do hold(KEY.B, 4); wait(30) end
    expect(kitmCount("key", C.ITEM_SQUIRT_BOTTLE) == 1, "the SQUIRTBOTTLE is still in the bag")
    expect(kitmCount("key", C.ITEM_PASS) == 1, "the PASS is still in the bag")
end)
