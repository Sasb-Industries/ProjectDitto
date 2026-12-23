-- A Day-Care parent holding an EVERSTONE always passes on its nature, whatever its gender.
MAX_FRAMES = 60 * 60 * 40

test(function()
    newgame()
    local base = function() return emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestDaycareOffset")) end
    local pidAt = function() return emu:read32(SYM.gSaveBlock1Ptr) + emu:read32(sym("gDittoTestStepCounterOffset")) - 4 end

    -- Puts copies of party slots 1 and 2 in the Day-Care, then walks until `n` eggs have been made.
    local function eggs(n)
        local size = (pidAt() - base()) // 2
        for i = 0, 1 do
            local from = sym("gPlayerParty") + i * 100
            for o = 0, 79 do emu:write8(base() + i * size + o, emu:read8(from + o)) end
        end
        local out = {}
        for _ = 1, 400 do
            if #out >= n then break end
            emu:write32(pidAt(), 0)
            emu:write32(base() + size + size - 4, 0xFE) -- the second parent's steps: an egg is tried at 0xFF
            walk(pos() >= 4 and KEY.LEFT or KEY.RIGHT, 1)
            local pid = emu:read32(pidAt())
            if pid ~= 0 then out[#out + 1] = pid % 25 end
        end
        return out
    end

    warp(C.MAP_ROUTE5_POKEMON_DAY_CARE, 4, 6)
    
    local function party(stoneSlot)
        cmd(7)
        givemon(C.SPECIES_DITTO, 30)
        givemon(C.SPECIES_PIDGEY, 30)
        if stoneSlot then klegHold(stoneSlot, C.ITEM_EVERSTONE) end
        return emu:read32(sym("gPlayerParty")) % 25, emu:read32(sym("gPlayerParty") + 100) % 25
    end
    local function all(list, v) for _, x in ipairs(list) do if x ~= v then return false end end return true end

    for _, slot in ipairs({1, 2}) do
        local d, p = party(slot)
        local got = eggs(8)
        local want = slot == 1 and d or p
        log("stone on slot " .. slot .. " (nature " .. want .. "): " .. table.concat(got, " "))
        expect(#got == 8 and all(got, want), "slot " .. slot .. " passed its nature in all 8 eggs")
    end

    local d, p = party(nil)
    local got = eggs(8)
    log("no stone: " .. table.concat(got, " "))
    expect(#got == 8 and not all(got, d) and not all(got, p), "no stone: natures vary")

    d, p = party(1)
    klegHold(2, C.ITEM_EVERSTONE)
    got = eggs(16)
    log("both (" .. d .. ", " .. p .. "): " .. table.concat(got, " "))
    local a, b = 0, 0
    for _, x in ipairs(got) do
        if x == d then a = a + 1 elseif x == p then b = b + 1 else expect(false, "a nature from neither parent") end
    end
    expect(d == p or (a > 0 and b > 0), "both holding: either parent's (" .. a .. "/" .. b .. ")")
end)
