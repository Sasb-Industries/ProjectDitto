# Unfinished steps

Written 2026-12-22, when the running work was closed out early. Each part is one agent's brief in short. Base every branch on `kanto-first-visit`.

## Fairy, steps 2 to 5 (step 1, the type and Gen 6's chart, is done)

2. The five moves: Moonblast, Dazzling Gleam, Play Rough, Fairy Wind, Draining Kiss, with Gen 6 numbers, animations put together from Emerald's, names within 12 letters, and every table indexed by move id grown with them. Until then no Fairy-type move does damage.
3. Every Pokémon that gained the type learns some of them by level; two of the five become TM62 and TM63, each sold in one shop. The TM pocket grows by two slots (SaveBlock1, test helper offsets).
4. Boss moves now on the weak attack stat since the physical/special split. Apply each only where power times the right stat is better and the leader's theme holds; leave Hoenn's early trainers alone; then look at Red's team and at Dragon and Dark users against Fairy.

   | Who | Change |
   |---|---|
   | Misty | Seaking: Water Pulse to Waterfall |
   | Surge | Ampharos: Thunder Punch to Thunderbolt; Electrode: Selfdestruct to Thunderbolt |
   | Koga | Muk: Thunderbolt to ThunderPunch; Ariados: Sludge Bomb to Body Slam; Crobat: Air Cutter to Wing Attack |
   | Blaine | Rapidash: Flamethrower to Flame Wheel |
   | Kanto Elite Four | Piloswine: Blizzard to Body Slam; Gyarados: Hyper Beam to Waterfall; Aerodactyl: Hyper Beam to Strength; Crobat, Arbok: Sludge Bomb to Poison Fang; Banette: Thunderbolt to Body Slam |
   | Kanto rival | Exeggutor: Egg Bomb to Psychic |
   | Rocket admins | Muk: Sludge Bomb to Body Slam |
   | Morty, Pryce | Gengar: Shadow Punch to Shadow Ball; Piloswine: Blizzard to Earthquake |
   | Clair | Dragonite: one of Surf, Thunderbolt, Ice Beam to Dragon Claw |
   | SILVER | Magneton: Spark to Thunderbolt; Feraligatr: Hydro Pump to Waterfall; Typhlosion: Flame Wheel to Fire Blast |
   | Johto executives | Arbok: Spit Up to Body Slam |
   | Tate and Liza | Solrock: SolarBeam to Rock Slide |
   | Hoenn Elite Four | Crawdaunt: Surf to Waterfall; Absol: Razor Wind to Body Slam; Banette: Shadow Ball to Body Slam |
   | Steven | Aggron: Thunder to Iron Tail; Armaldo: Water Pulse to Rock Slide |

5. Light Ball doubles both attack stats for Pikachu, as in Gen 4 (Volt Tackle is physical now).
6. Tests `kfry_*`: Steel hit by Ghost and Dark, Dragon against Fairy, each new move. Look at the Fairy icon on the summary screen, in the Pokédex search and in the TM case.

## Latios and Latias (piece 6 of `story-small`)

The decision is in design.md. What is known: "Hoenn return begun" is `FLAG_DITTO_RETURNED_TO_HOENN`, set in `Route135_OnTransition`. The TV scene is inside `PlayersHouse_1F_EventScript_GetSSTicketAndSeeLatiTV`, together with Dad giving the S.S. Ticket: split it so the ticket still comes after the League and the news does not repeat. `hall_of_fame.inc` sets the house state that triggers it. The roamer's level is `DITTO_ROAMER_LEVEL` in `src/roamer.c` (90 now, Sasha wants 80).

## Pokédex

Show each move's category (physical, special, status) on the MOVES page: there is room right of the type icon in `DrawMoveRow` (`src/pokedex_data.c`); the data is `gBattleMoves[].category`.

## Johto's Battle Tower

Not started. The rows in design.md and route.md are the specification.

## The Fast Ship (done, branch `fast-ship`)

S.S. AQUA sails once the Hoenn league is beaten (`FLAG_SYS_GAME_CLEAR`): Olivine Mondays and Fridays, Vermilion Wednesdays and Sundays, the first voyage from Olivine on any day. Vermilion's side is the pier's ferry sailor (FireRed's harbour, the S.S. Anne gone), who offers it before the Seagallop on its sailing days only; a sailor strolling the harbour gives the days. The grandfather stays aboard until the METAL COAT is handed over. No S.S. Ticket. Johto flags 590-596, var 86; `HEAL_LOCATION_DITTO_FAST_SHIP`; tests `kship_*`; all three reach checkers know it.

## Link cable

- Real hardware has never been tried: steps for Sasha in [link_test.md](link_test.md).
- After a cable pull only the second console shows the error; the first waits until switched off. Pulling during the trade's save, multi battles and most Centers' counters are untested.
- The lines of the closed counters have not been seen on screen.

## Incubator

The Day-Care's, the Odd Egg, Lavaridge's and Five Island's eggs with a full party have not been played.
