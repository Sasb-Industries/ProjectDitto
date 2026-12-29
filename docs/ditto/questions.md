# Questions waiting for Sasha

Questions 29-88 are answered or tabled; the answers are in design.md. Read as agreeing on 2026-12-21, correct if wrong: 35 (the parent gives the Town Map at the start), 49-52 (smarter trainers' switching; smarter Tabitha; sandstorm helps Rock only; the weather list, and map snow starts hail).

**Open:**

89. No Pokémon evolves from friendship any more (decided 2026-12-22). What should replace it? Pick: by level, each at the age its family usually grows up. Pichu, Cleffa, Igglybuff and Azurill at 15; Togepi at 20; Golbat at 36; Chansey at 40; Eevee at 30, into Espeon by morning or day and Umbreon at night (stopping the evolution leaves the three stones open as always).
90. "No level cap anywhere" was read as battles between players. The Battle Frontier also has a LV. 50 challenge beside its open-level one, as in Emerald. Pick: keep that choice; nobody is made to take it.

**From Sasha's playtest notes of 2026-12-29. Sasha wants to be asked about each before anything is built:**

100. Pop-in on Route 9: objects of the next map appear only once the player crosses the border. FireRed hid this with border copies ("clones", 9 of them); `import_frlg_events.py` skips them. Port them, or only move Route 9's tree and guard?
101. Kanto and Sevii doors have no opening animation (FireRed's were never ported). All of them, and Johto's too?
102. Wild Pokémon: Hoenn's first routes were done on 2026-12-26. Kanto has no night tables (0 of 124). Which routes, what at night, and lower levels or fewer evolved Pokémon?
103. Brawly is at 15, 15 and 17 since 2026-12-26 (was 17, 16, 19). Enough?
104. Caps are 30 for Brawly, 34 for Wattson, 50 for Misty. Sasha's new note calls them undecided. Are they final?
105. At least three Pokémon per trainer: about half of Kanto's and Johto's teams and most of Hoenn's have one or two. Where, and at what levels?
106. TMs found or given more than once: 38, 29 of them with a copy on the ground (Thief: Slateport's museum and Mt. Moon). Which count as duplicates, and what replaces them?
107. Secret bases in Kanto and Johto: how many bases at once, and where?
108. Roadblocks that hint at what is behind them: which, and how openly? Zapdos opens with Koga's badge now; what does "right after Hoenn" mean?
109. EVs: how they are earned, whether they can be reset before Route 118 reopens, and which League "before the League" means.

**Answered 2026-12-22:** 80 and 91-96, "Yes, all of it": every pick of the lead stands (design.md, row "Emerald and Crystal Legacy"; build spec in [legacy_build.md](legacy_build.md)).

**Answered 2026-12-23:** 97, which of Legacy's wild Pokémon to take: all 26 picks in [legacy_spawns.md](legacy_spawns.md); 98, its early level-up moves: every pick in [legacy_moves.md](legacy_moves.md); 99, the changes the first study missed: answered one by one in [legacy_audit.md](legacy_audit.md).

**Assumed by the lead while Sasha was at work (2026-12-22), easy to overrule:**

- 89: built with the pick above, by level, because it is one table and changes no save. Any level can be changed later.
- 90: the Battle Frontier keeps its LV. 50 choice.
- The two Fairy TMs are DAZZLING GLEAM (special) and PLAY ROUGH (physical), one shop in Johto and one in Kanto.

- The Fairy moves DAZZLINGLEAM and DRAININGKISS are written without a space (12 letters at most). Who learns the five moves was compared with Pokémon Showdown and PokeAPI: the TM lists were corrected; level-up Fairy moves stay only on the Fairy species (several others, such as Oddish or Swablu, learn some by level in later games), and Igglybuff, Snubbull, Granbull and Azurill keep a FAIRY WIND no game gives them. Clefable and Wigglytuff have theirs only through the Move Relearner.
- The Fast Ship's first voyage starts in Olivine, as in Crystal; a champion who reaches Vermilion first cannot board there yet. The grandfather keeps the METAL COAT until there is room for it.
- Boss moves: the suggested change was not made for Koga's Ariados, Blaine's Rapidash, Lorelei's Piloswine, Agatha's Crobat and Arbok, the Rocket admins' Muk and Phoebe's Banette (weaker, or off the leader's theme). SILVER's Gengar in his third battle got Shadow Ball too.
- Trainer Tower's opponents have a fixed level instead of FireRed's scaling, because levels here never scale.

- Eevee gifts stay at levels 40 and 60, so they evolve at the next level unless stopped with B or given a stone. Wild Golbat, Chansey and Eevee stay as they are.
- Rydel gives the second bike on the next visit; R switches bikes while riding.
- The way from the Battle Frontier back to Johto's Battle Tower appears once the player has come up from Johto.
- Jirachi is level 85 and stays until caught; the two stargazing peaks are Mt. Ember and the heights of Route 45; HANA has the five Eevee evolutions of Johto and Kanto at 66 to 68.
- Fuchsia's Safari Game comes back with its fee, balls and step limit (Faithfulness row); it had been a free walk-in. A player short of the fee pays what they have, even nothing (FireRed turns them away), because the Gold Teeth and the Secret House are inside.
- The story now explains the Devon research: ROCKET had SILPH CO. build two machines that stir ancient POKéMON and sold them to AQUA and MAGMA; testing them caused the storms. Every line is in story_thread.md.

- Mew: glimpsed at Vermilion's truck, the Lake of Rage and Mt. Pyre's summit, in any order; met on Faraway Island at level 85; it comes back if it flees or faints. The pale stones hide a MOON STONE (Mt. Moon), LEFTOVERS (Ilex Forest) and a PP MAX (Petalburg Woods). The Mt. Moon tutor teaches MOONLIGHT to moon-like Pokémon only (the Clefairy, Jigglypuff, Nidoran, Oddish, Exeggcute and Skitty families, Umbreon, Dustox, Volbeat, Illumise, Sableye, Lunatone).
- Trainer Tower is level 74 throughout, with FireRed's four prizes, once each: Up-Grade, Dragon Scale, Metal Coat, King's Rock.

- Who can learn ROCK CLIMB now follows Gen 4's own list (63 species; it had been written from memory). Charizard and Linoone can no longer learn it; the other fully grown starters can.
- The bag has spare slots (key items 53, TMs 78, balls 24), because pocket sizes cannot change once a real playthrough has started.

- If the console's clock is set back, daily events and berries carry on from the new date instead of waiting for the calendar to catch up (Emerald waits).
- People whose lines this game had made untrue (badge speeches, trade evolutions, MYSTERY GIFT, wireless, POKéGEAR) say something true instead.

- DIG is handed over in Diglett's Cave once Viridian's badge is won, the badge its story gate already needed (it was given from Johto's eighth badge).

**Bring up again BEFORE Sasha starts the real playthrough:**

**79 answered 2026-12-22:** Raikou and Entei, caught there before the return to Hoenn (design.md, row "Navel Rock").

**Tabled, no hurry:** 76, the game's name at 1.0 (none yet).

**81, the address on commits:** Sasha does not mind it being public and asked where it shows: it is the author address git writes into every commit made on this machine (GitHub shows it in a commit's `.patch` page and in clones). Nothing was changed.

**To read, not a yes or no:** every new line of dialogue is marked `NEW LINE for Sasha's review` in the map scripts and item descriptions.
