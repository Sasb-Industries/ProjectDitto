# Level curve: does a normal player keep up?

Written by the level-curve check (2026-12-21) with `tools/ditto/check_level_curve.py`. Nothing was changed: levels, trainers, encounters and maps are as they were. Every fix below is a proposal for Sasha.

![Team level against boss levels](overview/level_curve.png)

## Short answer

- A player who fights about 60% of route trainers with a team of 4 stays within 6 levels of most bosses. The exceptions are the places listed below.
- The same player with 6 Pokemon sharing evenly is 6 to 14 levels under in early Hoenn, early Kanto, late Johto, Indigo and the Hoenn return. Emerald itself does this in the same model (see "How far to trust it").
- A player who fights everything with 4 Pokemon is over the disobedience cap from Koga (team 62, cap 58) to Juan.
- A player who fights only what the story forces is about half the boss's level from the start (41 against the champion's 82 with 6, 47 with 4). Trainers are most of the experience.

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
| Roxanne | 15 / 13 | 25 | 2-6 | 10 / 8 / 5 | 11 / 9 / 5 | 9 / 11 | **-7** |
| Brawly | 19 / 17 | 29 | 5-12 | 13 / 11 / 6 | 15 / 13 / 7 | 13 / 15 | **-8** |
| Wattson | 24 / 22 | 34 | 12-13 | 19 / 16 / 9 | 21 / 18 / 10 | 18 / 21 | **-8** |
| Maxie (Mt. Chimney) | 25 / 24 | 39 | 13-40 | 26 / 22 / 11 | 30 / 25 / 13 | 25 / 28 | -3 |
| Flannery | 29 / 26 | 39 | 13-40 | 26 / 22 / 12 | 30 / 26 / 14 | 25 / 28 | **-7** |
| Norman | 31 / 28 | 41 | 13-40 | 27 / 23 / 13 | 31 / 26 / 15 | 25 / 29 | **-8** |

### Kanto

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Brock | 34 / 33 | 44 | 28-32 | 31 / 27 / 14 | 36 / 31 / 17 | 31 / 36 | **-7** |
| Misty | 38 / 37 | 48 | 32-35 | 34 / 29 / 16 | 39 / 34 / 19 | 34 / 39 | **-9** |
| Rival (S.S. Anne) | 41 / 38 | 52 | 35-38 | 40 / 34 / 18 | 46 / 39 / 20 | 39 / 45 | **-7** |
| Lt. Surge | 42 / 41 | 52 | 35-38 | 40 / 35 / 19 | 46 / 40 / 22 | 39 / 45 | **-7** |
| Giovanni (Celadon) | 44 / 43 | 55 | 38-41 | 48 / 41 / 23 | 55 / 47 / 26 | 46 / 52 | -3 |
| Erika | 45 / 44 | 55 | 38-41 | 48 / 41 / 23 | 55 / 48 / 27 | 46 / 53 | -4 |
| Koga | 48 / 47 | 58 | 25-44 | 54 / 46 / 24 | 62 / 53 / 28 | 51 / 58 | -2 |
| Rival (Silph) | 50 / 48 | 61 | 25-44 | 57 / 49 / 25 | 65 / 56 / 28 | 53 / 61 | -1 |
| Giovanni (Silph) | 50 / 49 | 61 | 25-44 | 57 / 49 / 26 | 66 / 56 / 30 | 54 / 61 | -1 |
| Sabrina | 51 / 50 | 61 | 25-44 | 57 / 49 / 27 | 66 / 57 / 31 | 54 / 62 | -2 |
| Blaine | 54 / 52 | 64 | 47-50 | 60 / 52 / 27 | 69 / 59 / 31 | 57 / 65 | -2 |

### Sevii 1-3

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Bikers (Three Island) | 53 / 53 | 68 | 49-52 | 62 / 54 / 29 | 71 / 62 / 33 | 59 / 68 | +1 |

