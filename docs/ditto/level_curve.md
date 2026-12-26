# Level curve: does a normal player keep up?

Written by the level-curve check (2026-12-21) with `tools/ditto/check_level_curve.py`, and updated the same day after Sasha's answer: tune for a player raising **six** Pokemon, who should find it hard but fair.

The tables below are from before 2026-12-26; since then Roxanne and Brawly are easier and early Hoenn's caps lower ([design.md](design.md)). `--markdown` prints the current ones.

![Team level against boss levels](overview/level_curve.png)

## What was changed (2026-12-21)

- SILVER in the Goldenrod Underground: top 61 → 69, the takeover band.
- Kanto `brock` and `misty` stages 3 lower. Also `arrival` (so Route 21 stays below Route 1) and `surge` by 1 (so no step between stages is above 6).
- Kanto return and Indigo League 4 lower (Giovanni 74, Elite Four 73-76, champion 78, Victory Road, Cerulean Cave and Sevii 4-7 with them). ARTICUNO 75 and MEWTWO 85 stay.
- Hoenn `fortree` and `mt_pyre` stages 4 lower; later stages unchanged.
- Level cap margin: 15 above the next leader, not 10.

## Short answer

A 60% team of 6 is now within 10 levels of every boss but RED (optional, after the credits). Before, the worst was -14. It is still 6 to 10 under in early Hoenn, late Johto, Indigo and the Hoenn return, which is the "hard but fair" band (Emerald itself does this in the same model, see "How far to trust it"). A 60% team of 4 is at most 8 above a boss.

## Team of 6, before and after

