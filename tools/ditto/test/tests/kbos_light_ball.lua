-- Light Ball doubles Pikachu's Attack as well as its Sp. Atk (Gen 4). Damage with and without
-- it, same seed, against the hand-computed roll.
MAX_FRAMES = 60 * 60 * 20

test(function()
    newgame()
    local function check(tag, move, o)
        for seed = 31, 45 do
            local plain, c1, a, d = kbosHit(move, 0, seed)
            local lit, c2, al, dl = kbosHit(move, C.ITEM_LIGHT_BALL, seed)
            if plain > 0 and lit > 0 and not c1 and not c2 then
                local full = ksplFull(a, d, o)
                local fullLit = ksplFull({atk = al.atk * 2, spa = al.spa * 2, level = al.level}, dl, o)
                log(string.format("stats %d %d %d %d / %d %d %d %d", a.atk, a.spa, d.def, d.spd, al.atk, al.spa, dl.def, dl.spd))
                log(string.format("%s: without %d (%d max), with %d (%d max)", tag, plain, full, lit, fullLit))
                expect(ksplFits(plain, full), tag .. " without: " .. plain)
                expect(ksplFits(lit, fullLit), tag .. " with: " .. lit)
                expect(lit > plain * 17 // 10, tag .. ": doubled")
                return
            end
        end
        expect(false, tag .. ": no ordinary hit")
    end
    check("Volt Tackle (physical)", C.MOVE_VOLT_TACKLE, {power = 120, physical = true, stab = true})
    check("Thunderbolt (special)", C.MOVE_THUNDERBOLT, {power = 95, physical = false, stab = true})
end)
