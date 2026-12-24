-- Continues a real save on this ROM (run_release.py --save FILE), says what it holds, and proves it
-- can be saved again. Changes nothing outside the emulator's copy.
local function sum(a, n) -- FNV-1a
    local h = 0x811C9DC5
    for i = 0, n - 1 do h = ((h ~ emu:read8(a + i)) * 0x01000193) & 0xFFFFFFFF end
    return string.format("%08x", h)
end
-- The bag's items and amounts; amounts and money are stored XORed with a key the game changes on
-- every load. The pockets run from the Items pocket to the end of the berries.
local function bag()
    local key, out = emu:read32(sb2() + OFF.SaveBlock2_encryptionKey), {}
    for a = sb1() + OFF.SaveBlock1_bagPocket_Items, sb1() + OFF.SaveBlock1_pokeblocks - 4, 4 do
        local item = emu:read16(a)
        if item ~= 0 then out[#out + 1] = item .. "x" .. ((emu:read16(a + 2) ~ key) & 0xFFFF) end
    end
    return table.concat(out, " "), emu:read32(sb1() + OFF.SaveBlock1_money) ~ key
end
local function facts()
    local items, money = bag()
    local s, count = sb2(), emu:read8(SYM.gPlayerPartyCount)
    local badges = 0
    for f = C.FLAG_BADGE01_GET, C.FLAG_BADGE08_GET do if rflag(f) then badges = badges + 1 end end
    local levels = {}
    for i = 0, count - 1 do levels[#levels + 1] = emu:read8(SYM.gPlayerParty + 100 * i + 0x54) end
    return {
        place = where(), badges = badges, levels = table.concat(levels, " "),
        party = sum(SYM.gPlayerParty, 100 * count),
        boxes = sum(emu:read32(SYM.gPokemonStoragePtr), 80 * 30 * 16 + 4),
        -- without the temporary flags, which clear on every map load
        flags = sum(sb1() + OFF.SaveBlock1_flags + 4, 0x120), bag = items, money = money,
        time = emu:read16(s + 0xE) .. ":" .. emu:read8(s + 0x10),
    }
end
local ORDER = {"place", "time", "badges", "levels", "party", "boxes", "flags", "money", "bag"}

test(function()
    expect(emu:loadSaveFile(SAVE, false), "the save file is in") -- the headless emulator loads none by itself
    emu:reset(); wait(60)
    continueGame()
    expect(battleSaveFile() == 1, "the save loads clean (status " .. battleSaveFile() .. ")")
    local before = facts()
    for _, k in ipairs(ORDER) do log(k .. " = " .. tostring(before[k])) end
    expect(emu:read8(SYM.gPlayerPartyCount) > 0, "there is a party")
    wait(60); shot("mysave_1_continued")
    press(KEY.START, 1, 40); press(KEY.UP, 3, 15); shot("mysave_2_menu")
    press(KEY.A, 1, 90); shot("mysave_3_save"); press(KEY.A, 1, 90); press(KEY.A, 1, 90); wait(400)
    mash(free, 40, KEY.B); expect(free(), "saved again")
    softReset(); expect(not free(), "soft reset")
    continueGame()
    expect(battleSaveFile() == 1, "the new save loads clean (status " .. battleSaveFile() .. ")")
    local after = facts()
    for _, k in ipairs({"place", "badges", "levels", "party", "boxes", "money", "bag"}) do
        expect(after[k] == before[k], k .. " is the same after saving")
    end
    shot("mysave_4_again")
end)
