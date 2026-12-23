# Building what we take from the Legacy games

The build spec for questions 80 and 91-96 (Sasha: "Yes, all of it", 2026-12-22). Why each part: [legacy_study.md](legacy_study.md). Numbers are Emerald Legacy's (TheSmithPlays, cRz-Shadows and team) unless the lead changed them for the physical/special split. Values already in the game are shown first.

## Part 1. Moves (`src/data/battle_moves.h`)

113 moves. Types and categories never change. Crunch lowers Defense because it is physical here.

| Move | Change |
|---|---|
| DOUBLE_SLAP | power 15 to 20; accuracy 85 to 100; PP 10 to 35 |
| COMET_PUNCH | power 18 to 25; accuracy 85 to 100; PP 15 to 25 |
| MEGA_PUNCH | power 80 to 90; accuracy 85 to 95 |
| PAY_DAY | power 40 to 60 |
| VICE_GRIP | effect EFFECT_HIT to EFFECT_ATTACK_DOWN_HIT; side-effect chance 0 to 20 |
| CUT | effect EFFECT_HIT to EFFECT_HIGH_CRITICAL; power 50 to 55 |
| FLY | accuracy 95 to 100 |
| BIND | power 15 to 35; accuracy 75 to 100 |
| SLAM | accuracy 75 to 100 |
| VINE_WHIP | power 35 to 40; PP 10 to 25 |
| MEGA_KICK | accuracy 75 to 85; PP 5 to 10 |
| JUMP_KICK | power 70 to 90 |
| ROLLING_KICK | power 60 to 70; accuracy 85 to 100; PP 15 to 25 |
| FURY_ATTACK | power 15 to 18; accuracy 85 to 100 |
| TACKLE | accuracy 95 to 100 |
| WRAP | power 15 to 30; accuracy 85 to 100 |
| TAKE_DOWN | power 90 to 95; accuracy 85 to 100 |
| POISON_STING | power 15 to 30 |
| TWINEEDLE | power 25 to 40 |
| PIN_MISSILE | power 14 to 25; accuracy 85 to 100; PP 20 to 30 |
| SUPERSONIC | accuracy 55 to 70 |
| SONIC_BOOM | accuracy 90 to 100 |
| DISABLE | accuracy 55 to 85 |
| HYDRO_PUMP | accuracy 80 to 85 |
| SUBMISSION | power 80 to 90; accuracy 80 to 100 |
| ABSORB | power 20 to 30; PP 20 to 25 |
| MEGA_DRAIN | power 40 to 50; PP 10 to 25 |
| POISON_POWDER | accuracy 75 to 85 |
| FIRE_SPIN | power 15 to 35; accuracy 70 to 100 |
| ROCK_THROW | accuracy 90 to 95; PP 15 to 25 |
| DIG | power 60 to 70; PP 10 to 20 |
| EGG_BOMB | accuracy 75 to 90; PP 10 to 15 |
| LICK | power 20 to 40 |
| SMOG | accuracy 70 to 100 |
| BONE_CLUB | accuracy 85 to 100; PP 20 to 25 |
| WATERFALL | effect EFFECT_HIT to EFFECT_FLINCH_HIT; side-effect chance 0 to 20 |
| CLAMP | accuracy 75 to 100 |
| SKULL_BASH | power 100 to 130 |
| SPIKE_CANNON | power 20 to 30 |
| CONSTRICT | power 10 to 40; side-effect chance 10 to 30 |
| GLARE | accuracy 75 to 90 |
| POISON_GAS | accuracy 55 to 70 |
| BARRAGE | power 15 to 20; accuracy 85 to 100 |
| LEECH_LIFE | power 20 to 40; PP 15 to 25 |
| BUBBLE | power 20 to 30 |
| DIZZY_PUNCH | PP 10 to 15 |
| FLASH | accuracy 70 to 100 |
| PSYWAVE | accuracy 80 to 95 |
| CRABHAMMER | accuracy 85 to 95 |
| FURY_SWIPES | power 18 to 20; accuracy 80 to 100; PP 15 to 20 |
| BONEMERANG | PP 10 to 20 |
| ROCK_SLIDE | power 75 to 80; accuracy 90 to 95; PP 10 to 15 |
| TRI_ATTACK | power 80 to 85; PP 10 to 15 |
| TRIPLE_KICK | power 10 to 30; accuracy 90 to 100; PP 10 to 15 |
| THIEF | power 40 to 60; PP 10 to 15 |
| FLAME_WHEEL | power 60 to 65 |
| SNORE | power 40 to 60; PP 15 to 20 |
| AEROBLAST | PP 5 to 10 |
| FAINT_ATTACK | power 60 to 70 |
| MUD_SLAP | power 20 to 30; PP 10 to 15 |
| OCTAZOOKA | power 65 to 70; accuracy 85 to 100; PP 10 to 15 |
| ZAP_CANNON | accuracy 50 to 70; PP 5 to 10 |
| ICY_WIND | PP 15 to 20 |
| BONE_RUSH | accuracy 80 to 100; PP 10 to 20 |
| GIGA_DRAIN | power 60 to 75; PP 5 to 15 |
| STEEL_WING | accuracy 90 to 95 |
| SACRED_FIRE | PP 5 to 10 |
| DYNAMIC_PUNCH | accuracy 50 to 70; PP 5 to 10 |
| DRAGON_BREATH | power 60 to 70 |
| IRON_TAIL | accuracy 75 to 90; side-effect chance 30 to 20 |
| METAL_CLAW | power 50 to 60; side-effect chance 10 to 20 |
| VITAL_THROW | PP 10 to 20 |
| CROSS_CHOP | accuracy 80 to 90; PP 5 to 10 |
| TWISTER | power 40 to 50 |
| RAIN_DANCE | PP 5 to 10 |
| SUNNY_DAY | PP 5 to 10 |
| CRUNCH | effect EFFECT_SPECIAL_DEFENSE_DOWN_HIT to EFFECT_DEFENSE_DOWN_HIT |
| ANCIENT_POWER | PP 5 to 10 |
| FUTURE_SIGHT | power 80 to 120; accuracy 90 to 100 |
| ROCK_SMASH | power 20 to 60; side-effect chance 50 to 20 |
| WHIRLPOOL | power 15 to 35; accuracy 70 to 100 |
| BEAT_UP | power 10 to 20 |
| UPROAR | power 50 to 65; PP 10 to 25 |
| HEAT_WAVE | accuracy 90 to 100 |
| WILL_O_WISP | accuracy 75 to 85 |
| SMELLING_SALT | power 60 to 75; PP 10 to 15 |
| KNOCK_OFF | power 20 to 50 |
| DIVE | power 60 to 80; PP 10 to 15 |
| ARM_THRUST | power 15 to 18 |
| LUSTER_PURGE | PP 5 to 15 |
| MIST_BALL | PP 5 to 15 |
| BLAZE_KICK | power 85 to 80; accuracy 90 to 100; PP 10 to 15; side-effect chance 10 to 20 |
| NEEDLE_ARM | power 60 to 80 |
| POISON_FANG | power 50 to 60 |
| CRUSH_CLAW | power 75 to 80; PP 10 to 15 |
| METEOR_MASH | accuracy 85 to 90 |
| ASTONISH | power 30 to 50 |
| WEATHER_BALL | PP 10 to 30 |
| AIR_CUTTER | power 55 to 65 |
| ROCK_TOMB | accuracy 80 to 95; PP 10 to 25 |
| SILVER_WIND | PP 5 to 10 |
| GRASS_WHISTLE | accuracy 55 to 75 |
| SIGNAL_BEAM | power 75 to 85 |
| SHADOW_PUNCH | power 60 to 80 |
| SKY_UPPERCUT | power 85 to 90; accuracy 90 to 95 |
| SAND_TOMB | power 15 to 35; accuracy 70 to 100 |
| BULLET_SEED | power 10 to 15 |
| ICICLE_SPEAR | power 10 to 25; PP 30 to 25 |
| BOUNCE | accuracy 85 to 90; PP 5 to 15 |
| POISON_TAIL | power 50 to 80 |
| COVET | power 40 to 60; PP 40 to 10 |
| LEAF_BLADE | power 70 to 80 |
| ROCK_BLAST | accuracy 80 to 90; PP 10 to 15 |

