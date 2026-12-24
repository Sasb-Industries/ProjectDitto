# Everything Legacy changed that we do not have

Prepared 2026-12-23 at Sasha's request, after the early level-up moves showed that [legacy_study.md](legacy_study.md) had been incomplete. **Decided and built the same day,** except the rematch teams (15); see "As built".

**How it was checked:** a script compared Emerald Legacy's published data, table by table, with the original game and with ours: level-up, TM, tutor and egg moves, stats, abilities, evolutions, moves, wild Pokémon and Hoenn's trainers. The same was done for Crystal Legacy's level-up moves, egg moves, move numbers and ordinary Johto trainers. Both main documents and release notes were read. Nothing was played.

## Sasha's answers (2026-12-23)

Asked one category at a time. These replace the picks below where they differ.

| | Decided |
|---|---|
| 1 | All 18 full lists |
| 2 | All, both games' attacks |
| 3 | **All the remaining level-up moves too**, so every move either Legacy game added |
| 4, 5 | Legacy's Pokémon at our levels, for the 131 ordinary teams and the 19 gym, rival and boss teams |
| 6 | The 43 one-species Johto teams get varied |
| 7 | Shroomish for Numel, Whismur for Snorunt, Relicanth for Bagon |
| 8, 9 | All TM, HM, tutor and egg moves |
| 10 | The berry shop; Sitrus and Lum only after Norman |
| 11, 12, 13 | All: Stockpile, Sand Veil, faster eggs, quicker fishing |
| 14 | All ten move changes, not only the three picked |
| 15 | Rematch teams later, once their levels are planned |
| 16 | **Now, not after 1.0:** the egg-move teacher, contest and Trick House prizes with Pokéblocks past the limit, and the Battle Frontier teams (still to be compared) |
| Left out before | **Now taken:** the four type changes (Razor Wind also traps), and Recover, Softboiled and Milk Drink at 5 uses with Waterfall at 70. Still out: Outrage 110, Hi Jump Kick 120, Petal Dance 100, Thrash 100, and the stat changes |

## As built (2026-12-23)

- **Level-up moves:** 1,096 rows on 338 species. A move an evolved form could no longer reach, or that would push a better attack out of wild Pokémon's and trainers' movesets, sits at level 1: the Move Relearner teaches it. 97 egg moves, 89 TM and HM, 10 tutor.
- **Ordinary Hoenn teams:** 14 of the 131 are fought on the late return, not the first visit. They have Legacy's Pokémon at our late levels (`LEGACY_TEAMS` in `hoenn_levels.py`). 12 teams came out as they were once lowered to our levels. No team's top level moved.
- **Johto:** the 43 teams are `LEGACY_TEAMS` in `import_crystal_trainers.py`; Legacy's choice where it fits, evolved to suit our levels.
- **Eggs** take a step off every 192 steps instead of 256. **Fishing** has one round.
- **Berry seller:** in the flower shop on Route 104. Sitrus costs 200, Lum and Leppa 300, the rest 20.
- **Egg-move teacher:** beside the Move Relearner in Fallarbor, for a HEART SCALE. Teaches the egg moves of the whole line.
- **Contest prizes:** the museum's curator in Lilycove gives a Pokémon for each painting (a Master Rank win of 800 or more), once each: Slaking (Cool), Milotic (Beauty), Delcatty (Cute), Gardevoir (Smart), Aggron (Tough). Level 80 rather than Legacy's 50, because late Hoenn is at 82 to 90 here. The Trick House's last puzzle gives an Eevee, also Lv 80 (Legacy: 25).
- **Pokéblocks:** a Pokémon eats until all five conditions are full. Past 100 sheen a block does less, but always at least 1.
- **Battle Frontier:** Legacy's 912 sets, trainers' lists, Battle Tents and Frontier Brains. **Left out:** its 23 sets of Mew, Celebi, Jirachi and Deoxys, because the player may not bring those either and our Mew is far stronger; Greta's Deoxys is Emerald's Gengar. Also left out: its change to the Factory opponents' thinking, and Steven's team at the Space Center. 39 of the sets' moves cannot be learned by that Pokémon here; Emerald's own sets did the same. `check_frontier_sets.py` checks all of them.

## What the first study got wrong

- It counted Legacy's 329 changed level-up lists, took about 40 species' worth, and never said how much was left. **934 level-up moves that Emerald Legacy added are missing here, plus 167 that only Crystal Legacy has.** Many are repeats along an evolution line or minor.
- It said TM and tutor changes had been read. None were built or listed.
- It named ordinary trainers, rematches, egg moves and Crystal's lists as not read, but did not say how large they were.
- It missed four small things altogether: Stockpile, Sand Veil, faster eggs and shorter fishing.

## Picks

| | What | Size | Pick |
|---|---|---|---|
| 1 | **Pokémon that evolve by stone or trade stop learning moves.** Ours: Raichu, Clefable, Wigglytuff, Victreebel and Delcatty learn nothing after evolving; the other 13 learn one to three. Legacy gives them full lists. | 18 species, 154 moves | **Take all** |
| 2 | **Better attacks by level:** a clearly stronger attack of the Pokémon's own type, or a first good attack of a new type (Sludge Bomb, Bubble Beam, Earthquake, Thunderbolt, Signal Beam and so on) | 336 moves, 212 species; 58 more from Crystal Legacy | **Take all** |
| 3 | The remaining level-up moves: status moves, weaker or repeated attacks | the rest | Leave |
| 4 | **Ordinary Hoenn trainers on the first visit.** Legacy swaps repeats for more varied Pokémon; all of these are still Emerald's originals here | 131 teams | **Take the Pokémon, keep our levels** |
| 5 | **Hoenn's first five gyms, the rival, Tabitha and Maxie before the storm.** Left alone on purpose last time ("balanced, and where a new player starts") | 19 teams | **Take the Pokémon, keep our levels** |
| 6 | **Ordinary Johto trainers.** Legacy changed 126 of the 200 compared; in 43 of those ours still has one species | 43 teams | **Give those 43 a second species**, by Legacy's choice where it suits our levels |
| 7 | **Hoenn's in-game trades.** Ours still ask a Ralts for a Seedot, a Volbeat for a Plusle and a Bagon for a Horsea. Legacy: Shroomish for Numel, Whismur for Snorunt, Kecleon for Loudred, Relicanth for Bagon | 3 trades | **Take the first, second and fourth** in those three houses |
| 8 | TM and HM compatibility (Shadow Ball for Vulpix, Psychic for Psyduck, Fly for Gyarados, Strength for eleven more) and tutor moves | 89 and 10 | **Take all**; badge gates do not depend on them |
| 9 | Egg moves (Wish for Chansey, Heat Wave for Houndour, Will-O-Wisp for Misdreavus) | 97, 75 species | **Take all** |
| 10 | **A berry shop in Hoenn:** the basic berries from the start, Sitrus and Lum after Norman. No shop here sells them | 1 shop | **Take** |
| 11 | Stockpile raises Defense and Sp. Def; Sand Veil also gives half again Sp. Def in a sandstorm | 2 rules | **Take** |
| 12 | Eggs hatch in three quarters of the steps | all eggs | **Take** |
| 13 | Fishing never needs several rounds of "..." | 1 rule | **Take** |
| 14 | Move numbers left out: Extreme Speed 15 uses; Ice Beam, Psychic and Sludge Bomb 15; Crabhammer 110 at 100%; Dragon Claw 90; Sky Attack in one turn at 120; Muddy Water 85 at 95%, lowers Speed; Hyper Voice 100, confuses; Doom Desire 150 | 10 | **Take Extreme Speed, Crabhammer and Sky Attack**; the rest are strong already |
| 15 | Rematch teams of Hoenn's ordinary trainers, up to six Pokémon | 214 changed, 158 still the originals here | Later; their levels need planning first |
| 16 | An egg-move teacher; Pokéblocks without the 255 limit; contest and Trick House prizes; Battle Frontier teams | | Later, after 1.0 |

