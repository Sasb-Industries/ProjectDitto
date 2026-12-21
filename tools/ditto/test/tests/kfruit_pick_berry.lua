-- Route 29's fruit tree gives an Oran Berry once a day: it says what it is, hands over the berry
-- with the normal item message, says there is nothing the second time the same day, and bears
-- again after midnight on the in-game clock.
test(function()
    kfruitStart(KFRUIT_ROUTE29)
    local t = KFRUIT_ROUTE29
    expect(kfruitCount(t) == 0 and not flag(t.flag), "no Oran Berry and the tree is unpicked at the start")
    local pages = kfruitTalk("kfruit_berry_pick")
    expect(pages >= 3, "picking took several text pages (" .. pages .. ")")
    expect(kfruitCount(t) == 1, "one Oran Berry is in the Berries pocket")
    expect(flag(t.flag), "the tree's picked flag is set")

    kfruitTalk("kfruit_berry_again")
    expect(kfruitCount(t) == 1, "picking again the same day gives nothing")

    kclkAdvance(5)   -- 19:00, same day
    kfruitTalk("kfruit_berry_sameday_evening")
    expect(kfruitCount(t) == 1, "still nothing in the evening of the same day")

    kclkAdvance(6)   -- 01:00 the next day
    expect(not flag(t.flag), "midnight cleared the picked flag")
    kfruitTalk("kfruit_berry_nextday")
    expect(kfruitCount(t) == 2, "the next day the tree bears again")
    kfruitTalk("kfruit_berry_nextday_again")
    expect(kfruitCount(t) == 2, "and is empty again after that")
end)