## Part 2. Level-up moves (`src/data/pokemon/level_up_learnsets.h`)

Add only; remove nothing. Keep each list in level order.

| Pokémon | Move and level |
|---|---|
| Bulbasaur, Ivysaur, Venusaur | GIGA_DRAIN 30, 32, 35 |
| Mudkip, Marshtomp, Swampert | WATERFALL 30, 31, 39 |
| Totodile, Croconaw, Feraligatr | WATERFALL 30, 33, 38 |
| Anorith, Armaldo; Kabuto, Kabutops | ROCK_SLIDE 40, 46; 40, 46 |
| Aerodactyl | ROCK_SLIDE 40 |
| Voltorb, Electrode; Chinchou, Lanturn | THUNDERBOLT 34, 36; 31, 33 |
| Skarmory | DRILL_PECK 42 |
| Shedinja; Shuppet, Banette | SHADOW_PUNCH 38; 30, 32 |
| Ekans, Arbok | POISON_FANG 28, 32 |
| Aipom | DIZZY_PUNCH 31 |
| Gyarados | WATERFALL 35 |
| Qwilfish | WATERFALL 37 |
| Relicanth | ROCK_SLIDE 46 |
| Flygon | DRAGON_CLAW 45 |
| Flareon | FLAME_WHEEL 30 |
| Ponyta, Rapidash | FLAME_WHEEL 20, 20 |
| Entei | CRUNCH 41 |
| Breloom | BRICK_BREAK 33 |
| Parasect | MEGA_DRAIN 22 |
| Piloswine | EARTHQUAKE 39 |
| Sneasel | ICE_PUNCH 33 |

