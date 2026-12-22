"""A single battle to the end, Lv. 50, from a Hoenn counter and a Sevii one;
then an open-level double battle. Level caps are on, with no badges."""
from linklib import *

L = start("battle")
oldale, one_island, mewtwo, latios, magikarp, wurmple = C(
    "MAP_OLDALE_TOWN_POKEMON_CENTER_2F", "MAP_ONE_ISLAND_POKEMON_CENTER_2F",
    "SPECIES_MEWTWO", "SPECIES_LATIOS", "SPECIES_MAGIKARP", "SPECIES_WURMPLE")
psychic, splash, surf = C("MOVE_PSYCHIC", "MOVE_SPLASH", "MOVE_SURF")


def cap(p, value):
    """Test hook 18: the badge level cap on; returns (cap, disobeyed, checks)."""
    L.cmd(p, "LEVEL_CAP", value)
    mb = L.sym["gDittoTest"]
    return [L.u(p, mb + 10 + 2 * i, 2) for i in range(3)]


def battle(tag, centers, parties, level50, double):
    setup(L, centers, parties)
    before = [L.party(p) for p in (0, 1)]
    for p in (0, 1):
        cap(p, 1)
    L.hold("UP", frames=2, gap=20)
    talk(L, tag)
    choose_colosseum(L, tag, level50, double)
    save_and_wait(L, tag)
    confirm(L, tag)
    enter_battle(L, tag)
    L.run(900)
    L.shot(f"{tag}_start")
    levels = [L.party(1, "gEnemyParty")[0]["level"], L.party(0, "gPlayerParty")[0]["level"]]
    for turn in range(120):
        if all(L.u(p, L.sym["gBattleOutcome"], 1) for p in (0, 1)):
            break
        L.press("A", gap=60)
        if turn == 8:
            L.shot(f"{tag}_fighting")
    L.shot(f"{tag}_end")
    outcome = [L.u(p, L.sym["gBattleOutcome"], 1) & 0x7F for p in (0, 1)]
    for _ in range(6):
        L.press("A", gap=200)
    L.run(900)
    L.shot(f"{tag}_after")
    leave_colosseum(L, tag)
    for p, (home, _) in enumerate(centers):
        L.expect(L.map(p) == home, f"console {p} is back in its own Center")
    return before, levels, outcome


before, levels, outcome = battle("s", [(oldale, UPSTAIRS), (one_island, UPSTAIRS)],
                                 [[(mewtwo, 80, psychic)], [(magikarp, 40, splash)]], level50=True, double=False)
L.expect(levels == [50, 50], f"the Lv. 80 Pokemon fought as Lv. 50 on both consoles {levels}")
L.expect(outcome == [1, 2], f"one console won and the other lost {outcome}")
for p in (0, 1):
    checks = cap(p, 2)
    L.expect(checks[1] == 0 and checks[2] == 0, f"console {p}: no obedience check in a link battle {checks}")
    L.expect(L.party(p)[0]["level"] == before[p][0]["level"] and L.party(p)[0]["hp"] == L.party(p)[0]["maxHp"],
             f"console {p} has its own party back, level {L.party(p)[0]['level']}")

L.close()
again = start("battle_double")
again.failures, L = L.failures, again
before, levels, outcome = battle("d", [(one_island, UPSTAIRS), (oldale, UPSTAIRS)],
                                 [[(mewtwo, 80, surf), (latios, 80, surf)], [(magikarp, 40, splash), (wurmple, 40, splash)]],
                                 level50=False, double=True)
L.expect(levels == [80, 80], f"open level keeps Lv. 80 {levels}")
L.expect(outcome == [1, 2], f"the double battle was fought to the end {outcome}")
finish(L)