Picks 1, 2, 8 and 9 change what wild Pokémon and trainers know, because the game gives them their latest four moves. They need the same check as the early moves: every trainer and wild table compared before and after. An evolved form gets a move only if it can still reach that level by levelling. None of the picks changes the save.

## Left out on purpose

Still the advice, now all in one place:

(The type changes, and the weaker Recover, Softboiled, Milk Drink and Waterfall, were on this list and are now in.)

- Outrage 110, Hi Jump Kick 120, Petal Dance 100, Thrash 100.
- Stats where Legacy made up for having no physical/special split: Entei, Flareon, Sneasel, Crawdaunt, Meditite, Medicham, Marill, Azumarill, and part of its changes to Swinub, Piloswine, Sceptile, Shedinja, Cacturne, Dusclops, Banette and Illumise. Crystal Legacy's stats are otherwise the ones we took.
- Wild Pokémon: gone through one by one in [legacy_spawns.md](legacy_spawns.md).
- Repels at 10, free fast travel, unlimited tutors, difficulty modes, Steven as Champion, Zinnia, the developers' battles, Wally's new story and leader rematches (ideas.md).

## Still not compared

- The teams of battles we do not have (leader and Elite Four rematches, Zinnia).
- Crystal Legacy's Kanto trainers and wild Pokémon: our Kanto is FireRed's.
- 22 Johto trainers whose names did not match, and Crystal Legacy's TM lists, which are not in the files we have.

## Pick 1: full lists after a stone or a trade

| Pokémon | Moves we lack |
|---|---|
| Raichu | Growl 1, Thunder Wave 8, Double Team 15, Slam 20, Agility 33, Thunder 41, Light Screen 45 |
| Nidoqueen | Fury Swipes 1, Growl 1, Bite 20, Helping Hand 23, Magnitude 23, Sludge Bomb 32, Flatter 38, Earthquake 42, Crunch 47, Superpower 52 |
| Nidoking | Fury Attack 1, Leer 1, Horn Attack 18, Magnitude 27, Helping Hand 30, Earthquake 36, Flatter 43, Earthquake 47, Megahorn 52, Horn Drill 60 |
| Clefable | Growl 1, Pound 1, Encore 5, Follow Me 17, Defense Curl 25, Cosmic Power 33, Moonlight 37, Light Screen 41, Meteor Mash 45 |
| Ninetales | Roar 5, Will O Wisp 17, Imprison 26, Flamethrower 29, Shadow Ball 36, Sunny Day 40, Fire Blast 43, Grudge 47 |
| Wigglytuff | Charm 7, Rollout 16, Fake Tears 19, Lovely Kiss 22, Body Slam 26, Rest 29, Encore 33, Hyper Voice 36, Mimic 39, Double Edge 41 |
| Vileplume | Sweet Scent 5, Poison Powder 7, Sleep Powder 18, Acid 23, Moonlight 28, Giga Drain 32, Sludge Bomb 36 |
| Arcanine | Leer 13, Flame Wheel 24, Take Down 28, Helping Hand 31, Flamethrower 35, Agility 43 |
| Poliwrath | Bubble 1, Mist 10, Bubble Beam 20, Karate Chop 25, Rain Dance 29, Belly Drum 43, Hydro Pump 51 |
| Victreebel | Growth 1, Wrap 1, Growth 6, Wrap 11, Poison Powder 15, Stun Spore 16, Acid 20, Sludge Bomb 32, Leaf Blade 40, Slam 54 |
| Cloyster | Clamp 1, Tackle 1, Bubble Beam 22, Ice Beam 49, Hydro Pump 55 |
| Exeggutor | Uproar 1, Reflect 7, Leech Seed 13, Stun Spore 25, Psybeam 28, Poison Powder 35, Sleep Powder 37, Solar Beam 43, Psychic 48 |
| Starmie | Camouflage 14, Bubble Beam 25, Light Screen 30, Minimize 35, Psychic 37, Cosmic Power 41, Hydro Pump 46, Refresh 55 |
| Bellossom | Charm 1, Poison Powder 7, Mega Drain 13, Sleep Powder 18, Razor Leaf 23, Morning Sun 28, Giga Drain 32, Sunny Day 36 |
| Politoed | Rain Dance 30, Body Slam 33, Ice Beam 40, Light Screen 42, Hydro Pump 45 |
| Ludicolo | Water Gun 1, Water Gun 8, Fury Swipes 14, Water Pulse 18, Fake Out 22, Petal Dance 26, Water Sport 30, Rain Dance 34, Teeter Dance 38, Giga Drain 42, Hydro Pump 49 |
| Shiftry | Fake Out 18, Knock Off 18, Razor Leaf 21, Torment 25, Synthesis 26, Faint Attack 30, Sunny Day 34, Swagger 37, Razor Wind 40, Leaf Blade 46, Extrasensory 49 |
| Delcatty | Tackle 1, Tail Whip 3, Assist 16, Take Down 19, Covet 21, Charm 23, Faint Attack 26, Fake Out 31, Encore 33, Heal Bell 37, Double Edge 41, Mimic 43, Wish 47 |

