"""The cable pulled in the middle of a trade and of a battle: both games must
keep their own Pokemon after a restart. In the emulator only the second console
shows the link error screen; the first one waits (see README.md)."""
from linklib import *

oldale, mudkip, zig = C("MAP_OLDALE_TOWN_POKEMON_CENTER_2F", "SPECIES_MUDKIP", "SPECIES_ZIGZAGOON")
parties = [[(mudkip, 60), (zig, 20)], [(zig, 30), (mudkip, 20)]]
failures = 0


def pulled(L, tag, before):
    L.send("unplug")
    L.run(900)
    L.shot(f"{tag}_pulled")
    L.press("A", gap=300, times=4)
    L.run(1800)
    L.shot(f"{tag}_later")
    for p in (0, 1):
        print(f"{tag}: console {p} gLinkErrorOccurred = {L.u(p, L.sym['gLinkErrorOccurred'], 1)}")
    reload_saves(L)
    L.shot(f"{tag}_reloaded")
    for p in (0, 1):
        now = [m["species"] for m in L.party(p)[:2]]
        L.expect(now == before[p], f"{tag}: console {p} restarts with its own Pokemon {now}")
        L.expect(L.map(p) == oldale, f"{tag}: console {p} continues in the Center")
    L.close()
    return L.failures


L = start("unplug_trade")
setup(L, [(oldale, UPSTAIRS)] * 2, parties)
before = [[m["species"] for m in L.party(p)[:2]] for p in (0, 1)]
enter_trade_menu(L, "t")
L.press("A", gap=100)
L.press("DOWN", gap=30)
L.press("A", gap=200)
L.press("A", gap=300)
L.run(200)
L.shot("t_before")
failures += pulled(L, "t", before)

L = start("unplug_battle")
setup(L, [(oldale, UPSTAIRS)] * 2, parties)
talk(L, "b")
choose_colosseum(L, "b")
save_and_wait(L, "b")
confirm(L, "b")
enter_battle(L, "b")
L.run(900)
L.shot("b_before")
failures += pulled(L, "b", before)
print(f"{failures} failures; screenshots in build/ditto-link-test/unplug_*")
sys.exit(1 if failures else 0)
