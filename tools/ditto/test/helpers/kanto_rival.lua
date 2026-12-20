-- Helpers for the Kanto rival's name (prefix krv).

-- Runs a few bytes of event script with no NPC, the way helpers/kanto_trainers.lua starts
-- a battle: the bytes go into gBlockSendBuffer and the global script context points at them.
function krvRunScript(bytes)
    local buf = sym("gBlockSendBuffer") + 0x80
    for i, b in ipairs(bytes) do emu:write8(buf + i - 1, b) end
    local ctx = sym("sGlobalScriptContext")
    for o = 0, 115, 4 do emu:write32(ctx + o, 0) end
    emu:write8(ctx + 1, 1) -- SCRIPT_MODE_BYTECODE
    emu:write32(ctx + 8, buf)
    emu:write32(ctx + 92, sym("gScriptCmdTable"))
    emu:write32(ctx + 96, sym("gScriptCmdTableEnd"))
    emu:write8(sym("sLockFieldControls"), 1)
    emu:write8(sym("sGlobalScriptContextStatus"), 0) -- CONTEXT_RUNNING
end

-- Opens the rival naming screen: lockall; special NameKantoRival; waitstate; releaseall; end
function krvOpenNamingScreen()
    local id = sym("SPECIAL_NameKantoRival")
    krvRunScript({0x69, 0x25, id & 0xFF, id >> 8, 0x27, 0x6B, 0x02})
    wait(150)
end
