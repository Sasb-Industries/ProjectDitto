# What the agents and the lead cost

Written by `tools/ditto/lead/agent_cost.py`; re-run it after every batch, do not edit. API list prices, for comparison only: a Claude plan does not bill these amounts. Days are UTC.

| Day | Lead | Agents | Lead's share |
|---|---|---|---|
| 2026-12-19 | $21.81 | $73.67 | 23% |
| 2026-12-20 | $49.62 | $189.74 | 21% |
| 2026-12-21 | $37.42 | $84.76 | 31% |
| 2026-12-22 | $67.13 | $218.60 | 23% |
| 2026-12-23 | $21.22 | $19.66 | 52% |
| 2026-12-24 | $45.05 | $0.00 | 100% |
| 2026-12-26 | $29.44 | $0.00 | 100% |
| 2026-12-29 | $14.68 | $0.00 | 100% |
| 2026-12-30 | $4.79 | $0.00 | 100% |
| 2026-12-31 | $11.22 | $0.00 | 100% |
| 2027-01-01 | $3.92 | $0.00 | 100% |
| 2027-01-02 | $43.81 | $96.23 | 31% |
| **All** | $350.11 | $682.64 | 34% |

| Who | Model | Calls | Cost |
|---|---|---|---|
| Agents | fable-5-2 | 96 | $16.66 |
| Agents | haiku-5-5 | 5 | $0.01 |
| Agents | opus-5-5 | 2112 | $143.95 |
| Agents | sonnet-5-5 | 4824 | $187.54 |
| Agents | sonnet-5-6 | 6838 | $334.48 |
| Lead | fable-5-2 | 538 | $101.53 |
| Lead | opus-5-5 | 167 | $13.61 |
| Lead | opus-5-6 | 1779 | $234.97 |

