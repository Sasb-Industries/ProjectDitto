-- Faster FAST text, shorter battle pauses, quicker saving. Logs the frame counts.
local function printing() return emu:read8(sym("sTextPrinters") + 0x1B) == 1 end

local function setSpeed(v)
    local a = emu:read32(SYM.gSaveBlock2Ptr) + 0x14
    emu:write16(a, (emu:read16(a) & ~7) | v)
end

-- Frames the first page of Dewford's water hint takes to print.
local function textFrames()
    warp(C.MAP_DEWFORD_TOWN, 13, 9)
    face(KEY.RIGHT)
    hold(KEY.A, 4)
    local n = 0
    while not printing() do wait(1); n = n + 1; if n > 200 then return -1 end end
    n = 0
    while printing() and n < 2000 do
        wait(1); n = n + 1
        if emu:read8(sym("sTextPrinters") + 0x1C) ~= 0 then break end -- waiting for A
    end
    dismiss()
    return n
end

-- Frames for one attack in a wild battle against a sleeping Pokemon with 1 HP.
local function battleFrames()
    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    cmd(14, C.SPECIES_ZIGZAGOON, 3, 0)
    local n = 0
    while overworld() and n < 2000 do wait(1); n = n + 1 end
    n = 0
    while not overworld() and n < 6000 do
        hold(KEY.A, 2); wait(4); n = n + 8
    end
    wait(60)
    return n
end

test(function()
    -- newgame() sets MID afterwards, so read the game's own default from a raw start.
    repeat
        if emu:read32(MB) ~= MAGIC then emu:write32(MB, MAGIC); emu:write16(MB + 4, CMD.NEW_GAME) end
        wait(1)
    until emu:read32(MB) == MAGIC and emu:read16(MB + 4) == 0
    wait(120)
    local speed = emu:read16(emu:read32(SYM.gSaveBlock2Ptr) + 0x14) & 7
    expect(speed == 2, "a new game starts on FAST text (" .. speed .. ")")
    newgame()
    givemon(C.SPECIES_GYARADOS, 50, C.MOVE_BITE)

    setSpeed(1); local mid = textFrames()
    setSpeed(2); local fast = textFrames()
    log("text frames: MID " .. mid .. ", FAST " .. fast)
    expect(fast > 0 and fast * 4 < mid, "FAST prints much faster than MID")

    setSpeed(1)
    local b = battleFrames()
    log("battle frames: " .. b)

    warp(C.MAP_LITTLEROOT_TOWN, 10, 12)
    hold(KEY.START, 4); wait(40)
    press(KEY.DOWN, 2)
    hold(KEY.A, 4); wait(240)
    shot("kqol_save_ask")
    hold(KEY.A, 4)
    local n = 0
    repeat wait(10); n = n + 10 until control() or n > 1500
    log("save frames: " .. n)
    expect(control(), "the game saved and returned control")
end)
