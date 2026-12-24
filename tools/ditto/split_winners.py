#!/usr/bin/env python3
"""Who gains and who loses from the physical/special split (docs/ditto/split_winners.md).

Usage: python3 tools/ditto/split_winners.py [--markdown > docs/ditto/split_winners.md] [--species NAME]

Every Pokemon is scored twice with this game's stats, move powers and learnsets: once with Gen 3's
rule (a move's type decides Attack or Sp. Atk) and once with each move's own category. Only the
rule differs, so the change is the split's alone.

* A move is worth power x accuracy x 1.5 for the user's own type x (2 x base stat + 99), the
  stat's size at Lv 100 with full EVs. Huge Power and Pure Power double Attack; Hustle is x1.5 at
  80% accuracy (for physical moves).
* Two scores: "own type", the average of its best move of each of its own types, and "best four",
  the average of its best four moves of four different types. Moves come from any list: level-up
  (its earlier stages' too), TM and HM, tutor, egg.
* Left out: moves of no fixed power, Hidden Power, those that fail without a set-up (Focus Punch,
  Dream Eater, Snore, Spit Up, Fake Out, Future Sight), and Explosion and Self-Destruct. Moves that
  lose a turn count half, multi-hit moves their average. Fairy did not exist in Gen 3, so its moves
  are scored by their own category both ways.
* Not scored: how well it takes hits, side effects, status moves, abilities other than those above.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import check_dex  # noqa: E402
import check_dex_pages as pages  # noqa: E402
import export_dex_sheet as sheet  # noqa: E402

SPECIAL_TYPES = {"FIRE", "WATER", "GRASS", "ELECTRIC", "PSYCHIC", "ICE", "DRAGON", "DARK"}
SKIP = {"OHKO", "SELF", "EXPLOSION", "FOCUS_PUNCH", "DREAM_EATER", "SNORE", "SPIT_UP", "FAKE_OUT", "FUTURE_SIGHT",
        "BEAT_UP", "HIDDEN_POWER", "WEATHER_BALL", "ERUPTION"}
FACTOR = {"MULTI_HIT": 3, "DOUBLE_HIT": 2, "TWINEEDLE": 2, "TRIPLE_KICK": 6, "RECHARGE": .5, "SOLAR_BEAM": .5,
          "RAZOR_WIND": .5, "SKULL_BASH": .5, "SKY_ATTACK": .5, "SEMI_INVULNERABLE": .5}
OWN, ALL = 5, 3  # percent; smaller changes in the own-type score and in the best four count as none


def moves():
    out = {}
    for name, body in re.findall(r"\[MOVE_(\w+)\]\s*=\s*\{(.*?)\n    \}", pages.read("src/data/battle_moves.h"), re.S):
        def get(key):
            return re.search(rf"\.{key}\s*=\s*(\w+)", body).group(1)
        effect, power = get("effect")[7:], int(get("power"))
        if power <= 1 or effect in SKIP or name == "STRUGGLE":
            continue
        accuracy = int(get("accuracy")) or 100
        kind = get("type")[5:]
        now = get("category") == "MOVE_CATEGORY_PHYSICAL"
        before = now if kind == "FAIRY" else kind not in SPECIAL_TYPES
        out[pages.MOVES["MOVE_" + name]] = (name.replace("_", " "), kind, power * FACTOR.get(effect, 1) * accuracy / 100, before, now)
    return out


def best(species, types, atk, spa, hustle, known, table, rule):
    """[(value, move, type, physical)] of the best four types, and the best move of each own type."""
    by_type = {}
    for m in known:
        if m not in table:
            continue
        name, kind, worth, *physical = table[m]
        phys = physical[rule]
        value = worth * (1.5 if kind in types else 1) * ((atk * (1.2 if hustle else 1)) if phys else spa)
        if kind not in by_type or value > by_type[kind][0]:
            by_type[kind] = (value, name, kind, phys)
    top = sorted(by_type.values(), reverse=True)[:4]
    return top, [by_type[t] for t in types if t in by_type]


def build():
    table = moves()
    lists = pages.tables()
    report = check_dex.Report()
    parents = report.all.parents
    evolves = {a for a, _, _, _ in report.d.evos}
    rows = []
    for number, name, t1, t2, abil, base in sorted(sheet.build()[0]):
        sp = next(s for s, n in SHOWN.items() if n == name)
        known, stage = set(), sp
        while True:
            for f in lists[:3] if stage == sp else lists[:1]:
                known |= {m for m, _ in f("SPECIES_" + stage)}
            if not parents.get(stage):
                break
            stage = parents[stage][0][0]
        known |= {m for m, _ in lists[3]("SPECIES_" + sp)}
        first = abil.split(", ")[0]
        atk, spa = 2 * base[1] + 99, 2 * base[3] + 99
        if first in ("HUGE POWER", "PURE POWER"):
            atk *= 2
        types = [t.upper() for t in (t1, t2) if t]
        old, own_old = best(sp, types, atk, spa, first == "HUSTLE", known, table, 0)
        new, own_new = best(sp, types, atk, spa, first == "HUSTLE", known, table, 1)
        if not old:
            change = 0
        else:
            change = 100 * (sum(v[0] for v in new) / sum(v[0] for v in old) - 1)
        own = 100 * (sum(v[0] for v in own_new) / sum(v[0] for v in own_old) - 1) if own_old else 0
        rows.append({"own_change": own, "no": number, "sp": sp, "name": name, "types": "/".join(filter(None, (t1, t2))), "atk": base[1], "spa": base[3],
                     "change": change, "old": old, "new": new, "own": list(zip(own_old, own_new)), "final": sp not in evolves})
    return rows


def reasons(r):
    """The own-type moves that changed, else the changed members of the best four."""
    out = []
    for a, b in r["own"]:
        if a[1:] != b[1:] or abs(b[0] / a[0] - 1) > .01:
            pct = round(100 * (b[0] / a[0] - 1))
            how = "same strength" if pct == 0 else f"{pct:+d}%"
            out.append(f"{b[2].capitalize()} {how} ({a[1].title()} on {'Atk' if a[3] else 'Sp. Atk'}"
                       + (f" to {b[1].title()} on {'Atk' if b[3] else 'Sp. Atk'})" if a[1:] != b[1:] else ")"))
    if not out:
        gone = [m for m in r["old"] if m[1:] not in [n[1:] for n in r["new"]]]
        come = [m for m in r["new"] if m[1:] not in [n[1:] for n in r["old"]]]
        for m in come:
            stat = "Atk" if m[3] else "Sp. Atk"
            out.append(f"{m[1].title()} now on {stat}" if m[1] in [g[1] for g in gone] else f"{m[1].title()} on {stat} comes in")
        out += [f"{g[1].title()} drops out" for g in gone if g[1] not in [m[1] for m in come]]
    return "; ".join(out)


def shown(percent):
    return f"{percent:+.0f}%" if round(percent) else "0"


def table_of(rows):
    print("| No. | Pokémon | Type | Atk | Sp. Atk | Own type | Best four | What changed |\n|---|---|---|---|---|---|---|---|")
    for r in rows:
        print(f"| {r['no']} | {r['name']} | {r['types']} | {r['atk']} | {r['spa']} | {shown(r['own_change'])} | {shown(r['change'])} | {reasons(r)} |")
    print()


SHOWN = sheet.names_in("src/data/text/species_names.h", "SPECIES_")


def main():
    rows = build()
    if "--species" in sys.argv:
        r = next(r for r in rows if r["sp"] == sys.argv[sys.argv.index("--species") + 1])
        for k, v in r.items():
            print(k, v)
        return
    by_own = [r for r in rows if abs(r["own_change"]) >= OWN]
    rest = [r for r in rows if abs(r["own_change"]) < OWN and abs(r["change"]) >= ALL]
    up = sorted((r for r in by_own if r["own_change"] > 0), key=lambda r: -r["own_change"])
    down = sorted((r for r in by_own if r["own_change"] < 0), key=lambda r: r["own_change"])
    other_up = sorted((r for r in rest if r["change"] > 0), key=lambda r: -r["change"])
    other_down = sorted((r for r in rest if r["change"] < 0), key=lambda r: r["change"])
    same = [r for r in rows if abs(r["own_change"]) < OWN and abs(r["change"]) < ALL]
    groups = (("Winners", up), ("Losers", down), ("Small winners, through moves of other types", other_up),
              ("Small losers, through moves of other types", other_down))
    assert sum(len(g) for _, g in groups) + len(same) == 386
    if "--markdown" not in sys.argv:
        for title, group in groups:
            print(title, len(group))
            for r in group:
                print(f"  {r['own_change']:+5.0f}% {r['change']:+5.0f}% {r['name']:11}{'*' if r['final'] else ' '} {r['atk']:3} {r['spa']:3}  {reasons(r)}")
        print("SAME", len(same))
        return
    print("# Winners and losers of the physical/special split\n")
    print("Generated by `tools/ditto/split_winners.py --markdown`; re-run it after changing stats, moves or learnsets, and do not edit by hand.\n")
    print("How hard each Pokémon hits in this game, against the same stats and moves under Gen 3's rule, where a move's type decided "
          "whether it used Attack or Sp. Atk.\n")
    print("- **Own type:** its best move of each of its own types. The first two lists are sorted by this.\n"
          "- **Best four:** its best four moves of different types. This is smaller, because a Pokémon can switch to another move.\n")
    print("Both count power, accuracy and the own-type bonus, but not bulk, side effects or status moves: the lists say who hits harder, "
          "not who is better overall. The script's header has the exact rules. [split_moves.md](split_moves.md) is an older look at level-up moves only.\n")
    print("| Result | Pokémon |\n|---|---|")
    for title, group in groups:
        print(f"| {title} | {len(group)} |")
    print(f"| No real change (own type under {OWN}%, best four under {ALL}%) | {len(same)} |\n")
    for title, group in groups:
        for part, final in (("fully evolved", True), ("not fully evolved", False)):
            chosen = [r for r in group if r["final"] == final]
            if chosen:
                print(f"## {title}: {part}\n")
                table_of(chosen)
    print("## No real change\n")
    print(", ".join(r["name"] for r in same) + ".")


if __name__ == "__main__":
    main()