## Pick 2: better attacks by level

| Pokémon | Own type | New type |
|---|---|---|
| Venusaur | Acid 10 | - |
| Blastoise | Bubble Beam 21 | Ice Beam 50 |
| Butterfree | Signal Beam 37 | - |
| Beedrill | Sludge 25 | - |
| Pidgeot | Extreme Speed 36 | - |
| Rattata | - | Dig 23 |
| Raticate | - | Dig 23 |
| Fearow | Aerial Ace 25 | - |
| Sandshrew | Earthquake 33 | - |
| Sandslash | Dig 20, Earthquake 33 | Metal Claw 16 |
| Vulpix | - | Shadow Ball 36 |
| Golbat | Sludge 27 | - |
| Paras | Twineedle 32 | - |
| Parasect | Twineedle 32 | - |
| Persian | Take Down 28, Double Edge 38 | - |
| Psyduck | Water Gun 7, Bubble Beam 22 | - |
| Golduck | Water Gun 7, Bubble Beam 22 | - |
| Poliwag | Bubble Beam 20 | - |
| Poliwhirl | Bubble Beam 20 | Karate Chop 25 |
| Tentacool | Whirlpool 11, Sludge Bomb 34 | - |
| Ponyta | - | Double Kick 25 |
| Rapidash | - | Double Kick 25, Hi Jump Kick 40 |
| Magnemite | Thunderbolt 36 | - |
| Magneton | Thunderbolt 36 | - |
| Farfetchd | Air Cutter 24 | - |
| Dewgong | Bubble Beam 25 | - |
| Gastly | Shadow Ball 44 | - |
| Haunter | Shadow Ball 44 | - |
| Gengar | Shadow Ball 44 | - |
| Krabby | - | Metal Claw 29 |
| Kingler | - | Metal Claw 29 |
| Electrode | Volt Tackle 1 | - |
| Lickitung | Body Slam 34 | - |
| Koffing | Sludge Bomb 36 | - |
| Weezing | Sludge Bomb 36 | - |
| Rhyhorn | Rock Throw 12 | - |
| Rhydon | Rock Throw 12 | - |
| Tangela | Giga Drain 31 | - |
| Horsea | Bubble Beam 22 | Aurora Beam 31 |
| Seadra | Bubble Beam 22 | Aurora Beam 31 |
| Goldeen | - | Megahorn 36 |
| Seaking | - | Megahorn 36 |
| Staryu | - | Psychic 37 |
| Scyther | Twineedle 42 | - |
| Tauros | Double Edge 50 | - |
| Gyarados | Bounce 48 | - |
| Omanyte | Bubble Beam 19 | - |
| Omastar | Bubble Beam 19 | - |
| Kabuto | Hydro Pump 55 | - |
| Kabutops | Hydro Pump 55 | - |
| Articuno | Drill Peck 42 | Extrasensory 1 |
| Zapdos | Thunderbolt 49 | Extrasensory 1 |
| Moltres | Drill Peck 42 | Extrasensory 1 |
| Chikorita | Giga Drain 36 | - |
| Bayleef | Giga Drain 36 | - |
| Meganium | Giga Drain 36 | - |
| Sentret | Double Edge 47 | Dig 22 |
| Furret | Double Edge 47 | Dig 22 |
| Hoothoot | Wing Attack 24 | Psybeam 20 |
| Noctowl | Wing Attack 24 | Psybeam 20 |
| Crobat | Sludge 27 | - |
| Chinchou | Bubble Beam 28 | - |
| Lanturn | Bubble Beam 28 | - |
| Togetic | Wing Attack 24 | - |
| Natu | Confusion 5, Air Cutter 17, Psybeam 21, Drill Peck 40 | - |
| Xatu | Confusion 5, Air Cutter 17, Psybeam 21, Drill Peck 40 | - |
| Marill | - | Superpower 39 |
| Azumarill | - | Superpower 39 |
| Jumpluff | Gust 25, Giga Drain 44 | - |
| Yanma | Twineedle 25, Signal Beam 40 | - |
| Quagsire | Bubble Beam 25, Muddy Water 50 | - |
| Slowking | Psybeam 25 | - |
| Misdreavus | Shadow Ball 27 | - |
| Dunsparce | - | Dig 18 |
| Gligar | Earthquake 36 | - |
| Qwilfish | Sludge 20, Sludge Bomb 46 | - |
| Scizor | Twineedle 42 | - |
| Sneasel | Knock Off 12 | - |
| Slugma | Flame Wheel 21 | - |
| Magcargo | Flame Wheel 21, Rock Blast 27 | - |
| Swinub | Earthquake 39 | - |
| Houndoom | Flame Wheel 22 | - |
| Kingdra | Bubble Beam 22, Dragon Breath 36 | Aurora Beam 31 |
| Phanpy | Earthquake 40 | - |
| Stantler | Double Edge 54 | - |
| Hitmontop | - | Dig 29 |
| Raikou | Thunderbolt 41 | Extrasensory 71 |
| Entei | - | Extrasensory 61 |
| Suicune | - | Extrasensory 51 |
| Lugia | Psycho Boost 66 | - |
| Sceptile | Razor Leaf 16 | Dragon Claw 48 |
| Combusken | Fire Punch 23 | - |
| Marshtomp | Bubble Beam 21 | - |
| Swampert | Bubble Beam 21 | - |
| Beautifly | Air Cutter 20, Signal Beam 43 | - |
| Dustox | Leech Life 10, Signal Beam 43 | - |
| Lombre | Mega Drain 26, Giga Drain 42 | - |
| Nuzleaf | Knock Off 18, Razor Leaf 21 | - |
| Ninjask | - | Metal Claw 38 |
| Shedinja | Astonish 21 | Faint Attack 38 |
| Pelipper | Water Pulse 18, Air Cutter 30 | - |
| Masquerain | Air Cutter 26, Signal Beam 47 | Hydro Pump 46 |
| Kecleon | Double Edge 44 | - |
| Baltoy | Psychic 36, Earthquake 42 | - |
| Claydol | Psychic 36, Earthquake 42 | - |
| Nosepass | - | Thunderbolt 40 |
| Torkoal | Overheat 50 | - |
| Sableye | Bite 13, Shadow Punch 24, Crunch 27 | - |
| Barboach | Muddy Water 29 | - |
| Whiscash | Muddy Water 29 | - |
| Luvdisc | Water Pulse 20, Hydro Pump 46 | - |
| Carvanha | Water Pulse 19, Hydro Pump 50 | - |
| Trapinch | Earthquake 48 | Rock Slide 40 |
| Hariyama | Superpower 55 | - |
| Manectric | Thunder Shock 7, Thunderbolt 36 | - |
| Numel | Eruption 45 | Rock Slide 33 |
| Camerupt | Flame Wheel 17 | - |
| Cacturne | Pursuit 17 | - |
| Glalie | Icicle Spear 24 | - |
| Lunatone | Psybeam 25, Ancient Power 29, Rock Slide 41 | - |
| Solrock | Psychic 41 | - |
| Plusle | Thunderbolt 28 | - |
| Minun | Thunderbolt 28 | - |
| Mawile | Metal Claw 20, Meteor Mash 45 | - |
| Altaria | Air Cutter 16 | - |
| Duskull | Shadow Punch 34 | - |
| Roselia | Sludge 27 | - |
| Tropius | Air Cutter 30 | - |
| Loudred | - | Bite 26, Crunch 37 |
| Banette | Lick 1, Astonish 14 | Revenge 25 |
| Seviper | - | Iron Tail 45 |
| Zangoose | - | Metal Claw 25 |
| Castform | Headbutt 15 | - |
| Volbeat | Silver Wind 23 | - |
| Illumise | Silver Wind 23, Signal Beam 35 | - |
| Lileep | Mega Drain 18, Giga Drain 35 | - |
| Cradily | Rock Throw 15, Mega Drain 18, Giga Drain 35 | - |
| Anorith | Rock Throw 15, Twineedle 37 | - |
| Armaldo | Rock Throw 15, Twineedle 37 | - |
| Bagon | - | Flamethrower 54 |
| Shelgon | - | Flamethrower 54 |
| Salamence | Twister 15 | Flamethrower 54 |
| Chimecho | Extrasensory 30 | - |
| Ivysaur | Acid 10 | - |
| Charmander | Fire Punch 22 | - |
| Squirtle | Bubble Beam 21 | - |
| Wartortle | Bubble Beam 21 | - |
| Pikachu | Volt Tackle 50 | - |
| NidoranF | Sludge Bomb 32 | - |
| Nidorina | Sludge Bomb 32 | - |
| Nidorino | Sludge Bomb 37 | - |
| Zubat | Sludge 27 | - |
| Oddish | Giga Drain 32, Sludge Bomb 36 | - |
| Gloom | Mega Drain 13, Giga Drain 32, Sludge Bomb 36 | - |
| Venonat | Signal Beam 39, Sludge Bomb 43 | - |
| Venomoth | Signal Beam 39, Sludge Bomb 43 | - |
| Meowth | Take Down 28, Double Edge 38 | - |
| Bellsprout | Sludge Bomb 32, Leaf Blade 40 | - |
| Weepinbell | Sludge Bomb 32, Leaf Blade 40 | - |
| Tentacruel | Sludge Bomb 34 | - |
| Slowbro | Psybeam 25 | - |
| Doduo | Bounce 24, Double Edge 50 | Jump Kick 44 |
| Dodrio | Bounce 24, Double Edge 50 | Jump Kick 44 |
| Shellder | Bubble Beam 22, Hydro Pump 55 | - |
| Onix | Dig 18, Rock Slide 33, Earthquake 41 | - |
| Exeggcute | Mega Drain 19, Psybeam 28, Giga Drain 31, Psychic 48 | - |
| Kangaskhan | Double Edge 54 | - |
| Jynx | Icy Wind 13, Psychic 42 | - |
| Pinsir | Twineedle 28 | - |
| Lapras | Icy Wind 15 | - |
| Vaporeon | Bubble Beam 30 | - |
| Quilava | Heat Wave 45, Fire Blast 50 | - |
| Typhlosion | Heat Wave 45, Fire Blast 50, Eruption 60 | - |
| Ledyba | Silver Wind 21, Signal Beam 38 | Giga Drain 42 |
| Ledian | Silver Wind 21, Signal Beam 38 | Giga Drain 42 |
| Spinarak | Twineedle 21, Megahorn 43 | Giga Drain 39 |
| Ariados | Twineedle 21, Megahorn 43 | Giga Drain 39 |
| Igglybuff | Double Slap 14 | - |
| Ampharos | Thunderbolt 47, Zap Cannon 56 | - |
| Hoppip | Gust 25, Giga Drain 44 | - |
| Skiploom | Gust 25, Giga Drain 44 | - |
| Murkrow | Wing Attack 22, Drill Peck 36 | - |
| Girafarig | Psychic 38, Body Slam 42 | Bite 20 |
| Steelix | Earthquake 53 | - |
| Heracross | Pin Missile 19, Twineedle 34, Cross Chop 49 | - |
| Miltank | Double Edge 55 | - |
| Wingull | Air Cutter 33 | - |
| Crawdaunt | Crunch 40 | - |
| Sharpedo | Water Pulse 19, Hydro Pump 50 | - |
| Vibrava | Earthquake 48 | Signal Beam 40 |
| Flygon | Earthquake 48 | Signal Beam 40 |
| Spheal | Water Pulse 25, Hydro Pump 47 | - |
| Sealeo | Water Pulse 25, Hydro Pump 47 | - |
| Walrein | Icicle Spear 1, Water Pulse 25, Hydro Pump 47 | - |
| Snorunt | Icicle Spear 24 | - |
| Meditite | Rolling Kick 23, Extrasensory 29 | - |
| Medicham | Karate Chop 14, Rolling Kick 23, Extrasensory 29 | - |
| Absol | Crunch 40 | - |
| Shuppet | Lick 1, Astonish 14 | Revenge 25 |
| Aron | Rock Blast 23, Rock Slide 37 | Submission 42 |
| Lairon | Rock Throw 9, Rock Blast 23, Rock Slide 37 | Submission 42 |
| Aggron | Rock Throw 9, Rock Blast 23, Rock Slide 37 | Submission 42, Earthquake 55 |
| Regirock | Rock Blast 45 | - |
| Regice | Blizzard 45 | - |
| Registeel | Meteor Mash 45 | - |
| Eevee | - | Double Kick 16 |
| Unown | - | Ancient Power 1 |
| Teddiursa | - | Submission 44 |
| Ursaring | - | Submission 44 |
| Spinda | - | Petal Dance 32, Outrage 39 |
| Vigoroth | - | Faint Attack 22 |
| Exploud | - | Bite 26, Crunch 37 |