### Johto

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Silver (Cherrygrove) | 56 / 56 | 68 | 51-54 | 63 / 55 / 29 | 73 / 62 / 33 | 61 / 70 | -1 |
| Falkner | 58 / 57 | 68 | 52-55 | 64 / 55 / 29 | 73 / 63 / 33 | 61 / 70 | -3 |
| Bugsy | 60 / 59 | 70 | 54-57 | 65 / 56 / 30 | 75 / 65 / 35 | 63 / 72 | -4 |
| Silver (Azalea) | 59 / 57 | 72 | 54-57 | 66 / 56 / 31 | 75 / 65 / 35 | 63 / 72 | -3 |
| Whitney | 62 / 61 | 72 | 56-59 | 67 / 58 / 31 | 77 / 66 / 36 | 64 / 74 | -4 |
| Silver (Burned Tower) | 63 / 61 | 74 | 58-61 | 68 / 59 / 31 | 78 / 67 / 36 | 66 / 76 | -4 |
| Morty | 64 / 62 | 74 | 58-61 | 68 / 59 / 32 | 78 / 67 / 37 | 66 / 76 | -5 |
| Chuck | 66 / 64 | 76 | 60-63 | 70 / 60 / 32 | 80 / 69 / 37 | 68 / 78 | **-6** |
| Jasmine | 68 / 65 | 78 | 60-63 | 70 / 60 / 33 | 80 / 69 / 37 | 68 / 78 | **-8** |
| Executive (Rocket base) | 70 / 69 | 80 | 64-67 | 72 / 62 / 33 | 83 / 71 / 38 | 70 / 80 | **-8** |
| Pryce | 70 / 68 | 80 | 64-67 | 72 / 62 / 34 | 83 / 71 / 39 | 70 / 80 | **-8** |
| Silver (Underground) | 61 / 59 | 82 | 64-67 | 74 / 64 / 35 | 84 / 73 / 40 | 71 / 82 | +3 |
| Executives (Radio Tower) | 70 / 69 | 82 | 64-67 | 74 / 64 / 36 | 84 / 73 / 41 | 71 / 82 | **-6** |
| Giovanni (Radio Tower) | 70 / 68 | 82 | 64-67 | 74 / 64 / 36 | 85 / 73 / 41 | 71 / 82 | **-6** |
| Clair | 72 / 70 | 82 | 66-69 | 75 / 65 / 37 | 86 / 75 / 42 | 73 / 84 | **-7** |

### Kanto return

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Giovanni (Viridian) | 78 / 77 | 88 | 66-69 | 76 / 66 / 37 | 87 / 75 / 43 | 74 / 84 | **-12** |
| Rival (Route 22) | 77 / 75 | 92 | 70-74 | 77 / 67 / 38 | 89 / 77 / 43 | 75 / 86 | **-10** |
| Lorelei | 77 / 75 | 92 | 70-74 | 78 / 67 / 39 | 89 / 77 / 44 | 75 / 86 | **-10** |
| Bruno | 78 / 76 | 92 | 70-74 | 78 / 67 / 39 | 89 / 77 / 45 | 75 / 86 | **-11** |
| Agatha | 79 / 77 | 92 | 70-74 | 78 / 68 / 40 | 89 / 77 / 45 | 75 / 86 | **-11** |
| Lance | 80 / 78 | 92 | 70-74 | 78 / 68 / 40 | 89 / 78 / 46 | 75 / 86 | **-12** |
| Champion (rival) | 82 / 80 | 92 | 70-74 | 78 / 68 / 41 | 90 / 78 / 47 | 76 / 87 | **-14** |
| Rocket admins (Sevii) | 78 / 77 | 94 | 72-76 | 82 / 71 / 42 | 94 / 82 / 48 | 81 / 93 | **-7** |

### Hoenn return

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Shelly (Institute) | 84 / 84 | 94 | 82-83 | 84 / 73 / 43 | 96 / 84 / 50 | 83 / 95 | **-11** |
| Winona | 84 / 82 | 94 | 82-83 | 84 / 73 / 44 | 96 / 84 / 50 | 83 / 95 | **-11** |
| Maxie (Hideout) | 85 / 84 | 96 | 25-84 | 87 / 75 / 45 | 99 / 86 / 51 | 86 / 98 | **-10** |
| Matt | 85 / 85 | 96 | 82-84 | 87 / 76 / 45 | 100 / 87 / 52 | 86 / 99 | **-9** |
| Tate and Liza | 86 / 86 | 96 | 83-85 | 89 / 77 / 46 | 100 / 88 / 53 | 88 / 100 | **-9** |
| Maxie (Mossdeep) | 87 / 86 | 98 | 83-85 | 89 / 77 / 47 | 100 / 88 / 53 | 88 / 100 | **-10** |
| Archie | 88 / 87 | 98 | 84-86 | 90 / 78 / 47 | 100 / 89 / 54 | 89 / 100 | **-10** |
| Juan | 88 / 85 | 98 | 84-86 | 90 / 78 / 47 | 100 / 90 / 54 | 90 / 100 | **-10** |
| Wally | 89 / 87 | 100 | 84-88 | 92 / 80 / 48 | 100 / 92 / 55 | 92 / 100 | **-9** |
| Sidney | 87 / 85 | 100 | 84-88 | 92 / 80 / 48 | 100 / 92 / 55 | 92 / 100 | **-7** |
| Phoebe | 88 / 86 | 100 | 84-88 | 92 / 80 / 49 | 100 / 92 / 56 | 92 / 100 | **-8** |
| Glacia | 88 / 86 | 100 | 84-88 | 93 / 80 / 49 | 100 / 92 / 56 | 92 / 100 | **-8** |
| Drake | 89 / 87 | 100 | 84-88 | 93 / 81 / 49 | 100 / 92 / 56 | 92 / 100 | **-8** |
| Wallace | 90 / 88 | 100 | 84-88 | 93 / 81 / 50 | 100 / 93 / 57 | 92 / 100 | **-9** |

### After credits

