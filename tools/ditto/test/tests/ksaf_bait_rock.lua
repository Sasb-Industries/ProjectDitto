-- FireRed's BAIT and ROCK in Kanto's Safari Zone: the catch factor, the throw counters, the menu.
test(function()
    ksafReady(1000)
    expect(ksafEnter(), "entered")
    local tries, got = 0, false
    while tries < 6 and not got do
        tries = tries + 1
        expect(ksafEncounter(), "a wild battle")
        local catch0, esc = ksafStruct(KSAF_CATCH), ksafStruct(KSAF_ESCAPE)
        log("catch " .. catch0 .. " escape " .. esc)
        ksafSetStruct(KSAF_ESCAPE, 0) -- it stays put for the test
        shot("ksaf_bait_menu")
        ksafPick(2); wait(60); shot("ksaf_bait_text"); 
        if ksafAfterAction() then
            local turns, c = ksafStruct(KSAF_BAIT), ksafStruct(KSAF_CATCH)
            expect(c == math.max(3, catch0 // 2), "BAIT halves the catch factor (" .. catch0 .. " -> " .. c .. ")")
            expect(turns >= 1 and turns <= 6 and ksafStruct(KSAF_ROCK) == 0, "BAIT counter " .. turns)
            ksafSetStruct(KSAF_ESCAPE, 0)
            KSAF_SEEN = ""
            ksafPick(3); wait(60); shot("ksaf_rock_text"); 
            if ksafAfterAction() then -- (FireRed: the turn after BAIT it can still flee, 1 in 20)
                local r, c2 = ksafStruct(KSAF_ROCK), ksafStruct(KSAF_CATCH)
                expect(r >= 1 and r <= 6 and ksafStruct(KSAF_BAIT) == 0, "ROCK counter " .. r .. ", bait cleared")
                expect(c2 == math.min(20, c * 2), "ROCK doubles the catch factor (" .. c .. " -> " .. c2 .. ")")
                expect(ksafBalls() == 30, "neither costs a ball")
                got = true
                log(KSAF_SEEN)
                expect(KSAF_SEEN:find("is eating", 1, true) or KSAF_SEEN:find("is angry", 1, true), "the foe's reaction is told")
            end
        end
        expect(ksafRun(), "ran")
    end
    expect(got, "saw both throws")
    expect(ksafInGame() and at(C.MAP_SAFARI_ZONE_CENTER), "still in the game")
end)