**Waterfall must not open the road early.** Climbing a waterfall now also needs HM07 in the bag, in every place that checks the badge (A at the waterfall, the party menu), because the HM is the reward of the Sevii quest. Whatever the League gate's guard checks must hold too.

## Part 3. Stats (`src/data/pokemon/species_info.h`)

98 Pokémon.

| Pokémon | Change |
|---|---|
| EKANS | HP 35 to 40; Attack 60 to 65; Speed 55 to 60 |
| ARBOK | HP 60 to 62; Attack 85 to 95; Speed 80 to 90 |
| PIKACHU | Defense 30 to 40; Sp. Def 40 to 50 |
| CLEFABLE | Sp. Atk 85 to 95 |
| VULPIX | HP 38 to 45; Defense 40 to 45; Speed 65 to 75; Sp. Atk 50 to 60; Sp. Def 65 to 70 |
| NINETALES | HP 73 to 78; Attack 76 to 71; Defense 75 to 80; Sp. Atk 81 to 86 |
| WIGGLYTUFF | Defense 45 to 55; Sp. Atk 75 to 85; Sp. Def 50 to 55 |
| ODDISH | HP 45 to 50 |
| GLOOM | HP 60 to 70 |
| VILEPLUME | HP 75 to 90; Defense 85 to 95 |
| VENOMOTH | Attack 65 to 75; Speed 90 to 100; Sp. Atk 90 to 95 |
| DUGTRIO | Attack 80 to 90 |
| PONYTA | Speed 90 to 100 |
| RAPIDASH | Speed 105 to 115 |
| DEWGONG | Sp. Atk 70 to 80 |
| GRIMER | Sp. Def 50 to 75 |
| SHELLDER | HP 30 to 35 |
| MAROWAK | HP 60 to 65 |
| HITMONLEE | Defense 53 to 58 |
| HITMONCHAN | Speed 76 to 81 |
| LICKITUNG | HP 90 to 95; Attack 55 to 70; Defense 75 to 85; Sp. Atk 60 to 75; Sp. Def 75 to 85 |
| WEEZING | HP 65 to 75 |
| SEAKING | Attack 92 to 100 |
| MAGMAR | HP 65 to 75 |
| PORYGON | HP 65 to 75; Attack 60 to 70 |
| FURRET | Sp. Atk 45 to 55 |
| LEDIAN | HP 55 to 75 |
| ARIADOS | Speed 40 to 80; Sp. Atk 60 to 70; Sp. Def 60 to 70 |
| TOGETIC | HP 55 to 85; Attack 40 to 50 |
| BELLOSSOM | HP 75 to 90; Defense 85 to 95; Sp. Def 100 to 110 |
| SUDOWOODO | HP 70 to 80; Sp. Def 65 to 85 |
| AIPOM | HP 55 to 70; Attack 70 to 90; Defense 55 to 65; Speed 85 to 90; Sp. Def 55 to 65 |
| SUNFLORA | Sp. Atk 105 to 125 |
| YANMA | HP 65 to 75; Attack 65 to 105; Defense 45 to 65; Sp. Atk 75 to 65 |
| QUAGSIRE | Sp. Atk 65 to 75; Sp. Def 65 to 75 |
| MURKROW | HP 60 to 70; Attack 85 to 105; Defense 42 to 52; Speed 91 to 95; Sp. Atk 85 to 76; Sp. Def 42 to 52 |
| MISDREAVUS | Speed 85 to 90; Sp. Atk 85 to 95; Sp. Def 85 to 95 |
| GLIGAR | HP 65 to 70; Attack 75 to 85; Speed 85 to 90 |
| QWILFISH | HP 65 to 75; Defense 75 to 85; Sp. Atk 55 to 65; Sp. Def 55 to 75 |
| SLUGMA | HP 40 to 50; Attack 40 to 70; Defense 40 to 60; Sp. Def 40 to 60 |
| MAGCARGO | HP 50 to 60; Attack 50 to 80; Defense 120 to 130; Sp. Atk 80 to 90; Sp. Def 80 to 90 |
| SWINUB | HP 50 to 80; Attack 50 to 65; Sp. Def 30 to 40 |
| PILOSWINE | Attack 100 to 110; Sp. Def 60 to 70 |
| CORSOLA | HP 55 to 85; Defense 85 to 95; Sp. Def 85 to 95 |
| DELIBIRD | HP 45 to 60; Attack 55 to 75; Defense 45 to 55; Speed 75 to 80; Sp. Atk 65 to 85 |
| MANTINE | Attack 40 to 50 |
| HITMONTOP | Speed 70 to 75 |
| SCEPTILE | Attack 85 to 90 |
| BLAZIKEN | Speed 80 to 85 |
| MIGHTYENA | HP 70 to 75; Attack 90 to 95; Defense 70 to 75; Speed 70 to 80 |
| LINOONE | Attack 70 to 80 |
| BEAUTIFLY | Attack 70 to 80; Speed 65 to 75; Sp. Atk 90 to 100 |
| DUSTOX | HP 60 to 70; Defense 70 to 80; Sp. Def 90 to 100 |
| LUDICOLO | HP 80 to 90; Sp. Atk 90 to 100 |
| SHIFTRY | Attack 100 to 110; Speed 80 to 85; Sp. Atk 90 to 95 |
| SHEDINJA | Attack 90 to 100 |
| PELIPPER | HP 60 to 70; Sp. Atk 85 to 95 |
| MASQUERAIN | Speed 60 to 80; Sp. Atk 80 to 100 |
| WAILORD | Defense 45 to 50; Sp. Atk 90 to 100; Sp. Def 45 to 50 |
| DELCATTY | HP 70 to 75; Attack 65 to 70; Defense 65 to 70; Speed 70 to 95; Sp. Atk 55 to 75; Sp. Def 55 to 65 |
| KECLEON | HP 60 to 75; Sp. Atk 60 to 70 |
| NOSEPASS | HP 30 to 45; Sp. Atk 45 to 70; Sp. Def 90 to 105 |
| TORKOAL | Sp. Atk 85 to 95 |
| SABLEYE | HP 50 to 70; Defense 75 to 95; Speed 50 to 40; Sp. Def 65 to 95 |
| LUVDISC | HP 43 to 58; Defense 55 to 75; Speed 97 to 102; Sp. Atk 40 to 70; Sp. Def 65 to 75 |
| SHARPEDO | HP 70 to 80; Speed 95 to 105 |
| VIBRAVA | HP 50 to 60; Attack 70 to 80; Defense 50 to 60; Speed 70 to 80; Sp. Atk 50 to 60; Sp. Def 50 to 60 |
| FLYGON | Sp. Atk 80 to 90 |
| MAKUHITA | HP 72 to 82; Defense 30 to 40; Sp. Def 30 to 40 |
| CAMERUPT | HP 70 to 90; Attack 100 to 105; Speed 40 to 30; Sp. Atk 105 to 110 |
| CACNEA | Defense 40 to 50; Speed 35 to 25 |
| CACTURNE | HP 70 to 85; Defense 60 to 70 |
| SNORUNT | HP 50 to 60; Attack 50 to 60; Defense 50 to 60; Speed 50 to 60; Sp. Atk 50 to 60; Sp. Def 50 to 60 |
| GLALIE | HP 80 to 85; Attack 80 to 85; Defense 80 to 85; Speed 80 to 85; Sp. Atk 80 to 85; Sp. Def 80 to 85 |
| LUNATONE | HP 70 to 90; Attack 55 to 65 |
| SOLROCK | Speed 70 to 90; Sp. Atk 55 to 65 |
| SPOINK | Defense 35 to 40; Speed 60 to 65 |
| GRUMPIG | HP 80 to 90; Attack 45 to 35; Defense 65 to 70; Speed 80 to 85 |
| PLUSLE | Attack 50 to 70; Speed 95 to 105; Sp. Atk 85 to 95; Sp. Def 75 to 65 |
| MINUN | HP 60 to 70; Defense 50 to 80; Speed 95 to 85; Sp. Atk 75 to 65; Sp. Def 85 to 95 |
| MAWILE | HP 50 to 70; Attack 85 to 105; Defense 85 to 105 |
| DUSCLOPS | HP 40 to 60 |
| ROSELIA | HP 50 to 55; Attack 60 to 65; Defense 45 to 50; Speed 65 to 75; Sp. Atk 100 to 115; Sp. Def 80 to 95 |
| GULPIN | HP 70 to 85 |
| SWALOT | HP 100 to 115 |
| TROPIUS | HP 99 to 120; Attack 68 to 65; Sp. Atk 72 to 85 |
| LOUDRED | Attack 71 to 76 |
| EXPLOUD | HP 104 to 114; Attack 91 to 101; Defense 63 to 73; Sp. Def 63 to 73 |
| ABSOL | Speed 75 to 95 |
| BANETTE | HP 64 to 74; Speed 65 to 75 |
| RELICANTH | Attack 90 to 110 |
| LAIRON | HP 60 to 70; Speed 40 to 30 |
| AGGRON | HP 70 to 90; Speed 50 to 30 |
| CASTFORM | HP 70 to 75; Defense 70 to 75; Speed 70 to 90; Sp. Atk 70 to 85; Sp. Def 70 to 75 |
| VOLBEAT | HP 65 to 70; Attack 73 to 88; Sp. Atk 47 to 87; Sp. Def 75 to 65 |
| ILLUMISE | HP 65 to 80; Defense 55 to 75; Sp. Def 75 to 90 |
| KIRLIA | Sp. Atk 65 to 75; Sp. Def 55 to 65 |
| CHIMECHO | HP 65 to 75; Defense 70 to 80; Sp. Def 80 to 90 |