Only in Crystal Legacy: Charmander Flame Wheel 19; Charmeleon Flame Wheel 19; Arbok Sludge 27; Nidoking Sludge Bomb 36; Zubat Sludge Bomb 36; Golbat Sludge Bomb 36; Bellsprout Sludge 30; Weepinbell Sludge 30; Victreebel Sludge 30; Tentacool Sludge 25; Tentacruel Sludge 20; Seel Water Gun 5, Bubble Beam 25; Dewgong Water Gun 1; Exeggutor Giga Drain 1, Mega Drain 20; Jynx Confusion 13; Pinsir Megahorn 48; Jolteon Thunderbolt 36; Kabuto Rock Throw 7; Kabutops Rock Throw 7; Crobat Sludge Bomb 36; Politoed Bubble Beam 20; Sunkern Petal Dance 31; Sunflora Mega Drain 10; Wooper Bubble Beam 16; Pineco Pin Missile 7; Forretress Pin Missile 1; Dunsparce Tackle 1; Gligar Wing Attack 24; Steelix Dig 18, Rock Slide 1; Qwilfish Bubble Beam 30; Corsola Hydro Pump 45; Remoraid Hydro Pump 44; Octillery Hydro Pump 44; Mantine Hydro Pump 49; Skarmory Wing Attack 28; Smoochum Icy Wind 17; Elekid Thunder Shock 1; Magby Flame Wheel 17; Entei Flame Wheel 11; Larvitar Rock Throw 8; Pupitar Rock Throw 1; Tyranitar Rock Throw 1; Celebi Mega Drain 20, Psybeam 30, Giga Drain 35, Psychic 40; Venusaur Ancient Power 50; Charizard Outrage 48; Squirtle Ice Beam 47; Wartortle Ice Beam 47; Flareon Double Kick 16; Sentret Thief 9; Furret Thief 1; Umbreon Double Kick 16; Magcargo Earthquake 50.

