-- Helpers for the Johto people/items/wild tests (tests/kj_*.lua). Names start with "kj" so
-- they cannot clash with other helper files. They lean on helpers/kanto_events.lua (ke*) and
-- helpers/kanto_wild.lua (kwild*).

-- Talks to the object at (x, y), expects the open message to contain `needle`, saves a
-- screenshot named `shotname` and closes the message. Returns true if all of that held.
function kjTalk(place, x, y, needle, shotname)
    local ok = talkto(x, y) and not hascontrol()
    expect(ok, place .. ": talking to (" .. x .. "," .. y .. ") opened a message (" .. where() .. ")")
    if not ok then return false end
    wait(60)
    local text = keMessage()
    if shotname then shot(shotname) end
    local found = text:find(needle, 1, true) ~= nil
    expect(found, place .. ": message contains '" .. needle .. "' (got '" .. text:gsub("\n", " / ") .. "')")
    dismiss()
    return found
end

-- Reads a sign or hidden item by walking to (x, y), facing `dir` and pressing A.
function kjRead(place, x, y, dir, needle, shotname)
    local ok = keCheckFrom(x, y, dir) and not hascontrol()
    expect(ok, place .. ": checking the sign opened a message (" .. where() .. ")")
    if not ok then return false end
    wait(60)
    local text = keMessage()
    if shotname then shot(shotname) end
    local found = text:find(needle, 1, true) ~= nil
    expect(found, place .. ": sign reads '" .. needle .. "' (got '" .. text:gsub("\n", " / ") .. "')")
    dismiss()
    return found
end

-- Whether the (map, x, y) object with this graphics id and position is drawn.
function kjBall(x, y) return keObjectAt(x, y) ~= nil end
