-- AREA 1: Kyle's trade (INGAME_TRADE_KYLE): his ONIX "ROCKY" for a BELLSPROUT. A wrong Pokémon is
-- refused with his line; the right one is traded (the Bellsprout leaves, an Onix holding a PERSIM
-- BERRY arrives), and afterwards he only asks after it.
test(function()
    ja1Start()
    givemon(C.SPECIES_BELLSPROUT, 12, C.MOVE_VINE_WHIP)
    expect(ja1PartyCount() == 3, "party of three")
    warp(C.MAP_VIOLET_KYLES_HOUSE, 3, 6)
    wait(30)
    -- find Kyle
    local kx, ky = ka1Object(2)
    log("object 2 at " .. tostring(kx) .. "," .. tostring(ky))
    -- Kyle strolls up and down: look where he is now, and try again if he steps away
    local function talkToKyle()
        for _ = 1, 6 do
            kx, ky = ka1Object(2)
            talkto(kx, ky)
            wait(60)
            if not hascontrol() then return true end
        end
        return false
    end
    expect(talkToKyle(), "reached Kyle")
    wait(30)
    local msg = keMessage()
    log("Kyle: " .. msg:gsub("\n", " / "))
    expect(msg:find("BELLSPROUT", 1, true) ~= nil, "he asks for a BELLSPROUT")
    shot("ja1_kyle_1_ask")
    -- through the text to the YES/NO box and the party menu: pick the lead (Mewtwo): refused
    expect(ja1UntilPartyMenu(), "the party menu opened")
    shot("ja1_kyle_3_party")
    hold(KEY.A, 4); wait(120)
    shot("ja1_kyle_4_wrong")
    expect(keMessage():find("BELLSPROUT", 1, true) ~= nil and keMessage():find("letdown", 1, true) ~= nil, "wrong Pokémon refused: " .. keMessage())
    ja1Mash(nil, 20)
    expect(ja1Mon(3) == C.SPECIES_BELLSPROUT, "the wrong choice trades nothing")
    expect(not flag(C.FLAG_JOHTO_A1_KYLE_TRADE_DONE), "no trade yet")
    -- again, with the Bellsprout
    expect(talkToKyle(), "back to Kyle")
    wait(30)
    expect(ja1UntilPartyMenu(), "the party menu opened again")
    hold(KEY.DOWN, 4); wait(15); hold(KEY.DOWN, 4); wait(15)
    shot("ja1_kyle_5_pick_bellsprout")
    hold(KEY.A, 4); wait(120)
    shot("ja1_kyle_6_confirm")
    ja1Mash("ja1_kyle_7_scene", 200, 8)
    expect(ja1Mon(3) == C.SPECIES_ONIX, "an Onix came back in the Bellsprout's slot")
    expect(flag(C.FLAG_JOHTO_A1_KYLE_TRADE_DONE), "trade flag set")
    expect(talkToKyle(), "talking to Kyle again")
    expect(keMessage():find("old", 1, true) ~= nil, "he asks after his old Pokémon: " .. keMessage())
    shot("ja1_kyle_8_after")
end)