## Picks 4 and 5: Hoenn, first visit

Names are the game's internal ones; numbers are levels. Legacy's levels are shown but would not be taken.

| Trainer | Ours | Legacy |
|---|---|---|
| **Roxanne1** | Geodude 12, Geodude 12, Nosepass 15 | Anorith 13, Lileep 12, Nosepass 15 |
| **Brawly1** | Machop 16, Meditite 16, Makuhita 19 | Makuhita 17, Meditite 16, Breloom 19 |
| **Wattson1** | Voltorb 20, Electrike 20, Magneton 22, Manectric 24 | Chinchou 24, Magneton 23, Plusle 24, Manectric 25 |
| **Flannery1** | Numel 24, Slugma 24, Camerupt 26, Torkoal 29 | Vulpix 29, Magcargo 28, Camerupt 30, Torkoal 32 |
| **Norman1** | Spinda 27, Vigoroth 27, Linoone 29, Slaking 31 | Vigoroth 31, Girafarig 30, Linoone 31, Slaking 33 |
| **BrendanRoute110Mudkip** | Slugma 18, Wingull 18, Grovyle 20 | Spoink 20, Torkoal 18, Grovyle 22 |
| **BrendanRoute110Treecko** | Wingull 18, Lombre 18, Combusken 20 | Spoink 20, Wailmer 18, Combusken 22 |
| **BrendanRoute110Torchic** | Lombre 18, Slugma 18, Marshtomp 20 | Spoink 20, Shroomish 18, Marshtomp 22 |
| **MayRoute110Mudkip** | Wingull 18, Slugma 18, Grovyle 20 | Spoink 20, Torkoal 18, Grovyle 22 |
| **MayRoute110Treecko** | Wingull 18, Lombre 18, Combusken 20 | Spoink 20, Wailmer 18, Combusken 22 |
| **MayRoute110Torchic** | Lombre 18, Slugma 18, Marshtomp 20 | Spoink 20, Shroomish 18, Marshtomp 22 |
| **BrendanRustboroTreecko** | Lotad 13, Torchic 15 | Spoink 13, Torchic 15 |
| **BrendanRustboroMudkip** | Wingull 13, Treecko 15 | Spoink 13, Treecko 15 |
| **TabithaMtChimney** | Numel 18, Poochyena 20, Numel 22, Zubat 22 | Cacnea 25, Lairon 25, Zangoose 26 |
| **BrendanRustboroTorchic** | Slugma 13, Mudkip 15 | Spoink 13, Mudkip 15 |
| **MayRustboroMudkip** | Wingull 13, Treecko 15 | Spoink 13, Treecko 15 |
| **MaxieMtChimney** | Mightyena 24, Zubat 24, Camerupt 25 | Mightyena 26, Golbat 26, Nuzleaf 25, Camerupt 28 |
| **MayRustboroTreecko** | Lotad 13, Torchic 15 | Spoink 13, Torchic 15 |
| **MayRustboroTorchic** | Torkoal 13, Mudkip 15 | Spoink 13, Mudkip 15 |
| Sawyer1 | Geodude 21 | Graveler 26 |
| GruntPetalburgWoods | Poochyena 9 | Poochyena 8, Carvanha 8 |
| Marcel | Manectric 79, Shiftry 79 | Heracross 32, Girafarig 32 |
| GruntRusturfTunnel | Poochyena 11 | Poochyena 11, Carvanha 11 |
| GruntMuseum1 | Carvanha 15 | Carvanha 16, Zubat 17 |
| GruntMuseum2 | Zubat 14, Carvanha 14 | Poochyena 17, Tentacool 18 |
| Rose1 | Roselia 14, Shroomish 14, Roselia 14 | Oddish 17, Shroomish 16, Roselia 18 |
| Foster | Sandshrew 25, Sandslash 25 | Sandslash 28, Sandslash 28 |
| Lola1 | Azurill 12, Azurill 12 | Azurill 12, Marill 14 |
| Austina | Marill 26 | Azumarill 26 |
| Gwen | Marill 26 | Azumarill 26 |
| Simon | Azurill 12, Marill 12 | Corphish 12, Psyduck 14 |
| Charlie | Marill 26 | Linoone 30 |
| Jennifer | Sableye 79 | Swalot 33 |
| Cindy1 | Zigzagoon 7 | Skitty 7 |
| Cindy2 | Zigzagoon 11 | Skitty 11 |
| Melissa | Marill 21 | Azumarill 26 |
| Sheila | Shroomish 21 | Breloom 25 |
| Shirley | Numel 21 | Spoink 25 |
| Winston1 | Zigzagoon 7 | Slakoth 7 |
| Steve1 | Aron 19 | Seviper 23 |
| Thalia1 | Wailmer 25, Horsea 25 | Roselia 29, Swablu 29 |
| GruntMtChimney1 | Numel 20 | Vulpix 26 |
| Darrin | Tentacool 24, Wingull 24, Tentacool 24 | Tentacool 28, Pelipper 28, Tentacool 28 |
| Takao | Machop 13 | Machop 14, Machop 14 |
| Nob1 | Machop 19 | Machoke 26 |
| Yuji | Makuhita 26, Machoke 26 | Medicham 27 |
| Kirk | Electrike 17, Voltorb 17 | Voltorb 20, Electrike 20 |
| Jace | Slugma 23 | Vulpix 27 |
| Drew | Sandshrew 23 | Sandslash 27 |
| Beau | Baltoy 21, Sandshrew 21, Baltoy 21 | Baltoy 26, Sandshrew 26, Trapinch 26 |
| Justin | Kecleon 24 | Machoke 25 |
| Ethan1 | Zigzagoon 20, Taillow 20 | Swellow 25, Linoone 25 |
| Autumn | Shroomish 21 | Breloom 26 |
| Edward | Abra 15 | Kadabra 16 |
| Jaclyn | Abra 16 | Kadabra 19 |
| Jerry1 | Ralts 9 | Meditite 12, Ralts 12 |
| Ted | Ralts 17 | Kirlia 22 |
| Paul | Numel 15, Oddish 15, Wingull 15 | Numel 18, Oddish 19, Gulpin 18 |
| Georgia | Shroomish 16, Beautifly 16 | Surskit 18, Beautifly 20 |
| Shelby1 | Meditite 21, Makuhita 21 | Hariyama 26 |
| Josh | Geodude 10 | Geodude 9, Aron 10, Geodude 9 |
| Tommy | Geodude 8, Geodude 8 | Geodude 9, Aron 10 |
| Joey | Machop 9 | Machop 9, Vulpix 8 |
| Ben | Zigzagoon 17, Gulpin 17 | Linoone 18, Gulpin 17 |
| Eddie | Zigzagoon 14, Zigzagoon 16 | Nincada 16, Nuzleaf 16 |
| Timmy | Aron 15, Electrike 13 | Aron 16, Gulpin 16 |
| Andrew | Magikarp 5, Tentacool 10, Magikarp 15 | Barboach 15, Tentacool 15, Magikarp 19 |
| Ivan | Magikarp 5, Magikarp 6, Magikarp 7 | Magikarp 5, Goldeen 7 |
| Claude | Magikarp 16, Goldeen 17, Barboach 18 | Barboach 23, Goldeen 23, Barboach 23 |
| Elliot1 | Magikarp 10, Tentacool 7, Magikarp 10 | Tentacool 12, Corphish 12 |
| Ned | Tentacool 11 | Horsea 11, Tentacool 11, Horsea 11 |
| Dale | Tentacool 11, Wailmer 14, Tentacool 11, Wailmer 14 | Wailmer 16, Tentacool 15, Wailmer 16 |
| Nolan | Barboach 19 | Gyarados 20 |
| Barny | Tentacool 25, Carvanha 25 | Barboach 26, Carvanha 26 |
| Wade | Tentacool 16 | Barboach 19 |
| Jacob | Voltorb 6, Voltorb 6, Magnemite 14 | Taillow 18, Voltorb 20, Ponyta 18 |
| Anthony | Magnemite 14, Magnemite 14 | Plusle 18, Doduo 18 |
| Jasmine | Magnemite 14, Magnemite 14, Voltorb 6 | Doduo 18, Ponyta 20, Voltorb 18 |
| Dylan1 | Doduo 17 | Doduo 17, Ponyta 17 |
| Demetrius | Zigzagoon 25, Electrike 25 | Magcargo 28, Manectric 28 |
| Perry | Wingull 26 | Pelipper 27 |
| Jani | Marill 26 | Spheal 30 |
| Lao1 | Koffing 17, Koffing 17, Koffing 17 | Koffing 21, Gulpin 22, Koffing 23 |
| Lung | Koffing 18, Ninjask 18 | Nincada 22, Ninjask 22 |
| Cyndy1 | Meditite 18, Makuhita 18 | Meditite 25 |
| Cora | Meditite 27 | Machoke 30 |
| Beverly | Wingull 25, Wailmer 25 | Tentacool 28, Tentacool 28 |
| Imani | Marill 26 | Corsola 28 |
| Denise | Wingull 25, Goldeen 25 | Spheal 28, Goldeen 28 |
| Beth | Goldeen 26 | Corsola 28 |
| Tara | Horsea 25, Marill 25 | Horsea 27, Azumarill 27 |
| Alice | Goldeen 24, Wingull 24, Goldeen 24 | Goldeen 28, Pelipper 28, Goldeen 28 |
| Sienna | Luvdisc 85, Luvdisc 85 | Ludicolo 38, Pelipper 38 |
| Heidi | Sandshrew 22, Baltoy 22 | Sandshrew 27, Cacnea 27 |
| Becky | Sandshrew 22, Marill 22 | Baltoy 27, Marill 27 |
| Martha | Skitty 23, Swablu 23 | Skitty 25, Spoink 25 |
| Diana1 | Shroomish 19, Oddish 19, Swablu 19 | Vulpix 25, Gloom 25, Swablu 25 |
| Edmond | Wingull 13 | Spheal 15 |
| Dwayne | Wingull 11, Machop 11, Tentacool 11 | Tentacool 13, Machop 13, Clamperl 13 |
| Eli | Numel 23 | Graveler 27 |
| Auron | Manectric 85, Machamp 85 | Manectric 38, Glalie 38, Banette 38 |
| Hector | Zangoose 18, Seviper 18 | Zangoose 25 |
| Isaac1 | Whismur 11, Zigzagoon 11, Aron 11, Poochyena 11, Taillow 11, Makuhita 11 | Snorunt 12, Zigzagoon 12, Aron 12, Poochyena 12, Taillow 12, Makuhita 12 |
| Garrison | Sandslash 26 | Relicanth 29 |
| GruntJaggedPass | Poochyena 22, Numel 22 | Zangoose 26, Numel 26 |
| Marc | Geodude 8, Geodude 8 | Aron 9, Geodude 10 |
| Lilith | Meditite 13 | Meditite 13, Meditite 13 |
| Cristian | Makuhita 13 | Machop 12, Makuhita 14, Machop 12 |
| Athena | Manectric 85, Linoone 85 | Tentacruel 38, Manectric 38, Linoone 38 |
| GruntMtChimney2 | Zubat 20 | Golbat 26 |
| Paxton | Swellow 86, Breloom 86 | Swellow 43, Breloom 43, Chimecho 43 |
| Janice | Marill 9 | Vulpix 11, Marill 11 |
| Robin | Skitty 14, Shroomish 14, Marill 14 | Lombre 15, Zigzagoon 15, Sandshrew 15 |
| Jose | Wurmple 8, Nincada 8 | Silcoon 8, Nincada 8 |
| Kent | Ninjask 78 | Pinsir 25 |
| Clark | Geodude 8 | Geodude 9, Geodude 8 |
| Eric | Geodude 20, Baltoy 20 | Graveler 27, Baltoy 27 |
| Mike2 | Geodude 16, Geodude 16, Machop 16 | Geodude 18, Sableye 18, Rhyhorn 18 |
| Johanna | Goldeen 13 | Horsea 16, Oddish 16 |
| Aidan | Swellow 85, Skarmory 85 | Tropius 38, Skarmory 38 |
| ToriAndTia | Spinda 19, Spinda 19 | Spinda 24, Snorunt 24 |
| Dawson | Zigzagoon 8, Poochyena 8 | Spoink 10, Poochyena 10 |
| Sarah | Lotad 8, Zigzagoon 8 | Lotad 10, Igglybuff 12 |
| Chandler | Tentacool 12, Tentacool 12 | Staryu 13, Corphish 13 |
| Marcos | Voltorb 15 | Voltorb 17, Whismur 17 |
| Wyatt | Aron 18, Aron 18 | Sneasel 23 |
| Angelina | Lombre 18, Marill 18 | Swablu 24, Surskit 24 |
| Charlotte | Nuzleaf 19 | Breloom 24 |
| GruntMagmaHideout6 | Mightyena 79 | Ninetales 34 |
| GruntMagmaHideout14 | Mightyena 79 | Weezing 35 |
| Darcy | Pelipper 86, Camerupt 86 | Altaria 45, Cacturne 45, Camerupt 45 |
| Pete | Tentacool 15 | Tentacruel 29 |
| Isabelle | Marill 15 | Azumarill 29 |
| Andres1 | Sandshrew 25, Sandshrew 25 | Baltoy 28, Trapinch 28 |
| Josue | Taillow 25, Wingull 25 | Swablu 28, Swellow 28 |
| Cory1 | Wingull 24, Machop 24, Tentacool 24 | Hariyama 26, Machoke 26, Tentacool 26 |
| Celia | Marill 22, Lombre 22 | Rhyhorn 29, Sandslash 30 |
| Bryan | Sandshrew 22, Sandslash 22 | Cacturne 30, Nosepass 31 |
| Branden | Taillow 22, Nuzleaf 22 | Graveler 30, Sandslash 30 |
| Kyra | Doduo 26, Dodrio 26 | Ponyta 28, Dodrio 31 |
| Jaiden | Ninjask 26, Gulpin 26 | Ninjask 28, Shedinja 30 |
| Alix | Kadabra 26, Kirlia 26 | Kadabra 30, Gardevoir 30 |
| Helene | Meditite 26, Makuhita 26 | Meditite 31, Hariyama 28 |
| Marlene | Meditite 18, Spoink 18 | Kirlia 26, Spoink 26 |
| Johnson | Shroomish 8, Lotad 8 | Poochyena 8, Lotad 8 |
| Melina | Doduo 17 | Ponyta 19 |
| Brandi | Ralts 17 | Kirlia 20 |
| Makayla | Roselia 86, Medicham 86 | Roselia 43, Glalie 43, Medicham 43 |
| Cale | Dustox 79, Beautifly 79 | Trapinch 35, Vibrava 35 |
| Darius | Tropius 79 | Pelipper 32, Tropius 32 |

