#!/usr/bin/env python3
"""List what is still unscripted on every Johto map: placeholder stubs, unplaced coordinate
triggers, unported scene scripts and map callbacks, all read from each map's scripts.inc
(the generated block written by import_crystal_events.py).

Usage:
    python3 tools/ditto/list_johto_stubs.py             # one line per map with anything left, then totals
    python3 tools/ditto/list_johto_stubs.py --reasons   # also totals by stub reason
    python3 tools/ditto/list_johto_stubs.py --map NAME  # every stub and trigger of one map
    python3 tools/ditto/list_johto_stubs.py --csv       # machine-readable

Read-only. Needs no Crystal checkout.
"""
import argparse
import json
import re
from collections import Counter
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
STUB = re.compile(r"@ Project Ditto placeholder: needs hand script \((.*?)(?:; Crystal (\w+))?\)\s*$")
TRIG = re.compile(r"@ Crystal trigger not placed: (.*)")
SCENE = re.compile(r"@ Crystal scene script not ported \(.*?\): (.*)")
CALLBACK = re.compile(r"@ Crystal map callback not ported: (.*)")


def scan(name):
    path = REPO / "data/maps" / name / "scripts.inc"
    out = {"stubs": [], "triggers": [], "scenes": [], "callbacks": []}
    if not path.exists():
        return out
    for line in path.read_text().splitlines():
        for rx, key in ((STUB, "stubs"), (TRIG, "triggers"), (SCENE, "scenes"), (CALLBACK, "callbacks")):
            m = rx.match(line)
            if m:
                out[key].append(m.groups() if key == "stubs" else m.group(1))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--reasons", action="store_true")
    ap.add_argument("--map")
    ap.add_argument("--csv", action="store_true")
    a = ap.parse_args()
    maps = json.loads((REPO / "tools/ditto/import_crystal.manifest.json").read_text())["maps"]
    maps = [m if isinstance(m, str) else m.get("name") for m in maps]
    tot = Counter()
    reasons = Counter()
    rows = []
    for m in maps:
        if a.map and m != a.map:
            continue
        r = scan(m)
        for k, v in r.items():
            tot[k] += len(v)
        for reason, label in r["stubs"]:
            reasons[reason.split(":")[0]] += 1
        if any(r.values()):
            rows.append((m, r))
        if a.map:
            for reason, label in r["stubs"]:
                print(f"stub     {label}: {reason}")
            for k in ("triggers", "scenes", "callbacks"):
                for t in r[k]:
                    print(f"{k[:-1]:8} {t}")
    if a.map:
        return
    for m, r in rows:
        if a.csv:
            print(f"{m},{len(r['stubs'])},{len(r['triggers'])},{len(r['scenes'])},{len(r['callbacks'])}")
        else:
            print(f"{m:36} stubs {len(r['stubs']):3}  triggers {len(r['triggers']):3}  scenes {len(r['scenes']):2}  callbacks {len(r['callbacks']):2}")
    print(f"\n{len(rows)} of {len(maps)} maps have something left: {tot['stubs']} stubs, {tot['triggers']} unplaced triggers, "
          f"{tot['scenes']} unported scene scripts, {tot['callbacks']} unported map callbacks")
    if a.reasons:
        for k, n in reasons.most_common():
            print(f"  {n:4} {k}")


if __name__ == "__main__":
    main()