| Boss | Boss top, before → after | Team of 6 (all / 60% / story), before | after | Gap (60%), before → after |
|---|---|---|---|---|
| Roxanne | 15 → 15 | 10 / 8 / 5 | 10 / 8 / 5 | -7 → -7 |
| Brawly | 19 → 19 | 13 / 11 / 6 | 13 / 11 / 6 | -8 → -8 |
| Wattson | 24 → 24 | 19 / 16 / 9 | 19 / 16 / 9 | -8 → -8 |
| Maxie (Mt. Chimney) | 25 → 25 | 26 / 22 / 11 | 26 / 22 / 11 | -3 → -3 |
| Flannery | 29 → 29 | 26 / 22 / 12 | 26 / 22 / 12 | -7 → -7 |
| Norman | 31 → 31 | 27 / 23 / 13 | 27 / 23 / 13 | -8 → -8 |
| Brock | 34 → 31 | 31 / 27 / 14 | 31 / 27 / 14 | -7 → -4 |
| Misty | 38 → 35 | 34 / 29 / 16 | 33 / 29 / 16 | -9 → -6 |
| Rival (S.S. Anne) | 41 → 40 | 40 / 34 / 18 | 39 / 34 / 17 | -7 → -6 |
| Lt. Surge | 42 → 41 | 40 / 35 / 19 | 40 / 34 / 19 | -7 → -7 |
| Giovanni (Celadon) | 44 → 44 | 48 / 41 / 23 | 47 / 41 / 22 | -3 → -3 |
| Erika | 45 → 45 | 48 / 41 / 23 | 48 / 41 / 23 | -4 → -4 |
| Koga | 48 → 48 | 54 / 46 / 24 | 53 / 46 / 24 | -2 → -2 |
| Rival (Silph) | 50 → 50 | 57 / 49 / 25 | 57 / 49 / 25 | -1 → -1 |
| Giovanni (Silph) | 50 → 50 | 57 / 49 / 26 | 57 / 49 / 26 | -1 → -1 |
| Sabrina | 51 → 51 | 57 / 49 / 27 | 57 / 49 / 26 | -2 → -2 |
| Blaine | 54 → 54 | 60 / 52 / 27 | 60 / 52 / 27 | -2 → -2 |
| Bikers (Three Island) | 53 → 53 | 62 / 54 / 29 | 62 / 53 / 29 | +1 → +0 |
| Silver (Cherrygrove) | 56 → 56 | 63 / 55 / 29 | 63 / 54 / 29 | -1 → -2 |
| Falkner | 58 → 58 | 64 / 55 / 29 | 64 / 55 / 29 | -3 → -3 |
| Bugsy | 60 → 60 | 65 / 56 / 30 | 65 / 56 / 30 | -4 → -4 |
| Silver (Azalea) | 59 → 59 | 66 / 56 / 31 | 65 / 56 / 31 | -3 → -3 |
| Whitney | 62 → 62 | 67 / 58 / 31 | 67 / 58 / 31 | -4 → -4 |
| Silver (Burned Tower) | 63 → 63 | 68 / 59 / 31 | 68 / 59 / 31 | -4 → -4 |
| Morty | 64 → 64 | 68 / 59 / 32 | 68 / 59 / 32 | -5 → -5 |
| Chuck | 66 → 66 | 70 / 60 / 32 | 70 / 60 / 32 | -6 → -6 |
| Jasmine | 68 → 68 | 70 / 60 / 33 | 70 / 60 / 33 | -8 → -8 |
| Executive (Rocket base) | 70 → 70 | 72 / 62 / 33 | 72 / 62 / 33 | -8 → -8 |
| Pryce | 70 → 70 | 72 / 62 / 34 | 72 / 62 / 34 | -8 → -8 |
| Silver (Underground) | 61 → 69 | 74 / 64 / 35 | 73 / 63 / 35 | +3 → -6 |
| Executives (Radio Tower) | 70 → 70 | 74 / 64 / 36 | 74 / 64 / 36 | -6 → -6 |
| Giovanni (Radio Tower) | 70 → 70 | 74 / 64 / 36 | 74 / 64 / 36 | -6 → -6 |
| Clair | 72 → 72 | 75 / 65 / 37 | 75 / 65 / 37 | -7 → -7 |
| Giovanni (Viridian) | 78 → 74 | 76 / 66 / 37 | 76 / 66 / 37 | -12 → -8 |
| Rival (Route 22) | 77 → 73 | 77 / 67 / 38 | 77 / 67 / 38 | -10 → -6 |
| Lorelei | 77 → 73 | 78 / 67 / 39 | 77 / 67 / 38 | -10 → -6 |
| Bruno | 78 → 74 | 78 / 67 / 39 | 77 / 67 / 39 | -11 → -7 |
| Agatha | 79 → 75 | 78 / 68 / 40 | 78 / 67 / 40 | -11 → -8 |
| Lance | 80 → 76 | 78 / 68 / 40 | 78 / 68 / 40 | -12 → -8 |
| Champion (rival) | 82 → 78 | 78 / 68 / 41 | 78 / 68 / 41 | -14 → -10 |
| Rocket admins (Sevii) | 78 → 74 | 82 / 71 / 42 | 82 / 71 / 41 | -7 → -3 |
| Shelly (Institute) | 84 → 80 | 84 / 73 / 43 | 84 / 73 / 43 | -11 → -7 |
| Winona | 84 → 80 | 84 / 73 / 44 | 84 / 73 / 43 | -11 → -7 |
| Maxie (Hideout) | 85 → 81 | 87 / 75 / 45 | 86 / 75 / 44 | -10 → -6 |
| Matt | 85 → 85 | 87 / 76 / 45 | 87 / 75 / 45 | -9 → -10 |
| Tate and Liza | 86 → 86 | 89 / 77 / 46 | 88 / 77 / 46 | -9 → -9 |
| Maxie (Mossdeep) | 87 → 87 | 89 / 77 / 47 | 88 / 77 / 46 | -10 → -10 |
| Archie | 88 → 88 | 90 / 78 / 47 | 89 / 78 / 47 | -10 → -10 |
| Juan | 88 → 88 | 90 / 78 / 47 | 89 / 78 / 47 | -10 → -10 |
| Wally | 89 → 89 | 92 / 80 / 48 | 92 / 80 / 47 | -9 → -9 |
| Sidney | 87 → 87 | 92 / 80 / 48 | 92 / 80 / 48 | -7 → -7 |
| Phoebe | 88 → 88 | 92 / 80 / 49 | 92 / 80 / 48 | -8 → -8 |
| Glacia | 88 → 88 | 93 / 80 / 49 | 92 / 80 / 49 | -8 → -8 |
| Drake | 89 → 89 | 93 / 81 / 49 | 92 / 80 / 49 | -8 → -9 |
| Wallace | 90 → 90 | 93 / 81 / 50 | 92 / 80 / 49 | -9 → -10 |
| Red | 100 → 100 | 95 / 82 / 50 | 94 / 82 / 50 | -18 → -18 |