## Pick 6: Johto teams still of one species

| Trainer | Ours | Crystal Legacy |
|---|---|---|
| Scientist Mitch | Ditto | Electrode |
| Schoolboy Alan1 | Tangela | Tangela, Growlithe |
| Schoolboy Chad1 | Mrmime | Mrmime, Magnemite |
| Bird Keeper Rod | Pidgeot, Pidgeot | Pidgey, Natu |
| Bird Keeper Jose1 | Farfetchd | Fearow, Farfetchd, Pidgeot, Dodrio |
| Lass Bridget | Wigglytuff, Wigglytuff, Wigglytuff | Aipom, Togepi |
| Lass Connie1 | Azumarill | Ponyta, Weepinbell |
| Cooltrainerm Paul | Dragonite, Dragonite, Dragonite | Dratini, Dragonair, Dragonair, Dragonair |
| Cooltrainerm Cody | Seadra, Seadra | Seadra, Dragonair, Golduck, Dragonair |
| Cooltrainerm Mike | Dragonite | Gyarados, Dragonair, Vaporeon |
| Cooltrainerm Brian | Sandslash | Sandslash, Scizor, Sneasel, Ursaring |
| Cooltrainerm Allen | Charizard | Charmeleon, Electabuzz |
| Cooltrainerm Darin | Dragonite | Dragonair, Dragonair, Dragonair, Dragonair |
| Cooltrainerf Fran | Seadra | Seadra, Gyarados, Dragonair |
| Cooltrainerf Lola | Dragonite, Dragonite | Dragonair, Mantine, Lanturn, Dragonair |
| Cooltrainerf Beth1 | Rapidash | Rapidash, Ampharos, Miltank, Lanturn, Gengar |
| Beauty Victoria | Furret, Furret, Furret | Teddiursa, Furret |
| Beauty Samantha | Persian, Persian | Meowth |
| Pokemaniac Larry | Slowbro | Larvitar |
| Pokemaniac Ben | Slowbro | Slowbro, Wartortle |
| Pokemaniac Brent1 | Lickitung | Lickitung, Ivysaur |
| Pokemaniac Ron | Nidoking | Nidoking, Charmeleon |
| Pokemaniac Zach | Rhydon | Rhydon, Pupitar, Heracross |
| Teacher Shirley | Wigglytuff | Jigglypuff, Wigglytuff |
| Bug Catcher Josh | Parasect | Yanma |
| Bug Catcher Arnie1 | Venomoth | Yanma, Venonat |
| Fisher Justin | Magikarp, Magikarp, Magikarp, Magikarp | Tentacool |
| Fisher Raymond | Magikarp, Magikarp, Magikarp, Magikarp | Vaporeon |
| Swimmerm Mathew | Kingler | Krabby, Qwilfish |
| Swimmerf Elaine | Starmie | Starmie |
| Swimmerf Denise | Dewgong | Lapras |
| Sailor Harry | Quagsire | Quagsire |
| Picnicker Tiffany1 | Clefable | Clefable, Wigglytuff |
| Camper Todd1 | Golduck | Azumarill |
| Camper Ted | Primeape | Ursaring, Primeape, Nidoking |
| Sage Jeffrey | Gengar | Gastly, Haunter, Gastly |
| Sage Ping | Gengar, Gengar, Gengar, Gengar, Gengar | Misdreavus |
| Medium Martha | Gengar, Gengar, Gengar | Haunter, Houndour |
| Boarder Ronald | Dewgong, Dewgong, Dewgong | Dewgong, Delibird |
| Boarder Brad | Piloswine, Piloswine | Swinub, Sneasel |
| Boarder Douglas | Cloyster, Cloyster, Cloyster | Shellder, Seel, Cloyster |
| Pokefanm Derek1 | Raichu | Pikachu, Ponyta |
| Pokefanf Jaime | Persian | Umbreon |

