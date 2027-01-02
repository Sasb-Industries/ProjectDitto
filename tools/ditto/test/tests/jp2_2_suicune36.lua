-- Route 36's Suicune sighting from both of its tiles: it leaps away over the rocks ending no leap on them.
test(function()
    ja2Start()
    ja2BeatMost()
    setflag(C.FLAG_JOHTO_STORY_FOUGHT_SUDOWOODO)
    for i, x in ipairs({20, 22}) do
        setvar(C.VAR_JOHTO_SUICUNE_CHASE, 3)
        clearflag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36)
        warp(C.MAP_ROUTE_36, x, 8)
        wait(20)
        local bad = emu:read16(SYM.gDittoBadStepCount)
        emu:setKeys(KEY.UP); wait(20); emu:setKeys(0)
        wait(60); shot("jp2_2_suicune_" .. x)
        for _ = 1, 20 do wait(20); if hascontrol() then break end end
        expect(hascontrol(), "control back (" .. where() .. ")")
        expect(var(C.VAR_JOHTO_SUICUNE_CHASE) == 4, "the chase moved on (" .. var(C.VAR_JOHTO_SUICUNE_CHASE) .. ")")
        expect(flag(C.FLAG_JOHTO_HIDE_SAW_SUICUNE_ON_ROUTE_36), "Suicune is gone")
        -- (21,7) is the rock the first leap goes over, as in Crystal
        expect(jp2Bad(bad) == "1@21,7", "only the leap over the rock from (" .. x .. ",7): " .. jp2Bad(bad))
    end
end)