| Started | Agent | Model | Calls | Cost | Id |
|---|---|---|---|---|---|
| 2026-12-19 21:40 | Check Hoenn HM requirements | opus-5-5 | 28 | $1.66 | a1e971778 |
| 2026-12-19 21:54 | Find eastern Hoenn chokepoints | opus-5-5 | 45 | $2.83 | ad00da68c |
| 2026-12-19 22:28 | Add Rock Climb and Dig HMs | fable-5-2 | 48 | $6.89 | af6555aa0 |
| 2026-12-19 22:28 | Build Hoenn–Kanto sea link | opus-5-5 | 101 | $6.69 | a9c8027cd |
| 2026-12-19 22:28 | Join Kanto and Johto | opus-5-5 | 66 | $4.90 | a4156879d |
| 2026-12-19 22:28 | Add Hoenn story gates | opus-5-5 | 48 | $2.53 | a8ac990ec |
| 2026-12-19 22:37 | Kanto placeholder gyms and givers | opus-5-5 | 42 | $1.95 | a9ac2e88e |
| 2026-12-19 22:37 | Johto placeholder gyms and givers | opus-5-5 | 92 | $5.00 | aaf94de13 |
| 2026-12-19 22:48 | Victory Road cliff and League gate | opus-5-5 | 55 | $2.78 | a5d115a7b |
| 2026-12-19 22:52 | Placeholder railway stations | opus-5-5 | 79 | $3.82 | a379e5873 |
| 2026-12-19 22:59 | Fix Johto importer walls and ledges | fable-5-2 | 48 | $9.77 | a08556390 |
| 2026-12-19 23:23 | Test and fix Kanto and K–J link | opus-5-5 | 145 | $8.93 | a96b320ff |
| 2026-12-19 23:23 | Test and fix Hoenn and sea link | opus-5-5 | 134 | $8.80 | a6f174d86 |
| 2026-12-19 23:23 | Test and fix Johto placeholders | opus-5-5 | 116 | $7.13 | ace6e75a0 |
| 2026-12-20 00:17 | FireRed NPC sprites and gfx ids | opus-5-5 | 146 | $12.79 | a4946c756 |
| 2026-12-20 00:17 | Free save space, add flag ranges | opus-5-5 | 108 | $7.24 | aa071ed4f |
| 2026-12-20 00:17 | Kanto wild encounters and levels | opus-5-5 | 83 | $5.56 | a508e6592 |
| 2026-12-20 02:05 | Import Kanto trainers and teams | opus-5-5 | 136 | $10.84 | abee169d6 |
| 2026-12-20 02:10 | Place Kanto NPCs, signs, items | opus-5-5 | 185 | $13.02 | a822bad81 |
| 2026-12-20 03:11 | Kanto battle music to FireRed | sonnet-5-5 | 67 | $1.57 | a9417244d |
| 2026-12-20 03:11 | Kanto area 1 scripting | opus-5-5 | 255 | $18.59 | aa895638f |
| 2026-12-20 03:11 | Kanto area 4 scripting | opus-5-5 | 248 | $18.91 | ad6b62b4d |
| 2026-12-20 03:11 | Kanto area 3 scripting | sonnet-5-5 | 151 | $5.72 | ae74938f2 |
| 2026-12-20 03:11 | Kanto area 2 scripting | sonnet-5-5 | 130 | $5.32 | a25437a5e |
| 2026-12-20 03:38 | Kanto area 5 scripting | sonnet-5-5 | 139 | $5.30 | a9588ced6 |
| 2026-12-20 04:02 | Kanto area 6 scripting | sonnet-5-5 | 124 | $4.96 | a08e749ee |
| 2026-12-20 04:02 | Port FireRed spinner tiles | sonnet-5-5 | 49 | $1.32 | affface0c |
| 2026-12-20 04:02 | Pokémon Tower ghosts and fog | sonnet-5-5 | 162 | $6.11 | acf460de1 |
| 2026-12-20 04:19 | Kanto area 7 scripting | sonnet-5-5 | 205 | $7.38 | aa4892aec |
| 2026-12-20 04:19 | Early rival losses without whiteout | sonnet-5-5 | 59 | $1.59 | a36c67c57 |
| 2026-12-20 04:27 | Kanto gate reachability audit tool | sonnet-5-5 | 78 | $4.22 | a92fc79cd |
| 2026-12-20 04:48 | Port Kanto tileset animations | sonnet-5-5 | 41 | $1.09 | af9afd0f8 |
| 2026-12-20 04:49 | Confirm Kanto gate bypasses in-game | sonnet-5-5 | 52 | $1.39 | a0d9ae273 |
| 2026-12-20 05:13 | End-to-end Kanto first-visit playthrough | sonnet-5-5 | 391 | $13.81 | ac44e0416 |
| 2026-12-20 05:13 | Fold importer hand-merge rules | sonnet-5-5 | 21 | $0.58 | a963aca30 |
| 2026-12-20 07:10 | Port Seafoam boulder puzzle | sonnet-5-5 | 104 | $3.83 | a4bcb5b07 |
| 2026-12-20 07:10 | Close Kanto's main order gaps | sonnet-5-5 | 70 | $2.90 | af5071382 |
| 2026-12-20 07:10 | Pallet home and blackout respawn | sonnet-5-5 | 51 | $1.42 | abda24396 |
| 2026-12-20 07:11 | Johto events importer, phase 1 | sonnet-5-5 | 171 | $6.86 | a59be2054 |
| 2026-12-20 08:13 | Johto trainers, phase 2 | sonnet-5-5 | 137 | $5.65 | ac38bbe62 |
| 2026-12-20 09:21 | Kanto gate checker catch-up | sonnet-5-5 | 104 | $4.79 | aa65d4c89 |
| 2026-12-20 09:21 | Draft Johto scripting brief | sonnet-5-5 | 67 | $3.65 | ad247efe1 |
| 2026-12-20 10:04 | Fix Seafoam B3F softlock | sonnet-5-5 | 19 | $0.58 | a69ca5bbc |
| 2026-12-20 10:09 | Prove Johto back doors in-game | sonnet-5-5 | 146 | $5.14 | ac3924aaa |
| 2026-12-20 10:09 | Trapped-tile scan, Kanto and Johto | sonnet-5-5 | 50 | $1.45 | a36be41a5 |
| 2026-12-20 10:56 | Fix Johto reach search model | sonnet-5-5 | 77 | $3.16 | af9e3bca7 |
| 2026-12-20 22:09 | Vermilion gym blocker and Pallet aunt | sonnet-5-5 | 41 | $1.09 | a9f07d0e1 |
| 2026-12-20 22:09 | Seafoam B3F current carries down | sonnet-5-5 | 58 | $1.92 | a709afb22 |
| 2026-12-20 22:16 | Read two insideGadgets product pages | haiku-5-5 | 3 | $0.01 | a1fcbf84a |
| 2026-12-20 22:20 | Read the EverDrive GBA Mini page | haiku-5-5 | 2 | $0.00 | a3e97c08d |
| 2026-12-21 05:10 | Rewrite Johto scripting brief | sonnet-5-5 | 17 | $1.14 | a06572786 |
| 2026-12-21 05:10 | Johto TMs and key items | sonnet-5-5 | 181 | $11.08 | a39030d0d |
| 2026-12-21 05:10 | Johto/Kanto town map and Fly | sonnet-5-5 | 159 | $6.56 | a2c65d3b6 |
| 2026-12-21 05:10 | Clock specials and timed wild tables | sonnet-5-5 | 100 | $2.69 | aa67c29b2 |
| 2026-12-21 07:52 | Johto daily fruit trees | sonnet-5-5 | 68 | $2.03 | a16ca563f |
| 2026-12-21 07:53 | Johto area 5 scripting | sonnet-5-5 | 225 | $8.00 | a347ff80f |
| 2026-12-21 07:53 | Johto area 1 scripting | sonnet-5-5 | 243 | $9.15 | a4e7f359b |
| 2026-12-21 07:53 | Johto area 6 scripting | sonnet-5-5 | 273 | $12.19 | a1b8f86fb |
| 2026-12-21 07:53 | Johto area 3 scripting | sonnet-5-5 | 274 | $10.60 | a84379fbd |
| 2026-12-21 08:23 | Johto area 2 scripting | sonnet-5-5 | 217 | $8.38 | a006c8389 |
| 2026-12-21 08:48 | Johto area 4 scripting | sonnet-5-5 | 175 | $7.18 | a3017c9cc |
| 2026-12-21 09:02 | Johto area 3b contest | sonnet-5-5 | 91 | $4.54 | a4910b74f |
| 2026-12-21 09:18 | Johto area 8 scripting | sonnet-5-5 | 37 | $1.21 | a52a0fcf7 |
| 2026-12-22 00:54 | Johto area 9 towers and islands | sonnet-5-6 | 59 | $2.55 | ac928bd49 |
| 2026-12-22 00:54 | Johto area 7 Radio Tower | sonnet-5-6 | 73 | $3.93 | a7b849869 |
| 2026-12-22 00:54 | Johto area 3b bug contest | sonnet-5-6 | 67 | $2.96 | a5c36999e |
| 2026-12-22 00:54 | Johto area 4 finish | sonnet-5-6 | 40 | $1.69 | a4ef99931 |
| 2026-12-22 00:54 | Johto area 8 Blackthorn | sonnet-5-6 | 112 | $5.19 | ac05df156 |
| 2026-12-22 00:54 | Johto area 2 finish | sonnet-5-6 | 98 | $3.99 | af8bb3a5f |
| 2026-12-22 01:08 | Johto playthrough test, part 1 | sonnet-5-6 | 21 | $1.04 | a5744e8bb |
| 2026-12-22 01:21 | Kanto return: Viridian Gym to Indigo | sonnet-5-6 | 100 | $4.51 | acb63be58 |
| 2026-12-22 01:21 | Import the Sevii Islands | sonnet-5-6 | 45 | $1.97 | a9764f32a |
| 2026-12-22 01:21 | Kanto extras: slots, trades, tutors | sonnet-5-6 | 71 | $2.83 | a25c0396b |
| 2026-12-22 01:21 | Checker: all 386 obtainable | sonnet-5-6 | 16 | $1.14 | a1b978917 |
| 2026-12-22 01:22 | Level cap by badges | sonnet-5-6 | 26 | $0.99 | a0c0951f2 |
| 2026-12-22 01:23 | Johto 9b: GS Ball and Celebi | sonnet-5-6 | 60 | $3.00 | a65956a28 |
| 2026-12-22 01:26 | Trade evolutions without trading | sonnet-5-6 | 31 | $1.16 | abb6088fb |
| 2026-12-22 01:33 | Sevii 1-3 story and ferry | sonnet-5-6 | 68 | $4.03 | a941e070b |
| 2026-12-22 01:39 | Sevii Islands 4-7 story | sonnet-5-6 | 92 | $4.65 | a69dc6cef |
| 2026-12-22 01:40 | Johto playthrough tests, part 3 on | sonnet-5-6 | 273 | $13.14 | a2e242c87 |
| 2026-12-22 01:44 | Hoenn return: late levels and gates | sonnet-5-6 | 125 | $5.65 | ad15a194b |
| 2026-12-22 01:56 | Johto: Sasha's answers | sonnet-5-6 | 106 | $4.58 | adbf98b1c |
| 2026-12-22 02:06 | Town Map, Pokédex times, Kurt's balls | sonnet-5-6 | 54 | $2.55 | a95836935 |
| 2026-12-22 02:12 | Kanto: Sasha's answers | sonnet-5-6 | 67 | $2.98 | a8258342e |
| 2026-12-22 02:27 | Kanto playthrough: Sevii and Indigo | sonnet-5-6 | 216 | $8.22 | aa004fd4f |
| 2026-12-22 02:27 | Gate checkers and Sevii on the area screen | sonnet-5-6 | 72 | $3.58 | a7aed7ac0 |
| 2026-12-22 02:40 | Deoxys and the second Lati | sonnet-5-6 | 87 | $3.75 | a92914e96 |
| 2026-12-22 02:40 | Rivals' eggs and professors' last starters | sonnet-5-6 | 52 | $2.68 | a6eed8a06 |
| 2026-12-22 03:00 | Hoenn playthrough, start to finale | sonnet-5-6 | 150 | $7.01 | a6cad1199 |
| 2026-12-22 03:00 | Sevii Ruby quest, tower lift, Kanto levels | sonnet-5-6 | 90 | $3.81 | a35867f18 |
| 2026-12-22 03:05 | Quality-of-life features | sonnet-5-6 | 192 | $11.20 | a99293748 |
| 2026-12-22 03:16 | Trial: Kanto drawn in Emerald's tiles | sonnet-5-6 | 41 | $1.86 | a6c62327d |
| 2026-12-22 03:30 | Smarter trainers and weather changes | sonnet-5-6 | 42 | $2.49 | a4a323e48 |
| 2026-12-22 03:51 | Leftover people, renewables, idle floors | sonnet-5-6 | 90 | $4.17 | afe2c0fe6 |
| 2026-12-22 04:22 | After the credits: Mt. Silver and Red | sonnet-5-6 | 45 | $1.68 | a13294560 |
| 2026-12-22 04:29 | Trial: Johto drawn in Emerald's tiles | sonnet-5-6 | 50 | $2.37 | a64cbff58 |
| 2026-12-22 04:53 | Level curve report for the whole route | sonnet-5-6 | 16 | $1.20 | a26e22432 |
| 2026-12-22 04:53 | Bag sorting, overflow to PC, box study | sonnet-5-6 | 45 | $2.11 | a179a6092 |
| 2026-12-22 04:55 | Build Sasha's answers of 21 December | sonnet-5-6 | 140 | $6.34 | a365b9d8b |
| 2026-12-22 05:01 | Modern physical/special split | sonnet-5-6 | 71 | $6.24 | a34abb4e2 |
| 2026-12-22 05:09 | Every move obtainable, one shop per TM | sonnet-5-6 | 47 | $2.15 | ade81c85a |
| 2026-12-22 05:27 | 16 PC boxes, no recorded battles | sonnet-5-6 | 127 | $6.05 | a656e47e9 |
| 2026-12-22 05:45 | Four more TMs, shops moved, tutors three times | sonnet-5-6 | 76 | $4.18 | a03b44850 |
| 2026-12-22 06:02 | Egg incubator in Pokémon Centers | sonnet-5-6 | 46 | $2.37 | aa368b630 |
| 2026-12-22 06:21 | Sleeping, Silver, Latis, Mewtwo, rival's last battle | sonnet-5-6 | 70 | $3.25 | af8396115 |
| 2026-12-22 06:21 | Advanced Pokédex: moves, evolutions, type chart | sonnet-5-6 | 55 | $3.05 | ae6db4cfc |
| 2026-12-22 06:21 | Cable battles and trades between two copies | sonnet-5-6 | 77 | $3.91 | a9f36cd93 |
| 2026-12-22 06:29 | Scan for player traps; the Fast Ship | sonnet-5-6 | 45 | $2.02 | a11ba9f83 |
| 2026-12-22 06:38 | Fairy moves, type changes and team fixes | sonnet-5-6 | 23 | $0.87 | a7966027b |
| 2026-12-22 15:13 | Boss moves after the split; Light Ball | sonnet-5-6 | 24 | $1.16 | a378c1c95 |
| 2026-12-22 15:13 | Fairy moves, learnsets, two TMs | sonnet-5-6 | 48 | $1.92 | aa7bf3f83 |
| 2026-12-22 15:13 | Small fixes: Pokédex, cable, eggs, evolution clock | sonnet-5-6 | 55 | $2.09 | a70eaf042 |
| 2026-12-22 15:13 | Jirachi and the seven wishes | sonnet-5-6 | 85 | $4.65 | a79048d77 |
| 2026-12-22 15:13 | Latios and Latias on the Hoenn return | sonnet-5-6 | 31 | $1.42 | a9243c9eb |
| 2026-12-22 15:13 | The Fast Ship, Olivine to Vermilion | sonnet-5-6 | 43 | $2.53 | a03854d76 |
| 2026-12-22 15:29 | Trainer Tower timed challenge | sonnet-5-6 | 99 | $4.67 | a52e0eb06 |
| 2026-12-22 15:30 | Evolve by level instead of friendship | sonnet-5-6 | 29 | $1.07 | a8346321e |
| 2026-12-22 15:36 | Johto's Battle Tower leads to Emerald's | sonnet-5-6 | 38 | $1.79 | a87c6db74 |
| 2026-12-22 15:38 | Moonlight field move and Mew's trail | sonnet-5-6 | 75 | $3.42 | a0ae81240 |
| 2026-12-22 15:39 | Leftover quality-of-life items | sonnet-5-6 | 57 | $2.31 | ab8feb156 |
| 2026-12-22 15:53 | Audit the story thread between regions | sonnet-5-6 | 12 | $0.60 | a3964e723 |
| 2026-12-22 15:56 | Place the story thread's lines | sonnet-5-6 | 69 | $4.79 | a3d8d58b8 |
| 2026-12-22 15:58 | Kanto's Safari Game | sonnet-5-6 | 58 | $2.73 | a54204c82 |
| 2026-12-22 15:58 | Playable build without test aids | sonnet-5-6 | 57 | $3.27 | aedeb11ff |
| 2026-12-22 16:41 | Check learnsets and trainer moves | sonnet-5-6 | 36 | $1.23 | ad945860a |
| 2026-12-22 17:29 | Finish the last loose ends | sonnet-5-6 | 50 | $3.03 | a9fb984a6 |
| 2026-12-22 17:29 | Review our engine code for bugs | sonnet-5-6 | 36 | $2.00 | a6d961dbb |
| 2026-12-22 17:35 | Review the rest of the engine code | sonnet-5-6 | 33 | $1.34 | a8836cf4d |
| 2026-12-22 18:17 | Play saves and blackouts during rides | sonnet-5-6 | 32 | $1.45 | a0e51cfaa |
| 2026-12-23 02:31 | Legacy stats, abilities, evolutions | sonnet-5-6 | 30 | $1.66 | a37e27b3c |
| 2026-12-23 02:31 | Legacy moves and learnsets | sonnet-5-6 | 64 | $5.03 | aceb36708 |
| 2026-12-23 02:31 | Legacy small extras, Johto wilds | sonnet-5-6 | 43 | $3.98 | a2841fab4 |
| 2026-12-23 03:53 | Late Hoenn boss teams | sonnet-5-6 | 34 | $1.58 | ae2dfa542 |
| 2026-12-23 03:53 | Johto boss teams | sonnet-5-6 | 41 | $2.14 | a4f3a977b |
| 2026-12-23 04:34 | Raikou and Entei on Navel Rock | sonnet-5-6 | 98 | $4.64 | a75424dbd |
| 2026-12-23 21:28 | TrimUI ports and GBA setup | sonnet-5-6 | 3 | $0.44 | a85788cbb |
| 2026-12-23 21:37 | TrimUI N64 folder and saves | sonnet-5-6 | 3 | $0.19 | a0187065b |
| 2027-01-02 17:06 | Comb Johto areas 4 and 5 | sonnet-5-6 | 239 | $11.14 | a0f497cfd |
| 2027-01-02 17:06 | Comb Johto area 1: arrival to Violet | sonnet-5-6 | 147 | $8.50 | a74801b8e |
| 2027-01-02 17:06 | Sevii optional, Waterfall, Kanto-Johto crossing | sonnet-5-6 | 248 | $11.51 | a74b05f2b |
| 2027-01-02 17:06 | Comb Johto areas 2, 3, 3b | sonnet-5-6 | 220 | $10.71 | afd4fc11a |
| 2027-01-02 17:06 | Comb Johto areas 6 to 9 | sonnet-5-6 | 275 | $13.26 | ad862c56e |
| 2027-01-02 17:22 | Retile Johto's caves | sonnet-5-6 | 148 | $6.33 | a31f7155e |
| 2027-01-02 17:56 | Retile Johto's towers and wooden houses | sonnet-5-6 | 72 | $4.14 | a919b1476 |
| 2027-01-02 17:58 | Retile Johto's big modern buildings | sonnet-5-6 | 200 | $9.01 | ac30b6431 |
| 2027-01-02 18:01 | Retile Rocket hideouts, underground and Ruins | sonnet-5-6 | 146 | $6.89 | ad7190c16 |
| 2027-01-02 18:28 | Read all of Johto in story order | sonnet-5-6 | 101 | $5.59 | a9b37a8a0 |
| 2027-01-02 18:28 | Fix Johto's movement and step bugs | sonnet-5-6 | 53 | $2.60 | a39f3c29f |
| 2027-01-02 18:29 | Draw Johto's leaders and SILVER | sonnet-5-6 | 137 | $6.55 | a2c90d0e6 |
