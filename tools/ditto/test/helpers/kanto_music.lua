-- Helpers for the Kanto battle music test (tests/kanto_music.lua). Names start with "kmus"
-- so they cannot clash with the other helper files.
--
-- How the playing song is read: gMPlayInfo_BGM (struct MusicPlayerInfo) starts with a
-- pointer to the playing song's header. gSongTable is an array of 8-byte entries
-- {header pointer, music player, music player}, indexed by song id (MUS_*). So the song
-- is playing when gMPlayInfo_BGM.songHeader == gSongTable[id].header.

-- The song id playing on the BGM player (the first table entry with that header), or nil.
function kmusPlaying()
    local header = emu:read32(sym("gMPlayInfo_BGM"))
    local table = sym("gSongTable")
    for id = 0, 900 do
        if emu:read32(table + id * 8) == header then return id end
    end
    return nil
end

-- True if the BGM player is playing song `id` (compares headers, so a song and an alias of
-- it count the same).
function kmusIs(id)
    local header = emu:read32(sym("gMPlayInfo_BGM"))
    return header ~= 0 and emu:read32(sym("gSongTable") + id * 8) == header
end

-- Waits up to `frames` for song `id` to start playing. True if it did.
function kmusWaitFor(id, frames)
    for _ = 1, frames do
        if kmusIs(id) then return true end
        wait(1)
    end
    return kmusIs(id)
end

-- Starts a trainer battle and checks the battle song once the battle's main loop runs.
function kmusTrainer(name, id, song, songName, shotName)
    expect(ktrStartBattle(id), name .. ": the battle started")
    wait(120)
    expect(kmusWaitFor(song, 400), string.format("%s plays %s (playing id %s)",
        name, songName, tostring(kmusPlaying())))
    shot(shotName)
end
