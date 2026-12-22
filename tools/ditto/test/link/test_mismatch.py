"""Two copies with different data versions refuse each other; nothing is exchanged."""
from linklib import *
import shutil

out = REPO / "build/ditto-link-test/mismatch"
out.mkdir(parents=True, exist_ok=True)
other = out / "other.gba"
rom = bytearray(runner.ROM.read_bytes())
# Change the other copy's data fingerprint, the 32-bit value the handshake sends.
header = (REPO / "include/constants/ditto_link_fingerprint.h").read_text()
value = int(header.split("DITTO_LINK_FINGERPRINT", 1)[1].split()[0].rstrip("uU"), 16).to_bytes(4, "little")
hits = [i for i in range(0, len(rom), 4) if rom[i:i + 4] == value]
assert hits, "fingerprint not found in the ROM"
for i in hits:
    rom[i] ^= 1
other.write_bytes(rom)

L = Link(out / "work", out, roms=[runner.ROM, other])
oldale, mudkip, zig = C("MAP_OLDALE_TOWN_POKEMON_CENTER_2F", "SPECIES_MUDKIP", "SPECIES_ZIGZAGOON")
setup(L, [(oldale, UPSTAIRS)] * 2, [[(mudkip, 60), (zig, 20)]] * 2)
before = [L.party(p) for p in (0, 1)]
talk(L, "x")
L.press("A", gap=150)
save_and_wait(L, "x")
confirm(L, "x")
L.run(600)
L.shot("refused")
L.press("A", gap=300)
L.press("B", times=8, gap=200)
L.run(300)
L.shot("back")
for p in (0, 1):
    L.expect(L.map(p) == oldale and L.party(p) == before[p], f"console {p} stayed in the Center with its party")
    start_pos = L.pos(p)
    L.hold("DOWN", players=(p,), frames=20, gap=30)
    L.expect(L.pos(p) != start_pos, f"console {p} can walk again")
finish(L)
