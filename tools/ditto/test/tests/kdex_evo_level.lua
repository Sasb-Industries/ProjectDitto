-- The EVOLUTION page of the friendship families now gives levels (and hours for EEVEE).
test(function()
    newgame()
    kmenNationalDex()
    local species = {{"golbat", 42}, {"chansey", 113}, {"eevee", 133}, {"pichu", 172}, {"togepi", 175}}
    for _, s in ipairs(species) do kdexSet(s[2], true) end
    kdexSet(196, true); kdexSet(197, true); kdexSet(169, true)
    for _, s in ipairs(species) do
        kdexOpen(s[2], 42)
        press(KEY.RIGHT, 1, 30)
        expect(kdexState() and kdexState().page == 1, s[1] .. ": EVOLUTION page")
        shot("kdex_evo_" .. s[1])
        press(KEY.B, 1, 150)
        kdexClose()
    end
end)
