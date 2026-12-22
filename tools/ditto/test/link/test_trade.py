"""One trade, from a Kanto counter and a Johto one; then both saves are reloaded."""
from linklib import *

L = start("trade")
viridian, violet, chiko, zig, mew = C("MAP_VIRIDIAN_CITY_POKEMON_CENTER_2F", "MAP_VIOLET_POKECENTER_1F",
                                      "SPECIES_CHIKORITA", "SPECIES_ZIGZAGOON", "SPECIES_MEW")
setup(L, [(viridian, UPSTAIRS), (violet, JOHTO)], [[(chiko, 60), (zig, 20)], [(mew, 30), (zig, 20)]])
L.edit(0, 0, nickname="LEAFY", kurt_ball=4, met_location=200)
L.edit(1, 0, fateful=1)
sent = [L.party(0)[0], L.party(1)[0]]
L.expect(not owned(L, 0, 151) and not owned(L, 1, 152), "neither Pokedex has the other's Pokemon yet")

enter_trade_menu(L, "t")
L.shot("menu")
L.press("A", gap=100)
L.press("DOWN", gap=30)
L.press("A", gap=200)
L.shot("ask")
L.press("A", gap=300)
L.run(900)
L.shot("moving")
for _ in range(6):
    L.press("A", gap=300)
L.run(900)
L.shot("traded")

KEPT = ["species", "nickname", "otName", "otId", "personality", "kurtBall", "ball", "metLocation", "metLevel",
        "fateful", "level"]


def same(a, b):
    return all(a[k] == b[k] for k in KEPT)


for p in (0, 1):
    got = L.party(p)[0]
    L.expect(same(got, sent[1 - p]), f"console {p} holds the other's Pokemon with ball, met place, mark and name")
    L.expect(owned(L, p, sent[1 - p]["species"]), f"console {p}'s Pokedex registered it")

L.press("DOWN", times=3)
L.press("RIGHT", times=2)
L.press("A", gap=200)
L.press("A", gap=300)
L.run(900)
leave_trade_room(L, "t")
for p, (home, spot) in enumerate([(viridian, (9, 4)), (violet, JOHTO)]):
    L.expect(L.map(p) == home and L.pos(p) == spot, f"console {p} is back in its own Center at {L.pos(p)}")

reload_saves(L)
L.shot("reloaded")
for p, home in enumerate([viridian, violet]):
    L.expect(L.map(p) == home, f"console {p} continues in its own Center")
for p in (0, 1):
    L.expect(same(L.party(p)[0], sent[1 - p]) and L.party(p)[1]["species"] == zig,
             f"console {p}'s save holds the trade after a restart")
finish(L)