## Pick 8: TMs, HMs and tutors

- Brick Break: Solrock
- Bulk Up: Aron, Lairon, Aggron
- Cut: Seedot, Zangoose, Volbeat, Illumise, Lileep, Cradily
- Dive: Corsola, Lotad
- Earthquake: Slugma
- Flash: Vulpix, Ninetales, Tentacool, Tentacruel, Torchic, Combusken, Blaziken, Nosepass, Torkoal, Trapinch, Vibrava, Flygon, Mawile, Aron, Lairon, Aggron
- Fly: Zubat, Golbat, Gyarados, Natu, Beautifly, Masquerain
- Hyper Beam: Baltoy, Loudred
- Ice Beam: Chimecho
- Light Screen: Magnemite, Magneton, Hoothoot, Noctowl, Politoed, Raikou, Entei, Suicune, Milotic
- Overheat: Magmar, Entei
- Psychic: Psyduck, Golduck, Kecleon
- Reflect: Growlithe, Milotic, Illumise
- Rock Smash: Lotad, Roselia, Banette
- Rock Tomb: Slugma, Lileep
- Shadow Ball: Vulpix, Ninetales, Raikou, Entei, Manectric
- Solar Beam: Ninetales, Moltres, Torkoal, Grumpig
- Strength: Zigzagoon, Lotad, Seedot, Sableye, Lunatone, Solrock, Grumpig, Altaria, Whismur, Relicanth, Anorith
- Sunny Day: Electrike, Manectric
- Surf: Wingull
- Thief: Cacnea, Cacturne
- Thunderbolt: Chimecho
- Waterfall: Corsola, Linoone, Lotad
- Tutor, Body Slam: Seadra
- Tutor, Fire Punch: Metang, Metagross
- Tutor, Fury Cutter: Farfetchd
- Tutor, Icy Wind: Chinchou, Misdreavus
- Tutor, Mud Slap: Gligar
- Tutor, Swords Dance: Goldeen, Seaking, Kabuto

