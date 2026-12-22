-- Emy's trade: a wrong Pokemon and a male DRAGONAIR are refused; a female one becomes DORIS.
local function female(i) return (emu:read32(sym("gPlayerParty") + i * 100) & 0xFF) < 127 end

test(function()
    ja8Ready()
    for _ = 1, 4 do givemon(C.SPECIES_DRAGONAIR, 40) end
    local m, f
    for i = 2, 5 do if female(i) then f = f or i else m = m or i end end
    expect(m and f, "a male and a female DRAGONAIR to offer")
    warp(C.MAP_BLACKTHORN_EMYS_HOUSE, 2, 4); face(KEY.UP)
    local function offer(slot, tag)
        interact(); wait(30)
        expect(ja1UntilPartyMenu(), "party menu (" .. tag .. ")")
        for _ = 1, slot do hold(KEY.DOWN, 4); wait(15) end
        shot("ja8_emy_pick_" .. tag)
        hold(KEY.A, 4); wait(150)
        shot("ja8_emy_" .. tag)
    end
    offer(0, "mewtwo"); ja1Mash(nil, 60)
    expect(not flag(C.FLAG_JOHTO_A8_EMY_TRADE_DONE), "the wrong species is refused")
    offer(m, "male"); ja1Mash(nil, 60)
    expect(not flag(C.FLAG_JOHTO_A8_EMY_TRADE_DONE) and ja1Mon(m + 1) == C.SPECIES_DRAGONAIR, "a male is refused")
    offer(f, "female"); ja1Mash("ja8_emy_scene", 400, 20)
    expect(flag(C.FLAG_JOHTO_A8_EMY_TRADE_DONE), "traded")
    expect(ja1Mon(f + 1) == C.SPECIES_DODRIO, "DORIS the DODRIO arrived (" .. ja1Mon(f + 1) .. ")")
    interact(); wait(30); shot("ja8_emy_after")
end)
