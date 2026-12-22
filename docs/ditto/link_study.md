# What a cable link exchanges (study for the 1.0 link)

Scope: two consoles, classic cable, both on this game with the same data. Sizes read from the code; "tested" means run in two mGBA cores (`tools/ditto/test/link/`).

| Exchanged | Still fits? |
|---|---|
| Player block (handshake) | Yes. Grew to 72 bytes (buffer 256): our magic, data fingerprint and version were appended. Tested in a trade. |
| Trainer card | Yes, 100 bytes, unchanged. |
| Parties, `struct Pokemon` | Yes, 100 bytes each. The Kurt ball sits in spare bits, so ball, met place, fateful mark and nickname travel. Tested in a trade. |
| Mail, gift ribbons | Yes, sizes unchanged (read only). |
| Battle: RNG seed, parties, controller buffers | Yes (read only). Species, move and item ids differ from Emerald's tables, which the fingerprint covers. |
| Battle trainer ids | Link opponent is 0xF001, clear of the larger trainer range (read only). |
| Level cap | Off in link battles (read). |
| Pokédex after a trade | Seen and caught are set with or without the National Dex. Tested. |
| Evolution by trade | None in `evolution.h`. |

Closed on purpose: wireless adapter, Union Room, record mixing, Berry Crush and minigames, link contests, Berry Blender link, Frontier link multi.
