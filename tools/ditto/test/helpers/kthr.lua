-- The thread between the regions (docs/ditto/story_thread.md): watching the message box.
-- kthrWatch({name = "part of the line"}) makes every A/B press wait for the page on screen to
-- finish printing and screenshot it (build/ditto-test/kthr_<name>_<n>.png) while the message
-- being shown holds that part. kthrSaw(name) is the number of pages shot.

local kthrNeedles, kthrPages, kthrDone = nil, {}, {}

local function kthrMessage()
    local a, out = sym("gStringVar4"), {}
    for i = 0, 999 do
        local c = emu:read8(a + i)
        if c == 0xFF then break end
        if c >= 0xBB and c <= 0xD4 then out[#out + 1] = string.char(65 + c - 0xBB)
        elseif c >= 0xD5 and c <= 0xEE then out[#out + 1] = string.char(97 + c - 0xD5)
        elseif c >= 0xA1 and c <= 0xAA then out[#out + 1] = string.char(48 + c - 0xA1)
        elseif c == 0xAD then out[#out + 1] = "."
        elseif c == 0xB8 then out[#out + 1] = ","
        elseif c == 0xB4 then out[#out + 1] = "'"
        else out[#out + 1] = " " end
    end
    return (table.concat(out):gsub("%s+", " "))
end

local kthrHold = nil
function kthrWatch(needles)
    kthrNeedles = needles
    if kthrHold then return end
    kthrHold = hold
    hold = function(keys, frames)
        if kthrNeedles and (keys == KEY.A or keys == KEY.B) then
            local msg = kthrMessage()
            for name, needle in pairs(kthrNeedles) do
                -- with a box open: the buffer keeps the last message between talks
                if msg:find(needle, 1, true) and not hascontrol() then
                    local printer = sym("sTextPrinters")
                    local last, same = 0, 0
                    for _ = 1, 900 do
                        local p = emu:read32(printer)
                        if p == last then same = same + 1 else last, same = p, 0 end
                        if same >= 40 then break end
                        wait(1)
                    end
                    local key = name .. ":" .. last
                    if not kthrDone[key] then
                        kthrDone[key] = true
                        kthrPages[name] = (kthrPages[name] or 0) + 1
                        shot("kthr_" .. name .. "_" .. kthrPages[name])
                    end
                end
            end
        end
        kthrHold(keys, frames)
    end
end

function kthrSaw(name) return kthrPages[name] or 0 end
function kthrForget(name)
    kthrPages[name] = nil
    for k in pairs(kthrDone) do if k:sub(1, #name + 1) == name .. ":" then kthrDone[k] = nil end end
end

-- Talks to whatever is in front and plays the text out; true if the watched line came up.
function kthrTalked(name)
    kthrForget(name)
    interact(); dismiss()
    return kthrSaw(name) > 0
end
