-- Reads every move list and the family the data pages hold for 20 species, and writes them to
-- build/ditto-test/kdex_lists.txt. tools/ditto/check_dex_pages.py compares it with the tables.
test(function()
    newgame()
    kmenNationalDex()
    local species = {1, 6, 25, 35, 63, 92, 113, 129, 133, 151, 201, 213, 236, 250, 265, 290, 298, 350, 373, 386}
    for _, n in ipairs(species) do kdexSet(n, true) end
    local f = assert(io.open(OUT .. "/kdex_lists.txt", "w"))
    for _, n in ipairs(species) do
        kdexOpen(n, 1)
        for l = 1, 4 do
            local st = kdexState()
            if not expect(st ~= nil and st.list == l - 1, "species " .. n .. " list " .. l) then return end
            local row = {}
            for i = 1, st.count do row[i] = st.moves[i] .. ":" .. st.keys[i] end
            f:write(st.species .. " " .. (l - 1) .. " " .. table.concat(row, ",") .. "\n")
            press(KEY.A, 1, 20)
        end
        kdexClose()
    end
    f:close()
end)
