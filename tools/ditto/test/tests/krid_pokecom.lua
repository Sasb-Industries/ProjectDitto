-- The POKéCOM office no longer talks of mobile phones or wireless adapters.
test(function()
    newgame()
    local seen = 0
    local office = {{4, 29, KEY.UP, "scientist1"}, {6, 27, KEY.RIGHT, "scientist2"}, {6, 29, KEY.RIGHT, "scientist3"},
        {6, 27, KEY.UP, "computer1"}, {6, 29, KEY.UP, "computer2"}, {3, 27, KEY.UP, "computer3"}}
    for _, o in ipairs(office) do
        warp(C.MAP_POKECOM_CENTER_ADMIN_OFFICE_MOBILE, o[1], o[2])
        face(o[3]); interact()
        local all = kshipRead("krid_pokecom_" .. seen)
        dismiss()
        seen = seen + 1
        expect(all ~= "" and not all:lower():find("wireless") and not all:lower():find("mobile phone"), o[4] .. ": " .. all)
    end
end)
