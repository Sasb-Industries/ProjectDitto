-- Daisy: before the starter the FireRed line; after it a SOOTHE BELL once (for the TOWN MAP);
-- then "rest" until the Hoenn league is beaten, then FireRed's friendship rating.
test(function()
    kextStart()
    local m = C.MAP_PALLET_TOWN_RIVALS_HOUSE
    local function ask(word, tag)
        expect(kextTalk(m, 1, 10, 6, 10, 7), tag .. ": talking")
        wait(100)
        expect(kextText():find(word, 1, true) ~= nil, tag .. ": " .. kextText())
        shot("kext_daisy_" .. tag)
        ja1Mash(nil, 60)
    end
    ask("LAB", "atlab")
    expect(ja1Count(C.ITEM_SOOTHE_BELL) == 0, "no gift yet")
    setflag(C.FLAG_KANTO_STORY_GOT_STARTER)
    ask("map", "gift")
    expect(ja1Count(C.ITEM_SOOTHE_BELL) == 1 and flag(C.FLAG_KANTO_STORY_GOT_DAISY_GIFT), "SOOTHE BELL given")
    ask("rest", "after")
    expect(ja1Count(C.ITEM_SOOTHE_BELL) == 1, "only once")
    setflag(C.FLAG_SYS_GAME_CLEAR)
    ask("love", "rate")
end)
