-- Route 37's first tree gives a Red Apricorn (Items pocket), once a day.
test(function()
    kfruitStart(KFRUIT_ROUTE37)
    local t = KFRUIT_ROUTE37
    expect(kfruitCount(t) == 0, "no Red Apricorn at the start")
    kfruitTalk("kfruit_apricorn_pick")
    expect(kfruitCount(t) == 1, "one Red Apricorn is in the Items pocket")
    kfruitTalk("kfruit_apricorn_again")
    expect(kfruitCount(t) == 1, "nothing the second time")
    kclkAdvance(12)
    kfruitTalk("kfruit_apricorn_nextday")
    expect(kfruitCount(t) == 2, "bears again the next day")
end)
