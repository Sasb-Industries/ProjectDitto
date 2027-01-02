# Project Ditto — story and route outline

Agreed 2026-12-19 between Sasha and Claude. Sasha's answers are decisions unless marked "for the group". [design.md](design.md) stays the index of what is decided and what is open; this file holds the detail of the route. Ideas that are liked but not committed are in [ideas.md](ideas.md).

Nothing here is built yet unless the status section of design.md says so.

## The route

One authored route, starting in Littleroot Town. The regions nest: each return trip closes a region.

| Leg | Content | New field moves | Levels (starting estimate) |
|---|---|---|---|
| 1. Hoenn | Badges 1–5, through Norman | Cut, Rock Smash, Surf | 5–30 |
| 2. Kanto | Badges 1–7, through Cinnabar (Sevii Islands 1–3 optional) | Flash, Fly, Strength, Waterfall | 30–55 |
| 3. Johto | All 8 badges, ending at Blackthorn | Headbutt, Whirlpool, Rock Climb | 55–72 |
| 4. Kanto return | Viridian Gym, Victory Road, Indigo Plateau (Sevii Islands 4–7 optional) | Dig | 72–82 |
| 5. Hoenn return | Badges 6–8, the weather crisis, the Hoenn league | Dive | 82–90 |

- All 24 gyms stay.
- Two leagues. Indigo is fought once, for Kanto and Johto together, with FireRed's line-up (Lorelei, Bruno, Agatha, Lance) and Kanto's rival as champion. Hoenn's league is the finale. There is no Johto league for now.
- After the credits: Red on Mt. Silver at level 100. The Battle Frontier stays.
- The level figures are an estimate checked only by rough arithmetic with the Gen 3 experience formula. Tune them by playing.

## World layout and links

The regions do not have to sit in a straight line.

