-- The Pokedex area screen only shows regions the player has been to; Hoenn always. With one region UP and DOWN
-- do nothing; with more they skip the unvisited ones.
local function open() kmenDexArea(19, 19) end

-- A checksum of the background half of video memory (tiles and tilemaps), which each region loads afresh.
local function grab()
    local sum = 0
    for i = 0, 0xFFFF, 4 do sum = (sum * 31 + emu:read32(0x06000000 + i)) % 2147483647 end
    return sum
end
local function same(a, b) return a == b end

test(function()
    newgame()
    kmenNationalDex()
    givemon(C.SPECIES_RATTATA, 5)
    open()
    local hoenn = grab()
    shot("kan3_dex_only_hoenn")
    press(KEY.DOWN, 1, 150); expect(same(grab(), hoenn), "DOWN does nothing with one region")
    press(KEY.UP, 1, 150); expect(same(grab(), hoenn), "UP does nothing with one region")
    shot("kan3_dex_only_hoenn_after")
    kmenDexClose()
    expect(hascontrol(), "back in the field")

    setflag(C.FLAG_JOHTO_VISITED_NEW_BARK_TOWN) -- Johto, not Kanto
    open()
    hoenn = grab()
    press(KEY.DOWN, 1, 150)
    local johto = grab()
    shot("kan3_dex_johto")
    expect(not same(johto, hoenn), "DOWN changes the picture")
    press(KEY.DOWN, 1, 150)
    expect(same(grab(), hoenn), "and DOWN again is Hoenn: Kanto and Sevii are skipped")
    press(KEY.UP, 1, 150)
    expect(same(grab(), johto), "UP goes back to Johto")
    kmenDexClose()
    expect(hascontrol(), "back in the field")
end)
