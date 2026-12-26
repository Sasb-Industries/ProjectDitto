-- KIYO's training in Mt. Mortar (src/ditto_master.c). Names start with "kmst".
KMST_STATS = {"HP", "ATTACK", "DEFENSE", "SPEED", "SP. ATK", "SP. DEF"} -- MON_DATA_HP_IV order
local ORDERS = {"GAEM", "GAME", "GEAM", "GEMA", "GMAE", "GMEA", "AGEM", "AGME", "AEGM", "AEMG", "AMGE", "AMEG",
                "EGAM", "EGMA", "EAGM", "EAMG", "EMGA", "EMAG", "MGAE", "MGEA", "MAGE", "MAEG", "MEGA", "MEAG"}

-- The drafted teams, read from docs/ditto/iv_master.md: [stat name] = {{species, first level}, ...}
function kmstTeams()
    local t, cur = {}, nil
    for line in io.lines(OUT .. "/../../docs/ditto/iv_master.md") do
        local h = line:match("^### (.+)$")
        if h then cur = {}; t[h] = cur elseif line:match("^## ") then cur = nil end
        local lv, name = line:match("^| (%d+) | ([%w ]+) |")
        if cur and lv then cur[#cur + 1] = {ktrSpeciesId("SPECIES_" .. name:upper():gsub(" ", "_")), tonumber(lv)} end
    end
    return t
end

-- The six IVs of a party slot (0-based), and its experience.
function kmstIVs(slot)
    local p = sym("gPlayerParty") + slot * 100
    local pers = emu:read32(p)
    local key = pers ~ emu:read32(p + 4)
    local order = ORDERS[(pers % 24) + 1]
    local w = emu:read32(p + 0x20 + (order:find("M") - 1) * 12 + 4) ~ key
    local iv = {}
    for i = 0, 5 do iv[i + 1] = (w >> (5 * i)) & 31 end
    return iv, emu:read32(p + 0x20 + (order:find("G") - 1) * 12 + 4) ~ key
end

function kmstParty() return emu:read8(sym("gPlayerPartyCount")) end

-- One Pokemon in slot 0 with no perfect IV, and a hurt second one that must not change.
function kmstReady(level, move)
    setflag(C.FLAG_SYS_POKEMON_GET)
    for _ = 1, 20 do
        cmd(7)
        givemon(C.SPECIES_PIDGEOT, level, move)
        local ok = true
        for _, v in ipairs(kmstIVs(0)) do if v == 31 then ok = false end end
        if ok then break end
    end
    givemon(C.SPECIES_RATTATA, 5, C.MOVE_TACKLE)
    keSetHp(2, 3)
    setflag(C.FLAG_JOHTO_A6_GOT_TYROGUE)
    kjtBeatAll()
    repel()
    ktrSetBattleStyle()
end

function kmstTalk()
    warp(C.MAP_MOUNT_MORTAR_B1F, 16, 5); wait(60)
    face(KEY.UP); hold(KEY.A, 4); wait(40)
end

-- Presses A until the message on screen contains `what` (true), or a battle starts or control returns.
function kmstUntil(what, limit)
    for _ = 1, (limit or 80) do
        if keMessage():find(what, 1, true) then return true end
        hold(KEY.A, 4); wait(36)
    end
    log("wanted: " .. what .. ", have: " .. keMessage()); return false
end

-- At "What does it lack?": picks stat 1-6.
function kmstPick(stat)
    if not kmstUntil("does it lack") then return false end
    wait(200)
    if stat == 6 then shot("kmst_stats") end
    for _ = 1, stat - 1 do hold(KEY.DOWN, 4); wait(12) end
    hold(KEY.A, 4); wait(40)
    return true
end

function kmstToBattle()
    for _ = 1, 150 do
        if ktrInBattle() and ktrEnemy(1) then return true end
        hold(KEY.A, 4); wait(16)
    end
    return false
end

-- Wins the running bout: the foe is always at 1 HP and the pupil at full.
function kmstWinBout()
    local bm = sym("gBattleMons")
    for _ = 1, 400 do
        if not ktrInBattle() then return true end
        if emu:read16(bm + 0x58 + 0x28) > 1 then emu:write16(bm + 0x58 + 0x28, 1) end
        if emu:read16(bm + 0x28) > 0 then emu:write16(bm + 0x28, emu:read16(bm + 0x2C)) end
        -- never a loss by bad luck: the pupil is sturdy, the foe slow
        emu:write16(bm + 4, 999); emu:write16(bm + 10, 999); emu:write16(bm + 0x58 + 6, 1)
        emu:write16(sym("gDisableStructs") + 4, 0)
        hold(KEY.A, 4); wait(16)
    end
    return false
end

-- Wins all five bouts, checking each foe. `late`: level 100.
function kmstWinStat(stat, late)
    local team = kmstTeams()[KMST_STATS[stat]]
    for b = 1, 5 do
        if not expect(kmstToBattle(), KMST_STATS[stat] .. " bout " .. b .. " starts") then return false end
        wait(30)
        local s, l = ktrEnemy(1)
        local want = late and 100 or team[b][2]
        expect(s == team[b][1] and l == want, ("foe %d Lv %d (wanted %d Lv %d)"):format(s, l, team[b][1], want))
        expect(ktrEnemy(2) == nil and kmstParty() == 1, "one against one")
        if not expect(kmstWinBout(), "bout " .. b .. " won") then return false end
    end
    return true
end

-- Waits for "What will X do?".
function kmstMenu()
    local fns = kitmSymAll("HandleInputChooseAction")
    for i = 1, 400 do
        local fn = emu:read32(sym("gBattlerControllerFuncs")) & ~1
        for _, a in ipairs(fns) do if fn == a then wait(30); return true end end
        if i % 4 == 0 then hold(KEY.A, 2) end
        wait(20)
    end
    return false
end
