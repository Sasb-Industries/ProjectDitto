#!/usr/bin/env python3
"""What the lead and every agent cost, from Claude Code's own transcripts.

    python3 tools/ditto/lead/agent_cost.py [--markdown] [--since 2026-12-19]

Reads ~/.claude/projects/<this project>/*.jsonl (leads) and */subagents/agent-*.jsonl (workers). A message is
counted once, by id, even when a resumed session repeats it. Dollars are API list prices (PRICES, checked
2026-12-22): a proxy to compare work with, not what a Claude plan bills. Cache writes cost 1.25x the input price
(5 minutes) or 2x (1 hour). Needs the transcripts, so run it at the end of every batch, on the machine that ran it:
    python3 tools/ditto/lead/agent_cost.py --markdown > docs/ditto/agent_costs.md
"""
import argparse, collections, glob, json, os, re, sys
from pathlib import Path

PRICES = {"fable": (8.0, 0.20, 40.0), "opus": (4.0, 0.20, 20.0), "sonnet": (2.0, 0.10, 10.0), "haiku": (0.10, 0.01, 0.50)}
REPO = Path(__file__).resolve().parents[3]


def cost(model, u):
    inp, read, out = PRICES[next(k for k in PRICES if k in model)]
    write = u.get("cache_creation_input_tokens", 0)
    hour = (u.get("cache_creation") or {}).get("ephemeral_1h_input_tokens", 0)
    return (u.get("input_tokens", 0) * inp + (write - hour) * inp * 1.25 + hour * inp * 2
            + u.get("cache_read_input_tokens", 0) * read + u.get("output_tokens", 0) * out) / 1e6


def rows(folder, since):
    seen = set()
    files = sorted(glob.glob(f"{folder}/*.jsonl")) + sorted(glob.glob(f"{folder}/*/subagents/**/agent-*.jsonl", recursive=True))
    for f in files:
        lead = os.path.dirname(f) == str(folder)
        meta = {}
        if not lead and os.path.exists(f[:-6] + ".meta.json"):
            meta = json.load(open(f[:-6] + ".meta.json"))
        by = collections.defaultdict(lambda: [0, 0.0, None])  # (day, model) -> calls, dollars, first time
        for line in open(f, errors="replace"):
            try:
                r = json.loads(line)
            except ValueError:
                continue
            m = r.get("message") or {}
            if r.get("type") != "assistant" or not m.get("usage") or m.get("id") in seen:
                continue
            if not any(k in m["model"] for k in PRICES) or r["timestamp"] < since:
                continue
            seen.add(m["id"])
            b = by[(r["timestamp"][:10], re.sub(r"^claude-", "", m["model"]))]
            b[0] += 1; b[1] += cost(m["model"], m["usage"]); b[2] = b[2] or r["timestamp"]
        for (day, model), (calls, usd, first) in by.items():
            yield dict(lead=lead, id=os.path.basename(f)[:-6].replace("agent-", ""), what=meta.get("description", ""),
                       day=day, model=model, calls=calls, usd=usd, first=first)


def main_checkout():
    """The main checkout, also when run from a git worktree: the transcripts are filed under it."""
    import subprocess
    out = subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=REPO,
                         capture_output=True, text=True, check=True).stdout.strip()
    return Path(out).parent


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--markdown", action="store_true")
    ap.add_argument("--since", default="2026-12-19")
    a = ap.parse_args()
    folder = Path.home() / ".claude/projects" / re.sub(r"[^A-Za-z0-9]", "-", str(main_checkout()))
    data = list(rows(folder, a.since))
    if not data:
        sys.exit(f"no transcripts in {folder}")
    agents = {}
    for r in data:
        if r["lead"]:
            continue
        g = agents.setdefault(r["id"], dict(what=r["what"], first=r["first"], models=set(), calls=0, usd=0.0))
        g["first"] = min(g["first"], r["first"]); g["models"].add(r["model"]); g["calls"] += r["calls"]; g["usd"] += r["usd"]
    print("# What the agents and the lead cost\n")
    print("Written by `tools/ditto/lead/agent_cost.py`; re-run it after every batch, do not edit. API list prices, for comparison only: a Claude plan does not bill these amounts. Days are UTC.\n")
    print("| Day | Lead | Agents | Lead's share |\n|---|---|---|---|")
    days = collections.defaultdict(lambda: [0.0, 0.0])
    for r in data:
        days[r["day"]][0 if r["lead"] else 1] += r["usd"]
    for d, (l, w) in sorted(days.items()) + [("**All**", [sum(x[i] for x in days.values()) for i in (0, 1)])]:
        print(f"| {d} | ${l:.2f} | ${w:.2f} | {100 * l / (l + w):.0f}% |")
    print("\n| Who | Model | Calls | Cost |\n|---|---|---|---|")
    tot = collections.defaultdict(lambda: [0, 0.0])
    for r in data:
        t = tot[("Lead" if r["lead"] else "Agents", r["model"])]; t[0] += r["calls"]; t[1] += r["usd"]
    for (w, m), (c, u) in sorted(tot.items()):
        print(f"| {w} | {m} | {c} | ${u:.2f} |")
    print("\n| Started | Agent | Model | Calls | Cost | Id |\n|---|---|---|---|---|---|")
    for i, g in sorted(agents.items(), key=lambda x: x[1]["first"]):
        print(f"| {g['first'][:16].replace('T', ' ')} | {g['what'] or '(no description)'} | {', '.join(sorted(g['models']))} | {g['calls']} | ${g['usd']:.2f} | {i[:9]} |")


if __name__ == "__main__":
    main()