| Link | What it is | Gate | Stays open? |
|---|---|---|---|
| Hoenn ↔ Kanto | A new sea route west of Dewford into a sea-cave dungeon with its own Pokémon, coming out on the water south of Pallet Town (Route 21) | Surf and Norman's badge | Yes |
| Kanto ↔ Johto | The original join: Route 22, Routes 26–27 and Tohjo Falls, unchanged, to New Bark Town | Waterfall (HM07 and Kanto's seventh badge), in both directions | Yes |
| Railway | A loop: Goldenrod, Saffron, Mauville | Opens when the player walks back into Hoenn on leg 5, after the Indigo league | Yes |

- Nobody guards the way into Johto, and Crystal's one-way ledge on Route 27 is closed (2027-01-02): without Waterfall, Tohjo Falls is a dead end from either side, and the way back is always open. An attendant in the League gate says where the road ends.
- Links are real, walkable routes. Each should feel different from the others. No boat or cutscene travel between regions.
- Whether a link stays open is decided link by link. Nothing is removed from Tohjo Falls.
- The railway must never shorten the story. Fly still works only within a region.
- Boats are acceptable for off-map islands for now, but each island should get its own way of being found.

### The sea crossing's Pokémon and trainers (Sasha, 2026-12-26)

The Pokémon turn from Hoenn's to Kanto's on the way west. Tables: `src/data/wild_encounters.json` (`gRoute135`, `gTidalHollow_*`, `gRoute21_TidalIsle`).

| Map | Levels | Walking | Surfing |
|---|---|---|---|
| Route 135 | 22–25 | none | Tentacool 60, Wingull 35, Pelipper 5 |
| Tidal Hollow East | 23–25 | Zubat 40, Krabby 30, Geodude 10, Golbat 10, Slowpoke 10 | Tentacool 60, Chinchou 30, Krabby 5, Staryu 5 |
| Tidal Hollow Hall | 24–26 | Golbat 30, Krabby 30, Zubat 20, Slowpoke 10, Seel 10 | Tentacool 60, Chinchou 30, Seel 5, Clamperl 4, Relicanth 1 |
| Tidal Hollow West | 25–27 | Krabby 40, Golbat 20, Slowpoke 20, Seel 20 | Tentacool 60, Seel 30, Chinchou 9, Shellder 1 |
| Tidal Isle | 25–28 | none | Tentacool, as Route 21 |

Fishing in the cave: OLD ROD Magikarp 70, Krabby 30; GOOD ROD Krabby 60, Horsea 20, Shellder 20; SUPER ROD Shellder 40, Horsea 40, Chinchou 15, Staryu 4, Clamperl 1. Route 135 has Route 106's fish, the isle Route 21's.

Two trainers stand where the way through passes. Sasha's rule: three or four Pokémon each, none of which the player can have met before (`python3 tools/ditto/check_crossing_trainers.py` checks it).

| Trainer | Where | Team |
|---|---|---|
| SAILOR BOWEN, off a Johto ship | Tidal Hollow Hall | Qwilfish 25, Mantine 26, Quagsire 26, Octillery 27 |
| POKéMANIAC LEIF, from Kanto | Tidal Hollow West | Cubone 26, Lickitung 26, Haunter 27, Scyther 28 |

### Eastern Hoenn is shut during legs 1–4

A storm blocker goes on the path from Route 118 north into Route 119: tiles (57,0), (58,0) and (59,0) of Route 118. A reachability search over the map data (not a playthrough) found that this one blocker seals all of eastern Hoenn against a player with Surf, Cut, Rock Smash and both bikes. Route 123 can only be travelled westward, and the sea currents east of Slateport only push west. Confirm in mGBA when it is built.

On leg 5 the same spot is Dig's story gate: the storms left the path buried. The Team Aqua scene at the Weather Institute then plays as in Emerald.

### Gates inside Kanto

- **The southern sea.** The player arrives at Route 21 already able to Surf, and FireRed has nothing stopping a surfer going south to Cinnabar, Seafoam and Fuchsia. A Team Rocket blockade closes the channel on Route 21 south of Pallet Town until Giovanni is beaten at Silph Co., which is when FireRed expects the player to head for Cinnabar. Decided 2026-12-19. Route 19 below Fuchsia needs the same check from the other side.
- Every other Kanto roadblock is FireRed's own (Snorlax, the Saffron guards, the Cerulean officer and so on), restored with the region's content.

## Field moves

The HM rules in design.md apply to all of these.

| Move | Where obtained | Story gate |
|---|---|---|
| Cut, Rock Smash, Surf | Hoenn, as in Emerald | Rock Smash: Route 111 north of Mauville. Surf: the Hoenn–Kanto link |
| Flash | Kanto | Rock Tunnel |
| Fly | Kanto, FireRed's spot; Vermilion badge | — |
| Strength | Kanto, Fuchsia: the Warden, for his Gold Teeth, which are the Secret House's prize; Koga's badge | Not a gate on the first visit |
| Waterfall | Bill, outside Cinnabar Gym after Blaine; he hands it over at Cinnabar's Pokémon Center to anyone who has the badge without it | Tohjo Falls |
| Headbutt | Johto | Not a gate |
| Whirlpool (HM09) | Johto | Whirl Islands |
| Rock Climb (HM10, new) | Dragon's Den, with the eighth Johto badge | A cliff path into Victory Road |
| Dig (HM11, new as an HM) | Diglett's Cave, on the Kanto return | The buried path into eastern Hoenn |
| Dive | Hoenn return, Mossdeep | As in Emerald |
| Secret Power (HM12, TM43 in Emerald) | Hoenn, Route 111, as in Emerald; Brawly's badge | Never: it opens secret bases |
| Moonlight (not an HM) | Natural learners, plus a tutor at Mt. Moon | Never a story gate (confirmed 2026-12-22) |

- Flash and Strength leave early Hoenn. A reachability search found that nothing on the path to Norman needs Flash, Strength or Cut; only the two regrowing rocks on Route 111 at (18,101) and (19,100) need Rock Smash. The Rusturf Tunnel scene, which hands over Strength in Emerald, needs a different reward.
- Rock Climb scales marked cliff faces. It is a Gen 4 move and the second named exception to the Gen 1–3 rule, after the Fairy type.
- Dig works on linked pairs of soft-ground patches: dig at one, surface at its partner. It also leads to a modest number of hidden underground areas, some housing legendaries, like Dive on land. Dig stops being a TM and keeps its Escape Rope use.
- Moonlight works like Headbutt: a party Pokémon that knows it uses it at marked spots, at night only.
- New HMs are story gates, and maps are changed so each move matters where it is received.
- Every gate tells the player what it needs, in the classic style ("this cliff looks climbable by a Pokémon").

## The through-line

One thread on top of the three regional plots. Each plot keeps its original beats so returning players recognise it; a good story comes first. This is the working outline, and the group is welcome to add to it.

1. **Leaving Hoenn.** The player's family moved to Littleroot from Johto, as in the originals. After Norman is beaten, storms shut the way to eastern Hoenn. Stolen Devon research has been traced to a buyer in Kanto, and Norman sends the player to Professor Oak.
2. **Kanto.** The Team Rocket plot runs as in FireRed. Giovanni is beaten at Silph Co. and vanishes; Viridian Gym stays locked. Bill, outside Cinnabar Gym after Blaine, passes on what Celio's machine picked up: Rocket is funding both Aqua and Magma and regrouping in Johto. Sevii 1–3, where he then invites the player, is a holiday they may skip or take at any later time.
3. **Johto.** A homecoming. The Rocket revival plays out as in the originals, but Giovanni answers the radio call and the player faces him.
4. **Kanto return.** Giovanni's last stand at Viridian Gym, then Indigo.
5. **Hoenn return.** Aqua and Magma, equipped by Rocket, wake Groudon and Kyogre; the storms were the first sign. Emerald's finale follows.

## Starters

- The player picks one of each professor's trio on first arriving in that region. Kanto's is given at level 30 in its middle form (Ivysaur, Charmeleon or Wartortle), decided 2026-12-19.
- The rival's starter comes as an egg from that rival after the last battle with them.
- The remaining one comes from the professor when that region is closed.

## Legendaries and mythicals

Rule: where the original games had a real in-game way to earn one, keep it. Ticket-only ones get a new design.

| Pokémon | How | Leg |
|---|---|---|
| Zapdos | Power Plant, open from the Thunder Badge; level 50 | 2 |
| Moltres | Mt. Ember, as in FireRed | 2 or later (Sevii 1–3, optional) |
| Articuno | Seafoam Islands, on an ice ledge visible on the first visit and reached with Rock Climb | 4 |
| Mewtwo | Cerulean Cave, after Indigo and Celio's Ruby and Sapphire, as in FireRed (decided 2026-12-22) | 4 |
| Raikou, Entei | They flee the Burned Tower and do not roam. Raikou is then on Navel Rock's summit and Entei at its bottom, by the Sevii ferry after Indigo and Suicune, before the return to Hoenn (decided 2026-12-22) | 4 |
| Suicune | Crystal's chase, ending at the Tin Tower | 3 |
| Lugia | Whirl Islands with the Silver Wing | 3 |
| Ho-Oh | Tin Tower with the Rainbow Wing | 3 |
| Celebi | Kurt's GS Ball opens the Ilex Forest shrine once Rocket is beaten in Johto. Celebi shows one scene from the past, Giovanni leaving his son, and can then be caught | 3 |
| Regirock, Regice, Registeel | The braille puzzle | 5 |
| Groudon, Kyogre, Rayquaza | As in Emerald | 5 |
| Latios or Latias | The TV news on coming home; the player names a colour and that one roams Hoenn, level 80 (decided 2026-12-22) | 5, from its start |
| The other Lati | The caught one, used from a spot on Hoenn's coast, flies the player to Southern Island | 5, once the first is caught |
| Mew | Glimpsed once in each region, fleeing each time, including at the Vermilion truck. The trail ends at Mirage Island on Route 130, which is Faraway Island seen from afar; Moonlight at night makes it solid | 5 |
| Jirachi | Seven wishes: seven people across the three regions each have a small task. Then a peak above Meteor Falls, reached with Rock Climb, at night | 5 |
| Deoxys | Mossdeep's Space Center picks up a signal giving a position in the far Sevii sea. A maze of currents past the last island leads to Birth Island; FireRed's triangle puzzle stays | 5 |

- Both wings are handed out inside Johto.
- FireRed's roaming beast in Kanto is dropped.
- Jirachi must not be missable or obscure: a key item lists the seven wishes with a hint for each, a quest-giver introduces it early in Hoenn, and no wish expires.
- Navel Rock: Raikou and Entei (see the table).
- Mew depends on Moonlight (both confirmed 2026-12-22).

## Level cap

Pokémon above the level the player's badges allow sometimes disobey, as traded Pokémon do in the originals. The cap is generous: 10 to 13 levels above the next gym leader's strongest Pokémon in early Hoenn and 15 after that, so a player who trains to arrive well ahead rarely meets it, while one who grinds far past it does. Tune by playing.

## Build order

Skeleton first: make the whole route walkable from Littleroot to the credits, with every link, gate and new HM working and the regions otherwise empty. Then fill content region by region. This forces the save-space problem early. There is no tile converter: each region keeps its own tiles (decided 2026-12-21). Formerly planned to run alongside, because it touches different files.
