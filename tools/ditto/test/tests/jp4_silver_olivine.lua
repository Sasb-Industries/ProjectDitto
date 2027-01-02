-- The Johto pass: SILVER by Olivine's gym, from both trigger tiles: drawn as SILVER (he was a
-- swimmer), walks nowhere he should not, and the player steps out of the way.
local function scene(y, from)
    clearflag(C.FLAG_JOHTO_HIDE_RIVAL_OLIVINE_CITY); setflag(C.FLAG_JOHTO_HIDE_RIVAL_OLIVINE_CITY)
    setvar(C.VAR_JOHTO_OLIVINE_RIVAL_SCENE, 0)
    warp(C.MAP_OLIVINE_CITY, 14, y); wait(30)
    step(KEY.LEFT)
    for i = 1, 60 do
        wait(20)
        if i % 3 == 0 then shot("jp4_silver_" .. from .. "_" .. i) end
        if ja5Msg() ~= "" then hold(KEY.A, 4) end
        if hascontrol() and i > 10 then break end
    end
    expect(var(C.VAR_JOHTO_OLIVINE_RIVAL_SCENE) == 1 and hascontrol(), from .. " scene done " .. where())
end

test(function()
    ja5Ready()
    scene(12, "top")
    scene(13, "bottom")
end)