## Model

- Experience per foe: `expYield * level / 7`, then x1.5 for a trainer's (`Cmd_getexp`), split evenly over the team.
- No Exp. Share (it would move experience to one holder, never add any), Lucky Egg, traded bonus, Day-Care, Rare Candies, rematches or losses.
- Team members all start at level 5 and are Medium Fast. A Medium Slow team is within 2 levels of the figures; a Slow team is 2 to 7 lower.
- "all" fights every trainer, "60%" gets 60% of the experience of every optional trainer, "story" only the bosses and forced fights.
- "+ wild" adds 5 wild battles on every map of the route with grass, caves or water.
- Which fights are forced, and which maps belong to which leg, are hand lists in the tool (`MANDATORY`, `SEGMENTS`). Trainer sight that cannot be walked round is not computed, so "story" is probably a little low.
- The rival is counted once (one starter variant). Steven's help at the Space Center is ignored.

In the tables, "Top / avg" is the boss's levels, "Cap" the disobedience cap on arrival, "Wild" the grass and cave levels on that leg (surfing levels if it has neither), and "Gap" is team minus boss top (bold when more than 5).

## Regions

### Hoenn

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Roxanne | 15 / 13 | 30 | 2-6 | 10 / 8 / 5 | 11 / 9 / 5 | 9 / 11 | **-7** |
| Brawly | 19 / 17 | 34 | 5-12 | 13 / 11 / 6 | 15 / 13 / 7 | 13 / 15 | **-8** |
| Wattson | 24 / 22 | 39 | 12-13 | 19 / 16 / 9 | 21 / 18 / 10 | 18 / 21 | **-8** |
| Maxie (Mt. Chimney) | 25 / 24 | 44 | 13-40 | 26 / 22 / 11 | 30 / 25 / 13 | 25 / 28 | -3 |
| Flannery | 29 / 26 | 44 | 13-40 | 26 / 22 / 12 | 30 / 26 / 14 | 25 / 28 | **-7** |
| Norman | 31 / 28 | 46 | 13-40 | 27 / 23 / 13 | 31 / 26 / 15 | 25 / 29 | **-8** |

### Kanto

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Brock | 31 / 30 | 46 | 25-29 | 31 / 27 / 14 | 36 / 31 / 16 | 31 / 36 | -4 |
| Misty | 35 / 34 | 50 | 29-32 | 33 / 29 / 16 | 38 / 33 / 18 | 33 / 38 | **-6** |
| Rival (S.S. Anne) | 40 / 37 | 56 | 34-37 | 39 / 34 / 17 | 45 / 39 / 20 | 38 / 44 | **-6** |
| Lt. Surge | 41 / 40 | 56 | 34-37 | 40 / 34 / 19 | 45 / 39 / 21 | 39 / 44 | **-7** |
| Giovanni (Celadon) | 44 / 43 | 60 | 38-41 | 47 / 41 / 22 | 54 / 47 / 26 | 45 / 52 | -3 |
| Erika | 45 / 44 | 60 | 38-41 | 48 / 41 / 23 | 55 / 47 / 26 | 46 / 52 | -4 |
| Koga | 48 / 47 | 63 | 25-44 | 53 / 46 / 24 | 61 / 53 / 27 | 51 / 58 | -2 |
| Rival (Silph) | 50 / 48 | 66 | 25-44 | 57 / 49 / 25 | 65 / 56 / 28 | 53 / 61 | -1 |
| Giovanni (Silph) | 50 / 49 | 66 | 25-44 | 57 / 49 / 26 | 65 / 56 / 29 | 53 / 61 | -1 |
| Sabrina | 51 / 50 | 66 | 25-44 | 57 / 49 / 26 | 66 / 56 / 30 | 54 / 61 | -2 |
| Blaine | 54 / 52 | 69 | 47-50 | 60 / 52 / 27 | 69 / 59 / 31 | 57 / 65 | -2 |

