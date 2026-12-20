# Case study: Opus lead, Sonnet and Opus workers on Kanto's scripting (from 2026-12-19)

Sasha asked for Sonnet to be given more, and harder, tasks to see where its limit is, and for a running record of how it does. This file is that record. It follows the method of the NHL 2002 decomp's case study (`~/projects/NHL2002_Decomp/docs/improvement-plan/08-agent-case-study.md`), whose main lessons were:

- Route by how a result is checked, not by how hard it looks. Where a machine check exists, Sonnet did almost everything, including most "Opus-class" work.
- Treat a worker's causal claims ("the cause is X", "this cannot happen") as hypotheses until checked.
- Small tasks, fresh agents, one worktree each; ask every worker for what it did not verify and what it skipped.
- Keep a ledger, and test the cheap model's ceiling on purpose with stop rules.

## Setup here

- **Lead:** one Opus 5.5 session. It writes briefs, merges, builds, runs the full in-game test suite, looks at screenshots, keeps status.md and talks to Sasha.
- **Workers:** at most five at once (Sasha's machine), each in its own git worktree off `kanto-first-visit`.
- **The check.** Every task is judged by the same gate: `make modern` builds, the importer re-run is a no-op, the full headless test suite passes (`tools/ditto/test/run.py`), and the lead looks at the new screenshots. Unlike the NHL project there is no differential oracle against the original game: "faithful to FireRed" is checked by reading FireRed's script beside ours, and "works" by a scripted play-through. So most tasks here are of the kind where the worker must write its own check (the test) as well as the work.
- **Cost.** API-price proxy from each transcript's tokens (the NHL project's `agent_usage.py`), Opus $4/$20 per million in/out, Sonnet half. Not the bill.

## Stop rules for pushing Sonnet upward

- Two Sonnet tasks in a row not accepted on first pass at a level: stop raising the level.
- Any merged regression from a Sonnet task: next task of that class goes to Opus.
- Sonnet cost plus lead fix-up above 70% of a comparable Opus task: that class goes back to Opus.

## Complexity levels used

| Level | What it means in this project |
|---|---|
| S1 | A contained engine or tool change with an obvious test (e.g. music selection). |
| S2 | One area of set-piece scripting with FireRed as reference: talkers, gifts, one gym, a few cutscenes. |
| S3 | An area with puzzles, multi-map story state and a gym (e.g. Vermilion: trash cans, S.S. Anne). |
| S4 | An area with a long cross-map plot, a boss and new systems to stand in for (e.g. Celadon + Rocket Hideout + Tower), or a cross-area gate audit. |

## Ledger

One row per task. "First pass" means merged without the lead changing the worker's code; "lead fix-up" lists what the lead did.

| Task | Model | Level | What | Calls | Cost | First pass | Lead fix-up | Outcome |
|---|---|---|---|---|---|---|---|---|
| A1 | Opus | S4 | Area 1: Oak's lab, parcel, Route 22, Pewter, Brock, sea blockade | | | | | running |
| A2 | Sonnet | S2–S3 | Area 2: Routes 3–4, Mt. Moon, Cerulean, Bill, Misty | | | | | running |
| A3 | Sonnet | S3 | Area 3: Vermilion, S.S. Anne, Surge's trash cans | | | | | running |
| A4 | Opus | S4 | Area 4: Rock Tunnel, Lavender, Tower, Celadon, Hideout, Erika | | | | | running |
| M1 | Sonnet | S1 | FireRed battle, encounter and wild music for Kanto | 66 | $1.55 | yes | none | merged 2026-12-19; 47/47 tests. Took a mid-task scope change (wild battles) by message without trouble. Said plainly what it did not test (encounter music, champion) |
| A5 | Sonnet | S3 | Area 5: Snorlax, Fuchsia, Koga, Cycling Road; Safari stand-in left as a question | | | | | running |

## Findings

- **M1 (S1):** a contained engine change with a test it designed itself (reading the playing song from `gMPlayInfo_BGM` against `gSongTable`). It followed FireRed's mapping exactly and explained the two songs it left out on that ground instead of guessing. It also fixed an existing test (`kanto_wild`) that had been passing by luck of the random numbers, and said it had not found the underlying cause: a correct hypothesis-not-fact report.
