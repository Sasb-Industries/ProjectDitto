# Moves

Written by `python3 tools/ditto/check_moves.py --markdown`; re-run it rather than editing. Sources: level-up (also by a pre-evolution), TM, HM, tutor, egg move, gift or event Pokémon, Sketch. Gates are ignored and every species is taken as obtainable. A "repeatable tutor" at the Battle Frontier costs BP and opens late. Sasha decides everything proposed here; TM57 Nightmare and TM58-61 (Curse, Zap Cannon, Sweet Scent, Detect) are built.

## Moves with no source

| Move | Sketch |
|---|---|
| STRUGGLE | no |

STRUGGLE is meant to have none.

## Moves that only a three-lesson tutor gives

BLAST BURN, HYDRO CANNON, FRENZY PLANT

## Moves whose tutor teaches only three times in all (other sources in brackets)

- DOUBLE EDGE (level-up (34 species), egg move): SootopolisCity_PokemonCenter_1F, VictoryRoad_2F
- MIMIC (level-up (2 species), egg move): LavaridgeTown_House, SaffronCity_CopycatsHouse_2F
- METRONOME (level-up (5 species), egg move): CinnabarIsland_PokemonLab_ResearchRoom, FallarborTown_Mart
- EXPLOSION (level-up (17 species), egg move): MtEmber_Exterior, PacifidlogTown_PokemonCenter_1F
- SUBSTITUTE (level-up (2 species), egg move): FuchsiaCity, LilycoveCity_DepartmentStoreRooftop
- ROLLOUT (level-up (14 species), egg move): MauvilleCity
- SWAGGER (level-up (10 species), egg move): SlateportCity_PokemonFanClub
- SLEEP TALK (level-up (3 species), egg move): FortreeCity_House2
- MOONLIGHT (level-up (7 species), egg move): MtMoon_1F
- BLAST BURN (nothing else): Cape Brink
- HYDRO CANNON (nothing else): Cape Brink
- FRENZY PLANT (nothing else): Cape Brink

## Crystal's TMs that are not TMs here

"Cannot" counts species that Crystal, FireRed, LeafGreen or Emerald could teach the move by TM or tutor and that cannot get it here by any route.

| Move | Ways to learn it today | Cannot | Proposal | Why |
|---|---|---|---|---|
| ROLLOUT | level-up (14 species); limited tutor (MauvilleCity); egg move (2 species) | 0 | leave | the Mauville tutor teaches it three times |
| PSYCH UP | level-up (11 species); repeatable tutor (Battle Frontier (BP)); egg move (16 species) | 0 | leave | Frontier tutor repeats it |
| SNORE | level-up (10 species); repeatable tutor (Battle Frontier (BP)); egg move (7 species) | 0 | leave | Frontier tutor repeats it |
| ENDURE | level-up (12 species); repeatable tutor (Battle Frontier (BP)); egg move (6 species) | 0 | leave | Frontier tutor repeats it |
| ICE PUNCH | level-up (3 species); repeatable tutor (Battle Frontier (BP)); egg move (5 species) | 1 | leave | Frontier tutor repeats it |
| SWAGGER | level-up (10 species); limited tutor (SlateportCity_PokemonFanClub); egg move (6 species) | 0 | leave | the Slateport tutor teaches it three times |
| SLEEP TALK | level-up (3 species); limited tutor (FortreeCity_House2); egg move (10 species) | 0 | leave | the Fortree tutor teaches it three times |
| SWIFT | level-up (22 species); repeatable tutor (Battle Frontier (BP)); egg move (2 species) | 0 | leave | Frontier tutor repeats it |
| DEFENSE CURL | level-up (22 species); repeatable tutor (Battle Frontier (BP)); egg move (1 species) | 0 | leave | Frontier tutor repeats it |
| THUNDER PUNCH | level-up (5 species); repeatable tutor (Battle Frontier (BP)); egg move (4 species) | 0 | leave | Frontier tutor repeats it |
| DREAM EATER | level-up (8 species); repeatable tutor (Battle Frontier (BP), ViridianCity); egg move (1 species) | 0 | leave | Frontier tutor repeats it |
| FIRE PUNCH | level-up (5 species); repeatable tutor (Battle Frontier (BP)); egg move (4 species) | 0 | leave | Frontier tutor repeats it |