### Sevii 1-3

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Bikers (Three Island) | 53 / 53 | 73 | 49-52 | 62 / 53 / 29 | 71 / 61 / 33 | 59 / 68 | +0 |

### Johto

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Silver (Cherrygrove) | 56 / 56 | 73 | 51-54 | 63 / 54 / 29 | 72 / 62 / 33 | 61 / 69 | -2 |
| Falkner | 58 / 57 | 73 | 52-55 | 64 / 55 / 29 | 73 / 63 / 33 | 61 / 70 | -3 |
| Bugsy | 60 / 59 | 75 | 54-57 | 65 / 56 / 30 | 75 / 64 / 35 | 63 / 72 | -4 |
| Silver (Azalea) | 59 / 57 | 77 | 54-57 | 65 / 56 / 31 | 75 / 64 / 35 | 63 / 72 | -3 |
| Whitney | 62 / 61 | 77 | 56-59 | 67 / 58 / 31 | 77 / 66 / 36 | 64 / 74 | -4 |
| Silver (Burned Tower) | 63 / 61 | 79 | 58-61 | 68 / 59 / 31 | 78 / 67 / 36 | 66 / 75 | -4 |
| Morty | 64 / 62 | 79 | 58-61 | 68 / 59 / 32 | 78 / 67 / 36 | 66 / 76 | -5 |
| Chuck | 66 / 64 | 81 | 60-63 | 70 / 60 / 32 | 80 / 69 / 37 | 68 / 78 | **-6** |
| Jasmine | 68 / 65 | 83 | 60-63 | 70 / 60 / 33 | 80 / 69 / 37 | 68 / 78 | **-8** |
| Executive (Rocket base) | 70 / 69 | 85 | 64-67 | 72 / 62 / 33 | 82 / 71 / 38 | 70 / 80 | **-8** |
| Pryce | 70 / 68 | 85 | 64-67 | 72 / 62 / 34 | 82 / 71 / 38 | 70 / 80 | **-8** |
| Silver (Underground) | 69 / 67 | 87 | 64-67 | 73 / 63 / 35 | 84 / 73 / 40 | 71 / 81 | **-6** |
| Executives (Radio Tower) | 70 / 69 | 87 | 64-67 | 74 / 64 / 36 | 84 / 73 / 41 | 71 / 82 | **-6** |
| Giovanni (Radio Tower) | 70 / 68 | 87 | 64-67 | 74 / 64 / 36 | 84 / 73 / 41 | 71 / 82 | **-6** |
| Clair | 72 / 70 | 87 | 66-69 | 75 / 65 / 37 | 86 / 74 / 42 | 73 / 84 | **-7** |

### Kanto return

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Giovanni (Viridian) | 74 / 73 | 89 | 66-69 | 76 / 66 / 37 | 87 / 75 / 43 | 74 / 84 | **-8** |
| Rival (Route 22) | 73 / 71 | 93 | 66-70 | 77 / 67 / 38 | 88 / 76 / 43 | 75 / 85 | **-6** |
| Lorelei | 73 / 71 | 93 | 66-70 | 77 / 67 / 38 | 89 / 77 / 44 | 75 / 86 | **-6** |
| Bruno | 74 / 72 | 93 | 66-70 | 77 / 67 / 39 | 89 / 77 / 45 | 75 / 86 | **-7** |
| Agatha | 75 / 73 | 93 | 66-70 | 78 / 67 / 40 | 89 / 77 / 45 | 75 / 86 | **-8** |
| Lance | 76 / 74 | 93 | 66-70 | 78 / 68 / 40 | 89 / 77 / 46 | 75 / 86 | **-8** |
| Champion (rival) | 78 / 76 | 93 | 66-70 | 78 / 68 / 41 | 89 / 78 / 47 | 75 / 86 | **-10** |
| Rocket admins (Sevii) | 74 / 73 | 95 | 68-72 | 82 / 71 / 41 | 94 / 81 / 47 | 81 / 92 | -3 |

