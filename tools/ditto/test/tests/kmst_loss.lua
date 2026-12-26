-- Losing a bout: no blackout, nothing gained or hurt; the bag stays shut; other Pokemon are refused after.
test(function()
    newgame()
    kmstReady(5, C.MOVE_SPLASH)
    giveitem(C.ITEM_FULL_RESTORE, 3)
    local before = table.concat(kmstIVs(0), " ")
    local hp, money = keHp(1), ktrMoney()
    kmstTalk(); kmstPick(4)
    expect(kmstToBattle(), "the bout starts")
    expect(kmstMenu(), "the menu"); shot("kmst_menu")
    hold(KEY.RIGHT, 4); wait(20); hold(KEY.A, 4); wait(200); shot("kmst_bag")
    expect(ktrInBattle(), "the bag does not open"); wait(120)
    hold(KEY.B, 4); wait(60); hold(KEY.LEFT, 4); wait(20)
    local lost
    for _ = 1, 300 do
        if not ktrInBattle() then lost = true; break end
        hold(KEY.A, 4); wait(20)
    end
    expect(lost, "the bout ends")
    expect(kmstUntil("where it breaks"), "he stops: " .. keMessage()); wait(200); shot("kmst_lost"); dismiss()
    expect(map() == C.MAP_MOUNT_MORTAR_B1F, "no blackout")
    expect(table.concat(kmstIVs(0), " ") == before, "IVs unchanged")
    expect(keHp(1) == hp and keHp(2) == 3 and kmstParty() == 2 and ktrMoney() == money, "party and money unchanged")
    -- the second Pokemon is not his pupil
    kmstTalk(); expect(kmstUntil("Who will it be"), "asks again"); wait(60); hold(KEY.A, 4); wait(150)
    shot("kmst_party"); hold(KEY.DOWN, 4); wait(20); hold(KEY.A, 4); wait(150)
    expect(keMessage():find("I have a pupil", 1, true), "refused: " .. keMessage()); shot("kmst_other")
end)