Left as they are although Legacy changes them, because the split already helps them or their change only made up for its absence: Entei, Flareon, Sneasel, Crawdaunt, Meditite, Medicham, Marill, Azumarill.

## Part 4. Abilities

- Second ability HUSTLE for Meowth, Persian and Seviper. Wailord WATER VEIL / RAIN DISH. Camerupt FLAME BODY. Glalie LEVITATE / INTIMIDATE. Tropius THICK FAT / CHLOROPHYLL.
- ILLUMINATE: accuracy cannot be lowered (as KEEN EYE). MAGMA ARMOR: also takes a quarter of the damage from Water moves. STENCH: a damaging move flinches one time in ten (the lead's choice; Legacy raises evasion, which only makes fights longer).
- Ability descriptions say so.

## Part 5. Evolutions

Ralts 16, Spinarak 21, Pineco 25, Slugma 27, Goldeen 28, Aron 28, Trapinch 32, Meditite 33, Snorunt 36, Vibrava 42. Tyrogue also becomes Hitmontop when a BLACK BELT is used on it like a stone; its three level-20 evolutions stay.

## Part 6. Small extras

- PICKUP: Legacy's ten-step table by level, no item that is unique in our game.
- FIGY, WIKI, MAGO, AGUAV and IAPAPA heal a quarter of HP.
- A parent holding an EVERSTONE always passes on its nature.
- HIDDEN POWER shows its real type on the summary screen.
- Johto wild Pokémon, added to Crystal's tables as uncommon finds: Houndour (night) and Slugma in Burned Tower 1F, Magmar and Misdreavus (night) in its basement, Scyther and Murkrow (night) in National Park, Larvitar in Dark Cave's Violet side, Mareep on Routes 31 and 32, Gligar on Route 42, Skarmory and Girafarig on Route 43, Cubone and Rhyhorn in Mt. Mortar, Vulpix on Route 37, Ponyta on Route 39, Electabuzz on Route 44. Evolved and levelled by the importer's own rules.

## Part 7. Boss teams

After parts 1-6 are merged, because teams are checked against the learnsets. The draft Johto teams are in legacy_study.md, part 1.