### Hoenn return

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Shelly (Institute) | 80 / 80 | 95 | 78-79 | 84 / 73 / 43 | 96 / 83 / 49 | 82 / 94 | **-7** |
| Winona | 80 / 78 | 95 | 78-79 | 84 / 73 / 43 | 96 / 83 / 50 | 82 / 94 | **-7** |
| Maxie (Hideout) | 81 / 80 | 100 | 78-80 | 86 / 75 / 44 | 98 / 85 / 51 | 85 / 97 | **-6** |
| Matt | 85 / 85 | 100 | 82-84 | 87 / 75 / 45 | 99 / 86 / 51 | 86 / 98 | **-10** |
| Tate and Liza | 86 / 86 | 100 | 83-85 | 88 / 77 / 46 | 100 / 88 / 53 | 87 / 100 | **-9** |
| Maxie (Mossdeep) | 87 / 86 | 100 | 83-85 | 88 / 77 / 46 | 100 / 88 / 53 | 87 / 100 | **-10** |
| Archie | 88 / 87 | 100 | 84-86 | 89 / 78 / 47 | 100 / 89 / 54 | 89 / 100 | **-10** |
| Juan | 88 / 85 | 100 | 84-86 | 89 / 78 / 47 | 100 / 89 / 54 | 89 / 100 | **-10** |
| Wally | 89 / 87 | 100 | 84-88 | 92 / 80 / 47 | 100 / 91 / 54 | 91 / 100 | **-9** |
| Sidney | 87 / 85 | 100 | 84-88 | 92 / 80 / 48 | 100 / 91 / 55 | 91 / 100 | **-7** |
| Phoebe | 88 / 86 | 100 | 84-88 | 92 / 80 / 48 | 100 / 92 / 55 | 91 / 100 | **-8** |
| Glacia | 88 / 86 | 100 | 84-88 | 92 / 80 / 49 | 100 / 92 / 56 | 91 / 100 | **-8** |
| Drake | 89 / 87 | 100 | 84-88 | 92 / 80 / 49 | 100 / 92 / 56 | 91 / 100 | **-9** |
| Wallace | 90 / 88 | 100 | 84-88 | 92 / 80 / 49 | 100 / 92 / 57 | 92 / 100 | **-10** |

### After credits

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Red | 100 / 100 | 100 | 78-90 | 94 / 82 / 50 | 100 / 94 / 57 | 93 / 100 | **-18** |

## How far to trust it

- **The arithmetic is exact.** In the headless emulator a level 50 Mewtwo beat Route 30's Bug Catcher Don and gained 3564 experience, the number the tool predicts (`tools/ditto/test/tests/kcurve_exp.lua`). That is one battle, single participant.
- **Control: Emerald alone, original levels** (`--vanilla`). Team of 4 at 60% against Emerald's leaders: Roxanne 9 (15), Brawly 13 (19), Wattson 18 (24), Flannery 26 (29), Norman 26 (31), Winona 32 (33), Tate and Liza 39 (42), Juan 41 (46), Wallace 46 (58). The model runs 1 to 6 under up to Juan and 12 under at Wallace (53, -5, if the team fights everything). A team of 6 at 60% is 7 to 17 under. Emerald is beatable, so real players beat bosses that the even-sharing model says they are under: they lean on one or two strong Pokemon, fight wild Pokemon and use type advantage.
- **So read the gaps relatively.** A -5 for a team of 4 is ordinary Emerald. The absolute level of "the player" depends mostly on team size and on how much is fought (8 to 11 levels between 4 and 6; half the level for story-only). The levels are now tuned for the team of 6.
- Not modelled: losing and grinding, players who skip the optional Hoenn sea or Sevii 4-7, and strength beyond level (movesets, AI, items).

## Running it

```bash
python3 tools/ditto/check_level_curve.py              # boss table and flags
python3 tools/ditto/check_level_curve.py --markdown   # the tables above
python3 tools/ditto/check_level_curve.py --chart      # the picture
python3 tools/ditto/check_level_curve.py --vanilla    # the control
python3 tools/ditto/check_level_curve.py --self-check
```
