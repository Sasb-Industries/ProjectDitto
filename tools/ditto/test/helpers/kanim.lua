-- Helpers for the tile-animation tests (tests/kanim_*.lua).
--
-- The check: an animated tile range lives in BG VRAM at 0x06000000 + tile * 32. The
-- test reads that range after every emulated frame (kanim_trace), looks each reading up
-- among the frame files the game was built from (the .4bpp files made from FireRed's
-- own PNGs) and then checks the sequence of frames and how long each one stays
-- (kanim_verify). The frame files are byte-copies of FireRed's, so a match means the
-- screen shows FireRed's frame in FireRed's tile slot.

local KANIM_VRAM = 0x06000000

local function kanim_root()
    return (OUT:gsub("/build/ditto%-test/?$", ""))
end

-- Reads dir/0.4bpp .. dir/(n-1).4bpp (dir relative to the repo root) as byte strings.
-- Emerald's own frames are built into build/assets/<dir>/N.png.4bpp: pass suffix ".png.4bpp"
-- and dir "build/assets/data/...".
function kanim_load(dir, n, expectBytes, suffix)
    local out = {}
    for i = 0, n - 1 do
        local path = kanim_root() .. "/" .. dir .. "/" .. i .. (suffix or ".4bpp")
        local f = io.open(path, "rb")
        if not f then error("cannot open " .. path .. " (is the ROM built?)") end
        out[i] = f:read("a"); f:close()
        if expectBytes and #out[i] ~= expectBytes then
            error(path .. ": " .. #out[i] .. " bytes, expected " .. expectBytes)
        end
    end
    return out
end

-- The bytes of `count` tiles starting at tile index `tile`, as a string.
function kanim_snap(tile, count)
    local parts = {}
    local base = KANIM_VRAM + tile * 32
    for i = 0, count * 8 - 1 do
        parts[#parts + 1] = string.pack("<I4", emu:read32(base + i * 4))
    end
    return table.concat(parts)
end

-- Reads the range once per emulated frame for `n` frames; returns the list of readings.
function kanim_trace(tile, count, n)
    local out = {}
    for i = 1, n do
        out[i] = kanim_snap(tile, count)
        wait(1)
    end
    return out
end

-- Checks a trace against a frame list.
--   label    text for messages
--   trace    list of readings from kanim_trace
--   frames   {[0]=bytes,...} from kanim_load
--   seq      the order the game steps through frames (0-based indices), e.g. {0,1,2,1}
--   period   emulated frames each step stays on screen
-- Passes if: every reading after the first update is one of the frames; the observed
-- steps follow `seq` cyclically; every complete step lasts `period` frames; and every
-- frame in `seq` was seen.
function kanim_verify(label, trace, frames, seq, period)
    -- frames with identical bytes count as one
    local canon, byBytes = {}, {}
    for i = 0, #seq * 0 + 64 do
        if frames[i] then
            if not byBytes[frames[i]] then byBytes[frames[i]] = i end
            canon[i] = byBytes[frames[i]]
        end
    end
    -- run-length encode the trace as (frame, length); frame = -1 for no match
    local runs = {}
    for _, snap in ipairs(trace) do
        local k = byBytes[snap] or -1
        local last = runs[#runs]
        if last and last[1] == k then last[2] = last[2] + 1 else runs[#runs + 1] = {k, 1} end
    end
    while runs[1] and runs[1][1] == -1 do table.remove(runs, 1) end  -- before the first update
    expect(#runs >= #seq, label .. ": " .. #runs .. " animation steps seen over " .. #trace .. " frames")
    local unmatched = 0
    for _, r in ipairs(runs) do if r[1] == -1 then unmatched = unmatched + r[2] end end
    expect(unmatched == 0, label .. ": every reading is one of FireRed's frames (" .. unmatched .. " unmatched frames)")
    -- the order: each observed step must be the one after its predecessor in seq
    local nxt = {}
    for i, f in ipairs(seq) do nxt[canon[f]] = nxt[canon[f]] or {}; nxt[canon[f]][canon[seq[i % #seq + 1]]] = true end
    local badOrder = 0
    for i = 2, #runs do
        local a, b = runs[i - 1][1], runs[i][1]
        if not (nxt[a] and nxt[a][b]) then badOrder = badOrder + 1 end
    end
    expect(badOrder == 0, label .. ": steps follow FireRed's frame order (" .. badOrder .. " out of order)")
    -- timing: all complete runs (not the first or last) last exactly `period` frames
    local badTime, lens = 0, {}
    for i = 2, #runs - 1 do
        lens[#lens + 1] = runs[i][2]
        if runs[i][2] ~= period then badTime = badTime + 1 end
    end
    expect(badTime == 0, label .. ": each step lasts " .. period .. " frames (" .. badTime .. " of " .. #lens .. " differ)")
    local seen = {}
    for _, r in ipairs(runs) do seen[r[1]] = true end
    local missing = 0
    for _, f in ipairs(seq) do if not seen[canon[f]] then missing = missing + 1 end end
    expect(missing == 0, label .. ": all " .. #seq .. " steps of the cycle were seen")
end

-- Whole-tile-area fingerprint (hash-free: a table of 32-bit words summed with position),
-- for "does anything animate at all" checks where there is no frame file to compare.
function kanim_checksum(firstTile, count)
    local s, base = 0, KANIM_VRAM + firstTile * 32
    for i = 0, count * 8 - 1 do
        s = (s * 31 + emu:read32(base + i * 4)) % 4294967296
    end
    return s
end
