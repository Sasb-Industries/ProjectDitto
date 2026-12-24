-- The Johto teams that import_crystal_trainers.py swaps by nearby wild Pokemon, as built into the
-- ROM: seven follow the wild tables of 2026-12-23, three Rocket teams are fixed (FIXED_SWAPS).
local TEAMS = {
    COOLTRAINERF_KATE = {"MUK", "CLOYSTER"},
    COOLTRAINERF_IRENE = {"HYPNO", "SEAKING"},
    COOLTRAINERF_JENN = {"ALAKAZAM", "STARMIE"},
    COOLTRAINERF_MEGAN = {"VENUSAUR", "RAPIDASH", "VENUSAUR"},
    OFFICER_DIRK = {"HOUNDOOM", "ARCANINE"},
    SWIMMERM_SIMON = {"CORSOLA", "TENTACRUEL"},
    HIKER_RUSSELL = {"GOLEM", "ONIX", "GOLEM"},
    GRUNTM_3 = {"TENTACRUEL", "RATICATE"},
    GRUNTM_5 = {"RATICATE", "TENTACRUEL", "GENGAR", "VICTREEBEL", "RATICATE"},
    GRUNTF_3 = {"TENTACRUEL", "VILEPLUME"},
}

test(function()
    for name, team in pairs(TEAMS) do
        local t = sym("gTrainers") + kjtId("TRAINER_JOHTO_" .. name) * 40
        local flags, size, party = emu:read8(t), emu:read8(t + 0x20), emu:read32(t + 0x24)
        local stride = 8 + (flags & 1) * 8 -- custom moves double an entry (the ABI pads each to 4 bytes)
        local ok = size == #team
        for i, species in ipairs(team) do
            ok = ok and emu:read16(party + (i - 1) * stride + 4) == ktrSpeciesId("SPECIES_" .. species)
        end
        expect(ok, name .. " has " .. table.concat(team, ", "))
    end
end)