| Boss | Top / avg | Cap | Wild | 6: all / 60% / story | 4: all / 60% / story | 60% + wild (6 / 4) | Gap (60%, 6) |
|---|---|---|---|---|---|---|---|
| Red | 100 / 96 | 100 | 78-90 | 95 / 82 / 50 | 100 / 94 / 57 | 94 / 100 | **-18** |

## Five worst places (fixes not applied)

1. **Clair to Indigo.** The bosses jump from 72 (Clair) to 78 (Giovanni) and 82 (champion) with almost no trainers between: only Viridian Gym and Victory Road. A team of 6 (60%) goes from 65 (7 under Clair) to 66 against Giovanni (-12) and 68 against the champion (-14). A team of 4 goes from 75 to 78 (-3, -4). *Proposal:* lower the Kanto return by 4 (Giovanni 74, Elite Four 73-76, champion 78, Victory Road to match), in `kanto_levels.py` and `kanto_trainer_teams.py`, then re-run `gen_level_cap.py`.
2. **Sevii 1-3 and the start of Johto, for thorough or small teams.** At the Three Island bikers (53) a 60% team of 4 is 62 (+9); at Silver in Cherrygrove (56) it is 62 (+6), above every trainer in that area. A fights-all team of 4 is 73 against 56 (+17) and 5 over the cap of 68. *Proposal:* raise `sevii_123` and Johto's `arrival` and `falkner` stages by 4. A team of 6 (54 to 55) would then be about 5 under here, so this is a trade.
3. **Silver in the Goldenrod Underground is level 61.** The fight before it (Burned Tower) is 63 and Pryce just before is 70. A team of 4 is 73 (+12). The cause: the map is in the `whitney` stage, and `johto_trainer_teams.py` sets the rival one above that stage's trainers, while the takeover's Rockets were moved to 65-70. *Proposal:* put this fight in the takeover band, top 69.
4. **Misty.** Misty's 38 is 7 above Norman's 31, the last gym before her, and a 60% team of 6 arrives at 29 (-9; a team of 4 at 34, -4). Brock is -7 for the same team of 6. *Proposal:* lower the `brock` and `misty` stages by 3 (Brock 31, Misty 35).
5. **Arriving back in Hoenn.** A 60% team of 6 is 73 against Shelly and Winona at 84 (-11), and grass there gives catches of 82-83, 10 levels above the team. A team of 4 is level (84). *Proposal:* lower the `fortree` and `mt_pyre` stages in `hoenn_levels.py` by 4; if fix 1 is taken, this is needed to keep Winona above the champion by only a little.

Also seen, not ranked:

- **Red (100)** is 18 above a 60% team of 6 and 6 above a team of 4. He is optional and after the credits.
- **The cap and a thorough player.** A fights-all team of 4 is over the cap at 29 checkpoints, by at most 5. Fix 2 helps in Johto; a `CAP_MARGIN` of 14 in `gen_level_cap.py` would cover all of it.
- **Catches in early Hoenn** are not a problem on land. Surfing and Super Rod levels (up to 35-40) are far above an early team, but Surf comes after Norman.
- **Catches in Hoenn's first leg and Kanto** are within 10 of the team otherwise; after Johto, a team of 6 finds catches stronger than itself at Victory Road and all through the Hoenn return.
- No step between one gym or league fight and the next is more than 6 levels.

## How far to trust it

- **The arithmetic is exact.** In the headless emulator a level 50 Mewtwo beat Route 30's Bug Catcher Don and gained 3564 experience, the number the tool predicts (`tools/ditto/test/tests/kcurve_exp.lua`). That is one battle, single participant.
- **Control: Emerald alone, original levels** (`--vanilla`). Team of 4 at 60% against Emerald's leaders: Roxanne 9 (15), Brawly 13 (19), Wattson 18 (24), Flannery 26 (29), Norman 26 (31), Winona 32 (33), Tate and Liza 39 (42), Juan 41 (46), Wallace 46 (58). The model runs 1 to 6 under up to Juan and 12 under at Wallace (53, -5, if the team fights everything). A team of 6 at 60% is 7 to 17 under. Emerald is beatable, so real players beat bosses that the even-sharing model says they are under: they lean on one or two strong Pokemon, fight wild Pokemon and use type advantage.
- **So read the gaps relatively.** A -5 for a team of 4 is ordinary Emerald. The absolute level of "the player" depends mostly on team size and on how much is fought (8 to 11 levels between 4 and 6; half the level for story-only). The places where the curve changes shape (items 1, 3 and 4) hold for every player modelled; items 2 and 5 depend on which player you tune for.
- Not modelled: losing and grinding, players who skip the optional Hoenn sea or Sevii 4-7, and strength beyond level (movesets, AI, items).

## Running it

```bash
python3 tools/ditto/check_level_curve.py              # boss table and flags
python3 tools/ditto/check_level_curve.py --markdown   # the tables above
python3 tools/ditto/check_level_curve.py --chart      # the picture
python3 tools/ditto/check_level_curve.py --vanilla    # the control
python3 tools/ditto/check_level_curve.py --self-check
```
