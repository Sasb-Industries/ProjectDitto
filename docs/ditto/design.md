# Project Ditto — design notes

Last updated 2026-12-19, with the route, links, field moves, leagues and legendaries decided by Sasha. The detail is in [route.md](route.md); ideas liked but not committed are in [ideas.md](ideas.md). The group should keep working through the "Open" list.

## What the game is

One Game Boy Advance game on the Emerald engine covering Hoenn, Kanto, the Sevii Islands and Johto. It is not "Emerald with extras": by 1.0 it has its own name and its own story. It is for the group, not for distribution.

1.0 means a game the group can pick up and play: playable from start to credits, all 386 obtainable, and no softlocks. It doesn't have to be perfect.

## Decided

| Area | Decision |
|---|---|
| Engine | `pret/pokeemerald`, built with the modern compiler (`make modern`). |
| Roster | The 386 Gen 1–3 Pokémon only. No later generations and no Megas for 1.0. |
| Later-gen moves | None, with one named exception: Rock Climb (Gen 4), added as HM10. Fairy moves are still open item 19. |
| Battle mechanics | Gen 3, plus the modern physical/special split (each move has its own category, as from Gen 4 on), which we add ourselves. Confirmed (decided 2026-12-21): this covers Emerald Legacy's physical Dark and special Ghost; its other extras (weak abilities, berries) were first left out, then taken on 2026-12-22: see the row "Emerald and Crystal Legacy". |
| Story shape | One authored route starting in Littleroot. A choice of starting town is a post-1.0 idea (ideas.md). |
| Region order | Nested: Hoenn badges 1–5 → Kanto badges 1–7 and Sevii 1–3 → all of Johto, ending at Blackthorn → back through Kanto for Viridian Gym, Indigo and Sevii 4–7 → back to Hoenn for badges 6–8 and the league. Details in route.md. Reconfirmed 2026-12-19 over Hoenn → Johto → Kanto: Kanto must come before Johto for the Rocket through-line. |
| Region links | Real, walkable routes, each different, each gated; no boat or cutscene travel between regions. Hoenn–Kanto: a new sea route west of Dewford into a sea-cave dungeon, out south of Pallet Town, gated by Surf. Kanto–Johto: Tohjo Falls unchanged, gated by Waterfall. Both stay open once passed. The regions need not sit in a line. |
| Railway | A loop through Goldenrod, Saffron and Mauville. It opens when the player walks back into Hoenn after beating the Indigo league (decided 2026-12-19: walking back with the eighth Johto badge alone is not enough), and must never shorten the story. |
| Eastern Hoenn | Shut by storms at the Route 118 → Route 119 path until the Hoenn return, where Dig reopens it. |
| Gyms and leagues | All 24 gyms. Two leagues: Indigo, fought once for Kanto and Johto with FireRed's line-up and Kanto's rival as champion; and Hoenn's, the finale. No Johto league for now. Red on Mt. Silver is the post-credits superboss. |
| Finale | Hoenn's last gym is the last gym of the game. The Hoenn Elite Four is the final, hardest challenge, with the rival as part of it. |
| Level curve and badges | One planned level curve across the whole route (starting estimate in route.md). Badges matter all game long: Pokémon above the level the player's badges allow sometimes disobey. The cap is generous: 10 to 13 levels above the next leader's strongest in early Hoenn, 15 after that. |
| Field moves | No HM slaves. If the player has the HM in the bag and the badge it needs, and a party Pokémon can learn the move, they can use it in the field (for example, Scyther cuts the tree, and it is Scyther the player sees doing it). HMs can still be taught as ordinary moves. |
| Field move spread | Each leg of the route hands out something new: Cut, Rock Smash, Surf (Hoenn); Flash, Fly, Strength, Waterfall (Kanto); Headbutt, Whirlpool, Rock Climb (Johto); Dig (Kanto return); Dive (Hoenn return). Rock Climb is HM10 and Dig becomes HM11. New HMs are story gates, and every gate tells the player what it needs. |
| Moonlight | A non-HM field move that reveals secrets at marked spots at night. (confirmed 2026-12-22) |
| Through-line | One thread over the three regional plots, which keep their original beats: Team Rocket is behind both Aqua and Magma, and Giovanni's role grows. Working outline in route.md; the group can add to it. |
| Starters | Pick one from each professor on arrival; the rival's comes as an egg after the last battle with them; the third comes from the professor when the region is closed. |
| Legendaries and mythicals | Keep each original in-game method where one existed. Ticket-only ones (Mew, Jirachi, Deoxys, the second Lati) get new designs. Full table in route.md. |
| Faithfulness | Kanto's and Johto's original roadblocks, events and puzzles (Snorlax, Sudowoodo, the Ilex Forest Farfetch'd, gym puzzles and the rest) all go back in with each region's content. Leave one out only if it conflicts with the new story. |
| Build order | Skeleton first: the whole route walkable start to credits with links, gates and new HMs working, then content region by region. |
| Day/night | Throughout the game, in every region. Some Pokémon appear only at certain times in certain areas. Going to bed anywhere (home, hotels) moves the game on to the next day at 8:00 in the morning (decided 2026-12-21). |
| Johto systems | Everything Johto-specific comes along: headbutt trees, Apricorns and Kurt's balls, and the rest. |
| TMs | Single-use, as in Gen 3, but every TM can be bought again and again. Each TM is sold in exactly one shop, spread over the regions, so the player has to travel for it (decided 2026-12-21). Dig stops being a TM when it becomes HM11. |
| Every move stays | No move that a player could get in Crystal, FireRed, LeafGreen or Emerald goes missing. Nightmare becomes a TM again; other moves in the same position are to be listed, and Sasha decides how each is obtained (decided 2026-12-21). |
| Move relearner and tutors | Yes. |
| Exp. Share | As in Gen 3: a held item that shares with one Pokémon. |
| Shiny rate | 1/4096 (Gen 3 is 1/8192). |
| Trade evolutions | Use Emerald Legacy's replacements: Kadabra and Haunter evolve at level 42, Graveler and Machoke at 38; Slowking, Steelix, Politoed, Kingdra, Scizor, Porygon2 and Gorebyss evolve by using their trade item like a stone. Any trade evolution not listed (such as Huntail) follows the same item-as-stone pattern; check against Legacy's full docs. |
| Pokédex | One National Pokédex of all 386, from Oak's upgrade after the parcel; until then it lists Hoenn's Pokémon (Sasha, 2026-12-25). No other regional dexes. |
| PC boxes | 16 (Emerald has 14). Needs one more 4 KB save block per save copy; how to free it is open item 18. |
| Egg incubator | An incubator upstairs in Pokémon Centers holds eggs and hatches them, so eggs don't take party slots. |
| Quality of life | Fast saving, fast text and battle text; run indoors; offer another Repel when one runs out; show the move name when a TM or HM is received; use healing items repeatedly from the bag; bigger bag with sorting, overflow to the PC; HM moves can be forgotten freely; switch Mach/Acro Bike with one button; summary screen shows IVs and EVs and colours stats by nature; Kurt makes balls instantly. |
| Cleared obstacles | Smashed rocks and cut trees stay gone. |
| Renewable resources | Berry trees don't die out; berries, evolution stones, shards and other evolution items can be bought or farmed again and again. |
| Bug fixes | Turn on pokeemerald's built-in `BUGFIX` switch (`include/config.h`). |
| Trainer AI | Smarter: fix Gen 3's AI bugs (Protect and recovery spam and others) and improve switching, as Emerald Legacy does. |
| Gym rematches | None in 1.0. |
| Save space | Mystery Gift, Wonder Cards/News, Mystery Events and the e-Reader are cut, with their save data (decided 2026-12-19), to make room for the new regions' flags. Each mythical gets an in-game route instead. |
| Fairy type | In. Which Fairy moves to add, and the rest of the Gen 6 type changes, are open items 19 and 20. |
| Version exclusives | None. Every Pokémon from every version is available in this game. Kanto's encounter tables merge FireRed and LeafGreen. |
| Rivals | Each region's rival stays in their own region. |
| Fly | Works only within the region you are in. |
| Johto music | Port Gold/Silver's music. |
| Difficulty | One difficulty for everyone. No difficulty modes. |
| Day/night colours | Johto uses Crystal's own morning, day and night palettes. Hoenn and Kanto get a computed morning and night tint outdoors until someone paints night palettes. Periods follow Crystal: morning 4:00–9:59, day 10:00–17:59, night 18:00–3:59. |
| Whirlpool and Headbutt | HM09 Whirlpool is added and follows the HM rules. Headbutt works on headbutt trees if a party Pokémon knows it, using Crystal's headbutt encounter tables. |
| Johto map names | Every Johto place shows its own name on entry, from a separate name table. Met locations are grouped by town or route, because only 39 map-section slots are free. |
| Johto music, for now | Gold/Silver's songs converted automatically in their original Game Boy sound. GBA-style arrangements can replace them song by song. |
| Weather and battle tweaks | In, following Emerald Legacy (e.g. hail and sandstorm boosts). Weather is added to the other regions where it fits. |
| Levels | Fixed per area, set along the story route. Early areas stay easy when revisited; late areas are hard if reached early, which acts as a soft wall. No runtime scaling. |
| Plots | Keep each region's storyline. Change them only where needed for one region to lead into the next, and keep those changes small, but a game that flows well comes first. |
| Sevii Islands | Never forced (Sasha, 2027-01-02): as in FireRed, the game can be finished without them. In 1.0, all seven, working as in FireRed: islands 1–3 after Cinnabar, 4–7 after Indigo. Extra Pokémon can be hidden there. |
| Art | Hoenn is in Emerald's tiles; Kanto, Sevii **and Johto** in FireRed's (Sasha, 2027-01-02, after playing Johto: Crystal's tiles do not work beside the rest). Johto's maps stay faithful: same size, paths and collisions ([johto_pass.md](johto_pass.md)). Before that (decided 2026-12-21; after seeing trial pictures Sasha keeps Johto as it is for now and decides after playing it; a later conversion changes only pictures, never the maps); this replaces the earlier plan of everything in Emerald's tiles. Sasha will judge Johto's look again after playing it. |
| Kanto and Sevii maps | Ported 1:1 from `pret/pokefirered`. They keep FireRed's tilesets. The player character keeps the Emerald look. |
| Johto maps | Converted 1:1 from `pret/pokecrystal` by `tools/ditto/import_crystal.py`, then drawn in FireRed's tiles (2027-01-02). |
| Completeness | All 386 obtainable in one solo playthrough. Trade evolutions become item or level evolutions. All nine starters, both fossils of each pair and the event-only mythicals are obtainable in-game. |
| Old Emerald features | Battle Frontier, contests and the rest stay for now. The one cut (2026-12-19): Mystery Gift and e-Reader storage, removed to free save space for the new regions' flags. Every mythical has an in-game route instead. |
| Kanto trainers and wild Pokémon | FireRed's, re-levelled to the route (first visit about 30–55). Route trainers keep FireRed's species, evolved to suit their level. Gym leaders and Rocket bosses keep their signature Pokémon but get fuller teams of their type from Gen 1–3, with real movesets. Wild tables merge FireRed and LeafGreen; extra Gen 2–3 placement is a later pass. Encounter rates are FireRed's scaled ×1.8, so a step has the same chance as in FireRed (the two engines roll differently); confirmed 2026-12-19. |
| Route 27's one-way ledge | Closed (Sasha, 2027-01-02). It let a player coming from Kanto hop past Tohjo Falls; now Waterfall is needed both ways. |
| Kanto starter | Given at level 30 in its middle form (Ivysaur, Charmeleon or Wartortle), decided 2026-12-19. The rival's starter is in its middle form from the lab fight on, as his teams already had it. |
| Kanto battle music | FireRed's own songs (`MUS_RG_*`) for Kanto's battles: rival, Team Rocket and Giovanni, gym leaders, trainers, and wild battles on Kanto maps. Decided 2026-12-19. |
| Kanto hand-built teams | The teams in `tools/ditto/kanto_trainer_teams.py` are accepted for now (2026-12-19); tune by playing. |
| Kanto's story order | Close the main gaps (decided 2026-12-20). The player arrives with Cut and Surf, which opened most of Kanto right after Oak's parcel. The main bypasses (Diglett's Cave from Route 2, Route 6's pond to the Underground Path, the Route 9/10 and Route 8 cut trees, surfing round Route 12's Snorlax) get FireRed-style blockers so the order stays close to FireRed's. The blockers added on 2026-12-20 (table in kanto_gates.md) are accepted for now, to be tuned by playing. Vermilion Gym also waits for the S.S. Anne: someone stands by its tree until the captain has been helped (decided 2026-12-20). The Flash aide's house on Route 2 and the Super Rod house on Route 12 stay reachable early (decided 2026-12-20). |
| The player's home in Pallet | Yes (decided 2026-12-20): FireRed's house in Pallet is the player's Kanto home, with someone standing in for Mom, and blacking out in Kanto before any Kanto Pokémon Center wakes the player there, as in FireRed. The adult there is a relative: an aunt who lives in Pallet, looks after the house, welcomes the Hoenn trainer and offers a rest (decided 2026-12-20). Her lines are new, short, and Sasha reviews them. |
| Seafoam's boulder puzzle | Built on the first visit, faithful to FireRed (decided 2026-12-20). Articuno stays on the Rock Climb return visit as route.md says. |
| Seafoam's B3F current | A departure from FireRed (decided 2026-12-20): surfing onto the fast current on B3F carries the player down to B4F, where a fall from above lands, instead of into FireRed's inescapable pocket. |
| Strength at Seafoam | Left as is (decided 2026-12-20): the sea opens after Silph Co. while Strength needs Koga's badge, so a player who skips Koga can cross Seafoam but not push its boulders yet. |
| Johto's opening | Elm's errand stays (decided 2026-12-20): Elm greets the player as a returning trainer and sends them to Mr. Pokémon about a strange egg, keeping Crystal's first hour, the rival's theft and the Togepi egg. |
| Johto starter | Given at level 40 in its middle form (Bayleef, Quilava or Croconaw), decided 2026-12-20. |
| Johto rival's name | Fixed: Silver (decided 2026-12-20). No naming screen, no save space. |
| The old house in New Bark | A relative looks after it and offers a rest, the same idea as the aunt in Pallet (decided 2026-12-20). She is the player's grandmother, GRANDMA (decided 2026-12-21); her lines are new. |
| Johto's story order | Sudowoodo stays the hard gate to Ecruteak and the east, and the small gaps are closed too (decided 2026-12-20): the Ilex Forest Farfetch'd quest and Route 30's scene are made unavoidable with Crystal-style blockers, so the first three gyms run in Crystal's order. |
| Johto HM givers | Same rule as Kanto (decided 2026-12-20): where a Johto NPC gives an HM the player already has, they give a held item or TM of similar worth, listed for Sasha's review. |
| Johto gym TMs and key items | Add them all (decided 2026-12-20): new TMs for the Johto gym moves Emerald lacks and new key items for Crystal's story items (SquirtBottle, Secret Potion, Clear Bell, Silver Wing, Rainbow Wing and the rest), after a check that there is room. |
| Raikou and Entei | They will not roam (decided 2026-12-20, replacing the same day's earlier answer that both roam as in Crystal). Sasha wants each placed somewhere on the map instead; where is not decided yet. Until then the Burned Tower scene plays and they flee, and no roaming is built (it would have cost 56 bytes of save space). |
| More story variables | 32 more for Johto, 96 in all (decided 2026-12-20). Costs 64 bytes of the main save block. |
| Silver Wing and Rainbow Wing | Staggered (decided 2026-12-20): Silver Wing from an NPC in Cianwood or Olivine after Jasmine's badge; Rainbow Wing after the eighth badge once all three beasts have been met. |
| Celebi and the GS Ball | The GS Ball turns up at Goldenrod's Pokémon Center once the Radio Tower is cleared; Kurt and the Ilex shrine follow (decided 2026-12-20). |
| Giovanni at the Radio Tower | He is the boss fight in the tower's top office and escapes afterwards; Viridian Gym stays locked until the Kanto return (decided 2026-12-20). |
| New story lines | Each area's agent drafts lines Crystal or FireRed lack from route.md's outline, short and marked for Sasha's review (decided 2026-12-20). |
| Pokégear, phone and radio | Dropped (decided 2026-12-20). No Pokégear; each call that matters becomes a meeting in person or is dropped; radio shows become text. Rematch teams stay out. |
| Timed events | Time of day and day of the week are both readable by scripts, so Crystal's timed events work, including morning, day and night wild Pokémon (decided 2026-12-20). |
| The clock | Set once at the start, then fixed to real time; it cannot be changed in the game (decided 2026-12-20; this closes open question 16). |
| Bug-Catching Contest | Ported, playable on any day, once a day, with Crystal's prizes (decided 2026-12-20). |
| Ruins of Alph puzzles | The four sliding-tile puzzles are built as in Crystal (decided 2026-12-20). |
| Eggs in Johto | All three: the Togepi egg, the Odd Egg, and a working Day-Care on Route 34 (decided 2026-12-20). |
| Johto Fly and town map | Built before Johto's story scripting starts (decided 2026-12-20); Kanto's at the same time if it is the same work. |
| Johto levels and boss teams | The drafts in `johto_levels.py` and `johto_trainer_teams.py` are accepted for now (2026-12-20); tune by playing. Leaders had Crystal's 2–4 Pokémon until 2026-12-22; now 4–5, see "Emerald and Crystal Legacy". |
| Friendship | Kept as Crystal has it (decided 2026-12-20): the mechanic stays, and Johto's friendship gifts (Return and Frustration TMs) and rater are built. |
| Name Rater and Magikarp prize | Both built (decided 2026-12-20). |
| Game Corner slots | Working slot machines, reusing Emerald's, in Goldenrod and Kanto; card flip stays a placeholder (decided 2026-12-20). |
| Cianwood photo studio | Kept: the photo is taken and shown to the player on a framed picture screen (trainer beside the first party Pokémon), with no printing and nothing saved (decided 2026-12-20). |
| Goldenrod's Pokécom Center | The big Center and its office stay; the Mobile staff become ordinary people with plain lines (decided 2026-12-20). |
| Unown printer | Removed from the research center (decided 2026-12-20). |
| Department Store Game Boy people | Kept, with the joke reworded for a Game Boy Advance; lines drafted for Sasha's review (decided 2026-12-20). |
| Johto trades and gift Pokémon | Every gift Pokémon and the four in-game trades are built now (decided 2026-12-20). |
| Rocket base, postgame, Fast Ship | The Mahogany base's traps and cameras are ported. The postgame (Mt. Silver, Red, Battle Tower) gets its own plan after the Hoenn return. The Fast Ship stays shut for now; its fate is decided then (decided 2026-12-20). |
| Kanto rival's name | Chosen by the player, as in FireRed (decided 2026-12-19). Saved; defaults to BLUE. Text uses `{KANTO_RIVAL}`; the naming screen opens from Oak's lab on arrival in Kanto. |
| Map tooling | Porymap for humans, plus our own Python toolkit in `tools/ditto/` that AI agents drive. No custom map editor. Trainers, teams and dialogue are edited in Decomp Studio, a general editor for any pokeemerald or pokefirered project, in its own repository and with nothing about this game in it (Sasha, 2026-12-30). |
| Repo | Public. Started from a snapshot of pokeemerald without its history; we do not merge upstream updates. No ROM files committed. |
| Workflow | No enforced process. Hand coding, Claude Code and hand editing are all fine. |
| Former Ruby and Sapphire exclusives | Surskit, Lunatone, Meditite, Roselia and Zangoose live in ordinary wild spots in Hoenn. (decided 2026-12-21) |
| Raikou and Entei | On Navel Rock (2026-12-22, replacing Mt. Mortar and the Burned Tower's basement of 2026-12-21). Seeing them flee the Burned Tower counts as meeting them for the Rainbow Wing. |
| Lost Johto legendaries | Suicune, Ho-Oh, Lugia and Celebi come back after the Hoenn league if the player lost them. (decided 2026-12-21) |
| Unown | "!" and "?" are the reward for solving all four Ruins of Alph puzzles. Each Tanoby Ruins chamber has FireRed's own letters. (decided 2026-12-21) |
| Swarms | None. (decided 2026-12-21) |
| Draft levels | The Johto, Sevii and late Hoenn levels are accepted; tune by playing. (decided 2026-12-21) |
| Gift, prize and static levels | The area's level, rounded to a multiple of 5 (Dratini 65, Ho-Oh 75; Suicune, Lugia and Celebi 70, lowered from 75 on 2026-12-22 so they do not outclass the bosses around them). Zapdos is 50 (Sasha, 2026-12-29; it was 55). (decided 2026-12-21) |
| Radio Tower | Giovanni's team there is accepted. The Radio Tower and Underground trainers go up to 65–70. (decided 2026-12-21) |
| High-level Graveler, Machoke, Haunter, Kadabra | Appear evolved only if their pre-evolutions can be caught elsewhere at appropriate levels. (decided 2026-12-21) |
| Up-Grade and Deep Sea items | Celadon's department store sells the Up-Grade; wild Clamperl sometimes hold a Deep Sea Tooth or a Deep Sea Scale. (decided 2026-12-21) |
| Johto and Kanto replacement items | Accepted as built: Shell Bell, TM Rest and Quick Claw (Ecruteak area); Rare Candy, TM Rest and PP Max (Blackthorn area); Silk Scarf (DJ Mary); Soothe Bell (Daisy); Scope Lens, Black Belt and Net Balls (Olivine, Cianwood); Rare Candies, Spell Tag, Super Potions and Silk Scarf (Violet area); Focus Band (Goldenrod); White Flute for Sweet Scent. (decided 2026-12-21) |
| Bug-Catching Contest | 1,500 steps instead of 20 minutes; catches scored at Crystal's levels. (decided 2026-12-21) |
| SILVER in the Dragon's Den | From the eighth Johto badge, on his Crystal weekdays. (decided 2026-12-21) |
| New Bark house | The relative there is the player's grandmother. (decided 2026-12-21) |
| Celebi's scene | The drafted words are approved (decided 2026-12-21). |
| Kurt and the GS Ball | He still makes balls on the day he checks it. (decided 2026-12-21) |
| Way into Johto | No guard (Sasha, 2027-01-02, replacing the seven-badge guard of 2026-12-21). Tohjo Falls is the gate: a dead end without Waterfall, in both directions, as in Gold and Silver. |
| No "you need X" guards | Sasha does not like people who bar the way only to name a requirement; a gate should be the land itself. (2027-01-02) |
| Johto's words and items | Written for a player who has been through Hoenn and Kanto: no beginner's lessons, no items a level 50 team has no use for. (Sasha, 2027-01-02; [johto_pass.md](johto_pass.md)) |
| Hall of Fame | Only at the Hoenn League; Indigo has no recording or ribbons. (decided 2026-12-21) |
| Pokédex area screen | Hides a region until the player has been there. (decided 2026-12-21) |
| Late levels | Articuno 75, Mewtwo 85, Steven 95 after the credits, Deoxys 80. Routes 123 and 134 get late wild levels. Late Hoenn's draft levels and the 5% Deep Sea Scale are accepted. (decided 2026-12-21) |
| SILVER's egg, Birch's last starter | The egg is handed over in the Dragon's Den (Tuesdays, Thursdays); Birch's last starter is level 5. (decided 2026-12-21) |
| The second Mt. Moon fossil | Pewter's museum scientist gives it after Indigo. (decided 2026-12-21) |
| Moon and Sun Stones | Sold in Celadon's evolution shop, 2100 each. (decided 2026-12-21) |
| Levels: who they suit | A player raising six Pokémon; hard but fair. Sasha leaves the level tuning to the team. SILVER in Goldenrod Underground goes to 69, Brock and Misty 3 lower, the Kanto return and Indigo 4 lower, Hoenn's return starts 4 lower. The obedience limit is 15 above the next leader; it exists only to stop heavy grinding. (decided 2026-12-22) |
| Red | He is the last fight of the game: all six at level 100, with held items and stronger moves. (decided 2026-12-22) |
| After the credits | The Fast Ship sails between Olivine and Vermilion, and Johto's Battle Tower leads to Emerald's. (decided 2026-12-22) |
| The Hoenn rival's last battle | In Victory Road's last room, after Wally's second fight. (decided 2026-12-22) |
| Deoxys and the second Lati, if defeated | They return after winning the Hoenn League, as in Emerald. (decided 2026-12-22) |
| Latios and Latias | When the player comes home at the start of the Hoenn return, the TV news tells of a mysterious flying Pokémon (Emerald's own scene, which it plays after the League) and that one roams, level 80; people mention sightings. The other is on Southern Island once the first is caught, level 80. (decided 2026-12-22) |
| Mewtwo's cave | Opens as in FireRed: after the Indigo League and Celio's Ruby and Sapphire. Articuno no longer matters. (decided 2026-12-22) |
| 16 PC boxes | Use the two spare save areas. The recorded Battle Frontier fight goes, together with every question, menu and line that leads to it, so nothing hints it existed. (decided 2026-12-22) |
| Sleeping | A bed can be used from 18:00 (Sasha: 18:00 or 20:00; 18:00 is when night starts) and moves the game to 8:00 the next morning; not again until the next evening. (decided 2026-12-22) |
| SILVER in the Dragon's Den | He waits there every day from the eighth Johto badge until the player has taken the egg; afterwards he trains there on Tuesdays, Thursdays and Saturdays. (decided 2026-12-22) |
| Pokémon information | The party's summary screen shows full stats: IVs and EVs beside each stat. (decided 2026-12-22) |
| Advanced Pokédex | Looking up a Pokémon shows every move it can learn (by level, TM/HM, tutor, egg), its evolution chain with how each step happens, and where to find it, on extra screens as needed. (decided 2026-12-22) |
| TMs brought back | Curse, Zap Cannon, Sweet Scent and Detect become TMs, each with its one shop. (decided 2026-12-22) |
| Move tutors | A tutor who taught a move once now teaches it three times in all, so it stays rare; read as every one-time tutor in the game, not only Rollout, Swagger and Sleep Talk. (decided 2026-12-22) |
| Icicle Spear | Shellder and Cloyster learn it by level. (decided 2026-12-22) |
| Kanto's wild Pokémon | More kinds, by day and by night, on the first visit's routes: some only by day or only at night, others with different chances. Johto Pokémon may appear at night; Tauros, Scyther and Pinsir stay in the Safari Zone. Levels unchanged. Tables: [kanto_wild.md](kanto_wild.md) (Sasha, 2026-12-29). |
| Way to Zapdos | Open with the Thunder Badge, as soon as Route 9 is: the boats that closed Route 10's channel until the Soul Badge are gone, because they had no good reason to be there (Sasha, 2026-12-29). |
| Objects across a border | A tree or person just over a map border is seen before crossing it, at FireRed's nine places in Kanto and Sevii and for the people we placed beside those trees (Sasha, 2026-12-29). |
| Doors in Kanto and Johto | No opening animation; left as they are (Sasha, 2026-12-29). |
| TMs in shops | The details panel shows the move's name, power and accuracy instead of a description, in every shop (Sasha, 2026-12-29, asked for Celadon; the shops share one screen). |
| Strength and the Secret House | One quest: the Warden cannot be understood without his Gold Teeth; the Secret House's "fabulous prize" is those teeth; he gives Strength for them. A neighbour hints at it without naming the errand. 3 PP Ups lie where the teeth lay in FireRed (Sasha, 2026-12-30). |
| TMs sold in Lilycove | Most of its 20 move to Kanto and Johto shops, because Lilycove opens so late; still one shop per TM. (decided 2026-12-22) |
| Emerald and Crystal Legacy | Take everything the lead recommended: fuller boss teams with held items in Johto and late Hoenn, better weak moves, better level-up moves (question 80 too), stronger weak Pokémon, ten earlier evolutions, small extras. Left for after 1.0: Wally as the true rival, leader rematches with prizes, prize Pokémon. Credit TheSmithPlays, cRz-Shadows and team. Details in [legacy_study.md](legacy_study.md) and [legacy_build.md](legacy_build.md). (decided 2026-12-22) The lead's small choices, open to change: the BLACK BELT is also sold in Celadon's Department Store; an EVERSTONE always passes the nature on, whichever parent holds it; STENCH may make a foe flinch; TRIPLE KICK's three hits are 20, 40 and 60; Drake has a Dragonite, Morty only Ghosts and Whitney no Granbull, so their own words stay true. |
| Legacy's wild Pokémon | Take 26 spawn changes for Hoenn and Johto, among them Mawile and Meditite on the first Hoenn visit and less Rattata and Zubat in Johto. List in [legacy_spawns.md](legacy_spawns.md). (decided 2026-12-23) |
| Pokédex PLACES page | A fourth DATA page lists every wild place of a Pokémon by region, with its chance in the morning, by day and at night and its levels, in the look Sasha approved. It opens once the Pokémon is seen and shows places not yet visited. (decided 2026-12-23) |
| SILVER's rematches | In the Dragon's Den on his days (Tuesday, Thursday, Saturday), once a day, after the egg is taken. (decided 2026-12-22) |
| Writing | Left to the team: match the originals' tone and voice, make sense on its own, and read as if it had always been part of the games. Sasha need not approve each line. (decided 2026-12-22) |
| Egg incubator details | Six eggs, hatched by walking. (decided 2026-12-22) |
| Trainer Tower | Built as FireRed's timed challenge, if it fits. (decided 2026-12-22) |
| Evolving by friendship | No Pokémon evolves from friendship. This changes Golbat, Chansey, Eevee (Espeon and Umbreon), Pichu, Cleffa, Igglybuff, Togepi and Azurill; they evolve by level instead: Pichu, Cleffa, Igglybuff and Azurill at 15, Togepi at 20, Eevee at 30, Golbat at 36, Chansey at 40 (the lead's numbers, question 89, for Sasha to confirm). Friendship itself stays for Return, Frustration and the raters. (decided 2026-12-22) |
| Espeon and Umbreon | Whatever replaces friendship, they follow this game's clock: Espeon while it is morning or day (4:00-17:59), Umbreon at night (18:00-3:59). (decided 2026-12-22) |
| Pokédex, what it shows | Moves only once a Pokémon is caught; types and evolutions once seen. (decided 2026-12-22) |
| Incubator list | Eggs are numbered, with no hint of what is inside. (decided 2026-12-22) |
| Battles between players: levels | No level limit of any kind: the LV. 50 choice goes, every Pokémon fights at its own level. (decided 2026-12-22) |
| Trading between players: when | From the start of the game, eggs included. (decided 2026-12-22) |
| Battle Frontier's linked rooms | Stay closed in 1.0. (decided 2026-12-22) |
| SILVER on the day of the egg | He does not battle that day unless it is a Tuesday, Thursday or Saturday. (decided 2026-12-22) |
| Fairy moves | Moonblast, Dazzling Gleam, Play Rough, Fairy Wind and Draining Kiss, and nothing else from later games. Every Pokémon that gains the Fairy type gets a way to learn some of them, by level or otherwise; a couple become TMs. (decided 2026-12-22) |
| Gen 6 type changes | All, as in the later games: Clefairy, Jigglypuff, Togepi, Snubbull and Marill lines, Mr. Mime, Ralts line and Mawile become Fairy; Steel no longer resists Ghost and Dark. (decided 2026-12-22) |
| Everything in the game | A player never has to look outside the game for what they need, without being spoon-fed. The Pokédex also shows what is effective against what. (decided 2026-12-22) |
| Mew and Moonlight | As in route.md: Moonlight at night at the marked spot makes Mirage Island solid. (decided 2026-12-22) |
| Early level-up moves | From Emerald Legacy, for Pokémon met on the first Hoenn visit: every pick in [legacy_moves.md](legacy_moves.md). Ralts' line learns Magical Leaf at 14 and Psybeam at 20. (decided 2026-12-23) |
| The rest of the Legacy changes | Every level-up, TM, HM, tutor and egg move both games added; Legacy's early Hoenn teams at our levels; varied Johto teams; fairer trades; a berry shop; the move, egg and fishing changes; an egg-move teacher; contest and Trick House prizes; Battle Frontier teams. Rematch teams come later; Legacy's remaining stat changes stay out. Details in [legacy_audit.md](legacy_audit.md). (decided 2026-12-23) |
| Reordering moves | As in Emerald, nothing added: SELECT in the FIGHT menu, or A on the SUMMARY's BATTLE MOVES page. (checked 2026-12-23, test `kqol_move_order`) |
| Mew's stats | Mew is meant to be the clear best Pokémon in the game: HP 120, Attack 100, Defense 120, Sp. Atk 150, Sp. Def 120, Speed 120, total 730 (it was 100 in each; Mewtwo, Lugia, Ho-Oh and Rayquaza have 680). Do not raise another Pokémon's total to match. (decided 2026-12-23) |
| The split's losers | Left as they are: no new moves or stats for Muk, Arbok, Scizor and the others the physical/special split weakened. List in [split_winners.md](split_winners.md). (decided 2026-12-23) |
| Natures and IVs | Natures cannot be changed (decided 2026-12-22). IVs: any Pokémon can reach perfect IVs, by effort and working things out instead of lucky catches, and the first perfect one is possible before the League (Sasha, playtest notes 2026-12-25; replaces "cannot be changed"). How: see "IV training" below. |
| Two moves at one level | No Pokémon learns two moves at the same level; they are at least one level apart, apart from the moves it knows from level 1 (Sasha, 2026-12-25). `tools/ditto/spread_learnsets.py` keeps it so. |
| Pokémon Center nurse | Asks nothing: she takes the party and heals it at once, as in the Legacy hacks (Sasha, 2026-12-25). |
| Secret Power | HM12, by this game's HM rules: the HM in the bag, a badge, and a party Pokémon that could learn it, so a base is not tied to one Pokémon (Sasha, 2026-12-25). The lead's details: Brawly's badge, still given on Route 111; there is no TM43, and the one on Kanto's Route 25 is a PP Up. |
| Hoenn's first routes | More kinds of Pokémon, and tables for day and night: some commoner at night, Oddish and Zubat only at night there (Sasha, 2026-12-25; the lead's tables, first drafts). |
| Marts | Each sells what fits the levels and the story around it, not the original game's stock (Sasha, 2026-12-26). The lead's stock: Great Balls, Super Potions and Revives from Viridian to Cerulean, Hyper Potions from Vermilion, Ultra Balls and Full Heals from Lavender on and all over Johto, Max Potions from Olivine and in Fortree and Mossdeep. No plain Potions in Kanto or Johto. TMs and special items stay in their shops. Cherrygrove sells balls from the start. |
| Repels | A tenth of Emerald's price: REPEL 35, SUPER REPEL 50, MAX REPEL 70. New ULTRA REPEL: 100, lasts 500 steps, own icon by Claude (Sasha, 2027-01-01). The lead's choice: sold wherever MAX REPEL is. |
| Pewter Gym | Two more trainers than FireRed's one CAMPER, with three Pokémon each (Sasha, 2026-12-26). The lead's teams: PICNICKER TESS (Phanpy 28, Corsola 28, Omanyte 29), HIKER GRANT (Rhyhorn 28, Nosepass 29, Graveler 30). |
| Roxanne and Brawly | Easier (Sasha, 2026-12-25: very hard with a Torchic, and Brawly far too hard on arrival). The lead's drafts: Roxanne's Pokémon at 11, 11 and 14, Brawly's at 15, 15 and 17. |
| Level caps in early Hoenn | While working towards Roxanne 26, Brawly 30, Wattson 34, Flannery 39, Norman 42; from Brock (46) on, 15 above the next leader as before (Sasha, 2026-12-26). |
| Battles between players | In 1.0: two real Game Boy Advances (or SPs) with this game on cartridges, joined by the classic link cable. Both need the same version of this game; it does not link with the original games. All 386 stay obtainable without trading. (decided 2026-12-22) |
| Trading between players | In 1.0, over the same cable as battles, as an optional extra. (decided 2026-12-22) |
| Navel Rock | Raikou (summit) and Entei (bottom) are caught here, and only here, before the return to Hoenn (Sasha, 2026-12-22). They still flee the Burned Tower in Johto; Suicune stays in Johto. The lead's details: Lv 75; the Sevii ferry sails there once Indigo is beaten, Suicune's battle is over and an old fisherman (Vermilion's harbor or One Island's) has told of it; one not caught comes back after the Hoenn league; a few simple obstacles on the way down; no Giovanni. |
| Weekday events | A reward for making the effort, never the only way to get a Pokémon. (decided 2026-12-22) |
| The aide's Ditto | Oak's aide on Route 15 gives an EGG for 50 species instead of a second Exp. Share. It hatches into a DITTO of ordinary colour with every IV 24 to 31. Its young get three random IVs of 27 to 31 and the other three at least 16; a better inherited IV stays. Only this DITTO does it. He hints at it with the EGG, asks to see what hatches, and explains the numbers when shown. By simulation, always breeding the best young back: 3 perfect IVs take about 9 eggs, 4 about 32, all 6 about 2,900, so KIYO stays the way to finish, and the way for Pokémon that cannot breed (Sasha, 2026-12-30). |
| IV training | KIYO, the KARATE KING deep in Mt. Mortar, trains a Pokémon after his battle: pick a stat, win five one-on-one bouts in a row (Lv 68 to 76), and its IV is perfect; a loss starts that stat over. One pupil, at Lv 75 or lower, before the Indigo league; anyone after it, with his Pokémon at Lv 100. Only two people hint at him. Ordinary breeding and Friday's Lapras stay as they are. Details: [iv_master.md](iv_master.md). (Sasha, 2026-12-26) |
| Friday's Lapras | Perfect IVs in every stat and as many EVs as the game allows (510 in all: full HP and Sp. Atk). Ordinary Lapras stay available elsewhere (Silph Co.'s gift, rare in Icefall Cave). (decided 2026-12-22) |
| Jirachi's seven wishes | The second draft with the reworded seventh is approved, each worded as "I wish...": (1) Route 104's flower shop owner: a Pink Apricorn from Johto grows into a tree by the shop. (2) A child in Fortree: carry a letter to a friend in Goldenrod and bring the answer. (3) Mr. Fuji: lay flowers at the top of Pokémon Tower at night. (4) A Kimono Girl in Ecruteak: one more real battle. (5) An old sailor in Slateport: find the ship's bell in the Abandoned Ship. (6) DJ Mary in Goldenrod: bring a Pokémon that knows Sing. (7) An old stargazer in Mossdeep who can no longer travel: fill in a star chart at night on a peak in Kanto and one in Johto. An old stargazer in Rustboro starts it; nothing can be missed. (decided 2026-12-22) |
| Articuno's ledge | The bare 2x1 landing goes; the climbing spot must be visible on the cliff. (decided 2026-12-22) |
| Kurt's balls | Their looks are approved. (decided 2026-12-21) |
| Teaching the new evolutions | One character in an early Kanto Pokémon Center explains them. (decided 2026-12-21) |
| Route 5 Day-Care | Takes in a Pokémon, as in FireRed (about 140 bytes of save space). (decided 2026-12-21) |
| After Indigo | The four hidden Saffron Fan Club members appear, and Goldenrod's coin move tutor opens. (decided 2026-12-21) |
| Left out | Daisy's grooming, the Celadon designer's diploma, Goldenrod's Sunday sale discounts. The Pokéseer says a plain line. (decided 2026-12-21) |
| Town Map item | Opens the map of the region the player is in. (decided 2026-12-21) |
| Fly on the Sevii Islands | As in FireRed: the player can fly between the islands but not to Kanto. (decided 2026-12-21) |
| Pokédex area screen | Shows where a Pokémon lives whatever the time, and marks the time of day it can be found there. (decided 2026-12-21) |
| Kurt's balls | A Pokémon caught in one shows that ball, with its proper look, not a plain Poké Ball. (decided 2026-12-21) |
| Johto fruit trees | Get a proper, visible picture. (decided 2026-12-21) |

## Open — for the group

Items marked "Resolved" were decided on 2026-12-19 and keep their numbers so older references still work.

1. **Gyms and leagues.** Resolved; see Decided. Still open: tuning the level curve by play.
2. **Region links.** Resolved; see Decided.
3. **Sevii Islands.** Resolved; see Decided.
4. **Story.** The through-line is decided in outline (route.md). Still open: the scenes and dialogue.
5. **Starters and mythicals.** Resolved; see route.md.
6. **Legendaries and former version exclusives.** Legendaries resolved; see route.md. Still open: where former version exclusives live, and which hidden Dig areas we add.
7. ~~**Link features.**~~ Decided 2026-12-22: battles and trading over the cable.
8. **First milestone.** Resolved: the route skeleton. See "Build order" in Decided.
9. **Name.** What the game is called at 1.0. No name yet (Sasha, 2026-12-22).
10. **Who does what.** Code, maps, art, writing, music.
11. **Region order.** Resolved; see Decided. The player first leaves Hoenn after beating Norman.
12. **Changing natures and IVs.** Natures: no (2026-12-22). IVs: yes, any Pokémon can reach perfect ones (2026-12-25); through KIYO in Mt. Mortar, see [iv_master.md](iv_master.md).
13. **Physical/special details.** Moves that need a call, such as Hidden Power and Curse.
14. **TM shops.** One shop per TM (decided); the exact list follows the check of missing moves.
15. **Badge level cap.** Resolved: a generous disobedience cap. See Decided.
16. ~~**Changing the clock.**~~ Decided 2026-12-20: set once, then fixed (see the Decided table).
17. ~~**Incubator details.**~~ Decided 2026-12-22: six eggs, by walking.
18. ~~**Room for 16 boxes.**~~ Decided 2026-12-22 (see Decided).
19. ~~**Fairy moves.**~~ Decided 2026-12-22 (see Decided).
20. ~~**The rest of Gen 6's type changes.**~~ Decided 2026-12-22: all.

## To investigate (not decisions)

- Johto tilesets and music. CrystalDust (Sierraffinity/CrystalDust, built on pokeemerald like us) has GBA-style tilesets and about 20 Johto tracks, but covers only New Bark to Goldenrod, has no licence and no commits since December 2022. Someone should ask its author whether we can use its tilesets and music.
- Other systems that assume one region: the town map, Fly destinations, the Pokédex area screen.
- How the physical/special split is best added to vanilla pokeemerald.

## Status

- 2026-11-13: repo set up, unmodified Emerald builds and runs from source.
- 2026-11-13: Kanto mainland imported from FireRed (256 maps, 51 tilesets) as empty, walkable maps. A sailor in Littleroot Town and one in Pallet Town carry you between the regions. This is the proposed first milestone minus the trainer battle. Kanto still needs NPCs, scripts, trainers, wild encounters, tile animations and a town map.
- 2026-11-21: Johto imported from pokecrystal (230 maps, 34 tilesets) as empty, walkable maps with Crystal's own graphics. A sailor in Pallet Town and one in New Bark Town carry you between Kanto and Johto.
- 2026-12-19: route, links, field moves, leagues, starters and legendaries decided (route.md). Nothing built from it yet.
- 2026-12-19: route skeleton under way on the `route-skeleton` branch: both region links walkable, Rock Climb (HM10) and Dig (HM11), a badge table for field moves, the Route 118 storm blocker and dig gate, the Route 23 cliff, placeholder gyms and HM givers in Kanto and Johto, and a route tester in Littleroot. Built but not yet played.
- 2026-11-22: Johto gets tile animations, Crystal's morning/day/night palettes, map names on entry, cut trees, HM09 Whirlpool and Headbutt trees. Day/night runs everywhere (tinted in Hoenn and Kanto). Gold/Silver music converted in its original Game Boy sound.
- 2026-12-19: Mystery Gift and the e-Reader cut to free save space (main save block 99% → 87% used, with room for 1,408 more trainers, 2,048 content flags and 64 vars). Saving and continuing tested in the emulator.
