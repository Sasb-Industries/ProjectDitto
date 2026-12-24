-- The DATA pages opened with real presses for seven species: every move list, EVOLUTION,
-- TYPES, PLACES, the list scrolled to both ends. Screenshots kdex_<name>_*.png: each move row shows its type
-- icon and, right of it, PHY, SPC or STA (Bulbasaur's TM list has all three).
test(function()
    newgame()
    kmenNationalDex()
    local species = {{"bulbasaur", 1}, {"gastly", 92}, {"kadabra", 64}, {"eevee", 133},
                     {"mew", 151}, {"unown", 201}, {"wurmple", 265}}
    for _, s in ipairs(species) do kdexSet(s[2], true) end
    local base
    for _, s in ipairs(species) do
        kdexOpen(s[2], 1)
        local st = kdexState()
        if not expect(st ~= nil and st.page == 0 and st.list == 0, s[1] .. ": DATA opens on MOVES, by level") then
            shot("kdex_fail_" .. s[1])
            return
        end
        shot("kdex_" .. s[1] .. "_level")
        -- every row of every list, to the end and back round to the first
        for l, list in ipairs({"level", "tmhm", "tutor", "egg"}) do
            st = kdexState()
            expect(st.list == l - 1, s[1] .. ": on the " .. list .. " list")
            if l > 1 then shot("kdex_" .. s[1] .. "_" .. list) end
            if st.count > 0 then
                for i = 1, st.count - 1 do press(KEY.DOWN, 1, 6) end
                st = kdexState()
                expect(st.cursor == st.count - 1 and st.scroll == math.max(0, st.count - 5),
                    s[1] .. " " .. list .. ": scrolled to the last of " .. st.count)
                if st.count > 5 then shot("kdex_" .. s[1] .. "_" .. list .. "_end") end
                press(KEY.DOWN, 1, 6)
                st = kdexState()
                expect(st.cursor == 0 and st.scroll == 0, s[1] .. " " .. list .. ": wraps to the top")
                press(KEY.UP, 1, 6)
                st = kdexState()
                expect(st.cursor == st.count - 1, s[1] .. " " .. list .. ": UP from the top goes to the end")
            end
            press(KEY.A, 1, 12)
        end
        expect(kdexState().list == 0, s[1] .. ": A goes round the lists")
        press(512, 1, 12); expect(kdexState().list == 3, s[1] .. ": L goes back a list")
        press(256, 1, 12); expect(kdexState().list == 0, s[1] .. ": R goes on a list")
        press(KEY.RIGHT, 1, 30); expect(kdexState().page == 1, s[1] .. ": RIGHT to EVOLUTION")
        shot("kdex_" .. s[1] .. "_evolution")
        press(KEY.RIGHT, 1, 30); expect(kdexState().page == 2, s[1] .. ": RIGHT to TYPES")
        shot("kdex_" .. s[1] .. "_types")
        press(KEY.RIGHT, 1, 40); expect(kdexState().page == 3, s[1] .. ": RIGHT to PLACES")
        shot("kdex_" .. s[1] .. "_places")
        press(KEY.RIGHT, 1, 20); expect(kdexState().page == 3, s[1] .. ": PLACES is the last page")
        press(KEY.LEFT, 1, 20); press(KEY.LEFT, 1, 20); press(KEY.LEFT, 1, 20); expect(kdexState().page == 0, s[1] .. ": and back to MOVES")
        press(KEY.B, 1, 150)
        expect(kdexState() == nil, s[1] .. ": B leaves the data pages")
        shot("kdex_" .. s[1] .. "_back")
        kdexClose()
        expect(hascontrol(), s[1] .. ": back in the field")
        base = base or kdexHeap()
        expect(kdexHeap() == base, s[1] .. ": no memory left behind (" .. kdexHeap() .. " / " .. base .. ")")
    end
end)