## Pick 9: egg moves

Bulbasaur Ancient Power; Charmander Heat Wave; Pidgey Refresh; Rattata Refresh; Ekans Crunch, Refresh; Paras Refresh; Venonat Refresh; Meowth Follow Me; Mankey Faint Attack; Growlithe Curse, Morning Sun; Poliwag Whirlpool; Abra Recycle; Machop Knock Off; Ponyta Baton Pass; Slowpoke Imprison; Farfetchd Baton Pass, Wish; Doduo Baton Pass; Shellder Refresh; Drowzee Baton Pass, Recycle, Wish; Exeggcute Refresh, Wish; Lickitung Helping Hand, Wish; Chansey Recycle, Wish; Kangaskhan Wish; Pinsir Helping Hand; Eevee Jump Kick; Kabuto Baton Pass; Aerodactyl Sky Attack; Snorlax Recycle, Refresh; Ledyba Follow Me, Helping Hand, Refresh; Spinarak Refresh; Pichu Surf; Togepi Heal Bell, Helping Hand, Sky Attack, Tri Attack; Natu Sky Attack; Mareep Heal Bell; Yanma Hypnosis; Misdreavus Will O Wisp; Girafarig Recycle; Pineco Refresh; Snubbull Super Fang; Teddiursa Refresh; Slugma Refresh; Delibird Sky Attack; Houndour Heat Wave; Tyrogue Refresh; Smoochum Flatter; Elekid Follow Me; Magby Follow Me; Treecko Refresh; Poochyena Heal Bell; Zigzagoon Pin Missile; Lotad Uproar; Taillow Baton Pass, Take Down; Shroomish Refresh; Wingull Sky Attack; Wailmer Mirror Coat; Skitty Follow Me; Sableye Helping Hand, Will O Wisp; Carvanha Refresh; Makuhita Refresh; Electrike Overheat, Refresh; Numel Heat Wave; Snorunt Sing; Plusle Charm, Magical Leaf; Minun Charm, Magical Leaf; Duskull Helping Hand; Tropius Baton Pass; Whismur Teeter Dance; Clamperl Curse; Absol Wish; Shuppet Helping Hand; Zangoose Refresh; Aron Ancient Power; Lileep Curse, Harden, Leech Seed; Ralts Recycle; Bagon Refresh, Wish.
