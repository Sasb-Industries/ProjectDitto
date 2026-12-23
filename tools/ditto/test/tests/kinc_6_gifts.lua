-- Every other gift egg with a full party goes to the incubator, with a message, and is given once:
-- the Day-Cares of Route 117, Route 34 and Four Island, the ODD EGG, Lavaridge's and Five Island's.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    repel()
    for _, g in ipairs(kincGivers()) do
        kincGiverReady(g)
        local pc = kincPcCount()
        local said = kincTalk(g.dir, g.name, {"incubator", "received"})
        expect(said:find("incubator", 1, true), g.name .. ": told where it went: " .. said)
        expect(kincCount() == 1 and kincIsEgg(kincSlot(1)) and kincParty() == 6 and kincPcCount() == pc,
            g.name .. ": the egg is in the incubator (" .. kincCount() .. ")")
        if g.species then
            expect(kincSpecies(kincSlot(1)) == g.species, g.name .. ": species " .. kincSpecies(kincSlot(1)))
        end
        kincTalk(g.dir, g.name .. "_again", {"EGG"})
        shot("kinc_" .. g.name .. "_after")
        expect(hascontrol() and kincCount() == 1 and kincParty() == 6 and kincPcCount() == pc,
            g.name .. ": no second egg")
    end
end)
