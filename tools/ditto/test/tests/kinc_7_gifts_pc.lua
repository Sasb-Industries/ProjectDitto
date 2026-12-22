-- With the party and the incubator both full, each gift egg goes to the PC, with a message. With
-- the PC full too, the giver keeps it and offers again.
test(function()
    newgame()
    setflag(C.FLAG_SYS_POKEMON_GET)
    repel()
    for _, g in ipairs(kincGivers()) do
        kincGiverReady(g)
        kincFill()
        local mons, eggs = kincPcCount()
        local said = kincTalk(g.dir, g.name .. "_pc", {"in the PC"})
        expect(said:find("in the PC", 1, true), g.name .. ": told it went to the PC: " .. said)
        local mons2, eggs2 = kincPcCount()
        expect(mons2 == mons + 1 and eggs2 == eggs + 1 and kincCount() == 6 and kincParty() == 6,
            g.name .. ": one egg more in the PC (" .. eggs2 - eggs .. ")")
        kincTalk(g.dir, g.name .. "_pc_again")
        local mons3 = kincPcCount()
        expect(hascontrol() and mons3 == mons2, g.name .. ": no second egg")
    end

    -- Nowhere at all: the Lavaridge woman and the DAY-CARE keep theirs.
    kincFillPc()
    local mons = kincPcCount()
    clearflag(C.FLAG_RECEIVED_LAVARIDGE_EGG)
    local givers = kincGivers()
    for _, g in ipairs({givers[5], givers[1]}) do
        kincGiverReady(g)
        kincFill()
        local said = kincTalk(g.dir, g.name .. "_full", {"room"})
        expect(said:find("room", 1, true), g.name .. ": no room: " .. said)
        expect(kincPcCount() == mons and kincParty() == 6, g.name .. ": nothing given")
    end
    expect(not flag(C.FLAG_RECEIVED_LAVARIDGE_EGG), "Lavaridge's is still on offer")
    expect(flag(C.FLAG_PENDING_DAYCARE_EGG), "the DAY-CARE's egg is still waiting")
end)