## Every (Pokémon, move) pair lost

13 pairs, 8 moves. A pair is lost when an original allowed it by TM or tutor and this game has no route to it at all (a three-lesson tutor still counts as a route).

| Move | Species | Allowed by | Species list |
|---|---|---|---|
| IRON TAIL | 3 | Crystal | CYNDAQUIL, QUILAVA, TYPHLOSION |
| ATTRACT | 2 | Crystal | STARYU, STARMIE |
| DIG | 2 | Crystal | KADABRA, ALAKAZAM |
| THUNDER | 2 | Crystal | GASTLY, HAUNTER |
| DYNAMIC PUNCH | 1 | Crystal | MR_MIME |
| ICE PUNCH | 1 | Crystal | POLITOED |
| ROCK SMASH | 1 | Crystal | SNORLAX |
| SANDSTORM | 1 | Crystal | CHARIZARD |

## TM shops

Every TM is sold in exactly one shop (checked by `--shops`). Prices are Emerald's item prices. Game Corner prizes, Celadon roof drink trades and one-time gifts are not shops.

| TM | Move | Price | Shop | Also a prize or trade at |
|---|---|---|---|---|
| 01 | FOCUS PUNCH | 3000 | BlackthornMart |  |
| 02 | DRAGON CLAW | 3000 | BlackthornMart |  |
| 03 | WATER PULSE | 3000 | CeladonCity_DepartmentStore_2F |  |
| 04 | CALM MIND | 3000 | CeladonCity_DepartmentStore_2F |  |
| 05 | ROAR | 1000 | CeladonCity_DepartmentStore_2F |  |
| 06 | TOXIC | 3000 | CeladonCity_DepartmentStore_2F |  |
| 07 | HAIL | 3000 | CinnabarIsland_Mart |  |
| 08 | BULK UP | 3000 | CeladonCity_DepartmentStore_2F |  |
| 09 | BULLET SEED | 3000 | CeladonCity_DepartmentStore_2F |  |
| 10 | HIDDEN POWER | 3000 | SlateportCity |  |
| 11 | SUNNY DAY | 2000 | PewterCity_Mart |  |
| 12 | TAUNT | 3000 | CeladonCity_DepartmentStore_2F |  |
| 13 | ICE BEAM | 3000 | GoldenrodDeptStore5F | CeladonCity_GameCorner_PrizeRoom, MauvilleCity_GameCorner |
| 14 | BLIZZARD | 5500 | LilycoveCity_DepartmentStore_4F | GoldenrodGameCorner |
| 15 | HYPER BEAM | 7500 | LilycoveCity_DepartmentStore_4F |  |
| 16 | LIGHT SCREEN | 3000 | VermilionCity_Mart | CeladonCity_DepartmentStore_Roof |
| 17 | PROTECT | 3000 | PewterCity_Mart |  |
| 18 | RAIN DANCE | 2000 | PewterCity_Mart |  |
| 19 | GIGA DRAIN | 3000 | AzaleaMart |  |
| 20 | SAFEGUARD | 3000 | FuchsiaCity_Mart | CeladonCity_DepartmentStore_Roof |
| 21 | FRUSTRATION | 1000 | GoldenrodDeptStore5F |  |
| 22 | SOLAR BEAM | 3000 | EcruteakMart |  |
| 23 | IRON TAIL | 3000 | OlivineMart | CeladonCity_GameCorner_PrizeRoom |
| 24 | THUNDERBOLT | 3000 | GoldenrodDeptStore5F | CeladonCity_GameCorner_PrizeRoom, MauvilleCity_GameCorner |
| 25 | THUNDER | 5500 | LilycoveCity_DepartmentStore_4F | GoldenrodGameCorner |
| 26 | EARTHQUAKE | 3000 | LilycoveCity_DepartmentStore_4F |  |
| 27 | RETURN | 1000 | GoldenrodDeptStore5F |  |
| 28 | ROCK SLIDE | 2000 | CeladonCity_DepartmentStore_2F |  |
| 29 | PSYCHIC | 2000 | SaffronCity_Mart | MauvilleCity_GameCorner |
| 30 | SHADOW BALL | 3000 | LavenderTown_Mart | CeladonCity_GameCorner_PrizeRoom |
| 31 | BRICK BREAK | 3000 | CeladonCity_DepartmentStore_2F |  |
| 32 | DOUBLE TEAM | 2000 | FuchsiaCity_Mart | MauvilleCity_GameCorner |
| 33 | REFLECT | 3000 | VermilionCity_Mart | CeladonCity_DepartmentStore_Roof |
| 34 | SHOCK WAVE | 3000 | CeladonCity_DepartmentStore_2F |  |
| 35 | FLAMETHROWER | 3000 | GoldenrodDeptStore5F | CeladonCity_GameCorner_PrizeRoom, MauvilleCity_GameCorner |
| 36 | SLUDGE BOMB | 1000 | AzaleaMart |  |
| 37 | SANDSTORM | 2000 | CinnabarIsland_Mart |  |
| 38 | FIRE BLAST | 5500 | LilycoveCity_DepartmentStore_4F | GoldenrodGameCorner |
| 39 | ROCK TOMB | 3000 | CeladonCity_DepartmentStore_2F |  |
| 40 | AERIAL ACE | 3000 | CeruleanCity_Mart |  |
| 41 | TORMENT | 3000 | CeladonCity_DepartmentStore_2F |  |
| 42 | FACADE | 3000 | CeladonCity_DepartmentStore_2F |  |
| 43 | SECRET POWER | 3000 | SlateportCity |  |
| 44 | REST | 3000 | CeladonCity_DepartmentStore_2F |  |
| 45 | ATTRACT | 3000 | CeladonCity_DepartmentStore_2F |  |
| 46 | THIEF | 3000 | CeladonCity_DepartmentStore_2F |  |
| 47 | STEEL WING | 3000 | GoldenrodDeptStore5F |  |
| 48 | SKILL SWAP | 3000 | CeladonCity_DepartmentStore_2F |  |
| 49 | SNATCH | 3000 | CeladonCity_DepartmentStore_2F |  |
| 50 | OVERHEAT | 3000 | LilycoveCity_DepartmentStore_4F |  |
| 51 | MUD SLAP | 3000 | GoldenrodDeptStore5F |  |
| 52 | FURY CUTTER | 3000 | GoldenrodDeptStore5F |  |
| 53 | DYNAMIC PUNCH | 3000 | GoldenrodDeptStore5F |  |
| 54 | ICY WIND | 3000 | GoldenrodDeptStore5F |  |
| 55 | DRAGON BREATH | 3000 | GoldenrodDeptStore5F |  |
| 56 | HEADBUTT | 2000 | GoldenrodDeptStore5F |  |
| 57 | NIGHTMARE | 2000 | LavenderTown_Mart |  |
| 58 | CURSE | 3000 | EcruteakMart |  |
| 59 | ZAP CANNON | 5500 | BlackthornMart |  |
| 60 | SWEET SCENT | 2000 | VioletMart |  |
| 61 | DETECT | 3000 | SaffronCity_Mart |  |
| 62 | DAZZLING GLEAM | 3000 | EcruteakMart |  |
| 63 | PLAY ROUGH | 3000 | FuchsiaCity_Mart |  |
