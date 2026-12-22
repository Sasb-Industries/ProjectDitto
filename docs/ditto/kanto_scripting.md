# Kanto first visit: hand-scripting brief

Written 2026-12-19, just before the work started. No area has been scripted yet. [status.md](status.md) says which areas are done.

Kanto's set pieces are split into seven areas so that several can be scripted at once without two people editing the same map. Each area has its own maps, its own slice of story flags and vars in `include/constants/ditto_kanto_story.h`, and its own test prefix. The shared brief applies to every area; the area sections add the specifics. When starting an agent on an area, give it this file and name its area.

## Shared brief

Read first, fully: CLAUDE.md, docs/ditto/status.md, docs/ditto/route.md, the Decided table in docs/ditto/design.md, tools/ditto/test/README.md, and include/constants/ditto_kanto_story.h.

### The job

Kanto's maps, NPCs, signs, items, ordinary trainers, Marts, Centers and wild Pokémon are in. What is missing is everything that needed a human: cutscenes, gifts, roadblocks, gym leaders, Rocket events, puzzles. Those are stub scripts marked `@ Project Ditto placeholder: needs hand script (...)`, plus FireRed's coordinate triggers and map scripts, which were NOT placed and are only listed as comments in each map's `scripts.inc`. FireRed's source is at `/Users/sashajohnson/projects/.ditto-tools/pokefirered` (reference; `data/maps/<Map>/scripts.inc` and `text.inc` hold the original logic and text). You port your area's set pieces by hand into this engine's script language, faithful to FireRed in behaviour and text unless the rules below say otherwise.

How hand scripts fit the generated maps (CLAUDE.md, Kanto section, explains it): generated scripts sit between `@ BEGIN ditto:import_frlg_events` and `@ END ditto:import_frlg_events` in each `scripts.inc`. Never edit inside. To take over an object's script, define its label OUTSIDE the block and re-run `python3 tools/ditto/import_frlg_events.py /Users/sashajohnson/projects/.ditto-tools/pokefirered`: the importer then stops generating it. Check how the importer treats hand-added coord_events, bg_events, hand-moved or hand-added objects and map scripts (MapScripts tables) before relying on it; if something you need is not preserved across a re-run, make the importer preserve it (small, careful change, described in your report) rather than working around it. After your work a re-run of the importer must leave `git status` clean.

### Story rules for Kanto in THIS game (they override FireRed where they differ)
- The player arrives from Hoenn by sea at Route 21 / Pallet Town at about level 30, with five Hoenn badges, a full team, a Pokédex, both bikes, running shoes, and Cut, Rock Smash and Surf already usable. Norman sent them to Professor Oak. So nothing in Kanto may assume a new trainer: where FireRed gives something the player already has (Pokédex, Running Shoes, Bicycle/Bike Voucher, HM01 Cut, HM03 Surf, Old Rod if owned, Town Map...), keep the NPC and the scene but substitute a sensible reward of similar worth (a useful held item, TM, or Rare Candy-class item), and list every substitution in your report. HMs in this game: Flash (Route 2 aide), Fly (Route 16 house), Strength (Fuchsia warden) are already scripted by the skeleton and stay; do not hand out HMs elsewhere.
- Field moves need the badges in include/constants/ditto_field_moves.h (Cut = Hoenn 1, Surf = Hoenn 5, Flash = Kanto 1, Fly = Kanto 3, Strength = Kanto 5, Waterfall = Kanto 7). Kanto badges are FLAG_BADGE_KANTO_1_GET..7 (Brock..Blaine), 8 is Viridian (return visit, not yours).
- Levels are fixed per area (tools/ditto/kanto_levels.py). Gift and static Pokémon use their area's wild band unless they are legendary (keep FireRed's level if higher, else top of the band + 5).
- Only Gen 1-3 content (386 species). No later-gen moves or items.
- The Kanto rival is named by the player: write `{KANTO_RIVAL}` in text, never `{RIVAL}`. His battles exist as trainers `TRAINER_KANTO_RIVAL_*` in three starter variants; pick by `VAR_KANTO_STARTER` (1 Bulbasaur, 2 Squirtle, 3 Charmander = the PLAYER's Kanto starter; the rival holds the one strong against it, as in FireRed's naming: `_SQUIRTLE` variant is the rival's team when the player chose Squirtle — check tools/ditto/kanto_trainer_teams.py to be sure which is which).
- Gym leaders: replace the skeleton's badge-without-battle placeholder with a real battle (`trainerbattle_single` against `TRAINER_KANTO_LEADER_*`, FireRed's intro/defeat text), then set the badge flag, give FireRed's TM, mark the gym's trainers defeated as FireRed does, and keep FireRed's post-battle lines. Gym guide and gym statues/signs as FireRed.
- Team Rocket's plot runs as in FireRed.
- Roadblocks are FireRed's own, restored faithfully. If a FireRed roadblock can be bypassed in this game because the player already has Cut/Surf/bikes on arrival, say so in your report with the exact bypass; fix it only if the fix is small and obviously right (an extra blocker NPC with a line of dialogue), otherwise report it for a design decision.
- FireRed-only systems that are not ported (Vs. Seeker, Fame Checker, Teachy TV, help system, link/Union rooms, Game Corner slot machines, Safari Zone game, move tutors, in-game trades, Fan Club, Seagallop) stay stubs unless your area section says otherwise. Do not build new engine systems; small helpers (a special, a script macro) are fine.
- Flags and vars: FireRed's story flags already exist as `FLAG_KANTO_*` in include/constants/ditto_kanto_flags.h (generated; if a FireRed flag you need is missing from it, find out how the importer allocates and add it through the importer's manifest mechanism, not by hand-editing the header). State FireRed kept in VARs (e.g. `VAR_MAP_SCENE_*`) becomes flags or vars in YOUR slice of include/constants/ditto_kanto_story.h — edit only inside your area's slice and the lines given to your area, and keep within its numeric range. The shared names at the top of that file are set by whichever area the comment implies and read by others; do not rename them. Report how many flags and vars you used.
- Battle music: Kanto battles use FireRed's own songs (`MUS_RG_*`), decided 2026-12-19. A separate change sets this for every Kanto trainer and class; in your scripts, where FireRed plays a song (rival walk-ins, Rocket encounters, the gym leader's intro), use FireRed's `MUS_RG_*` song as FireRed does.
- Text: FireRed's wording, ported to this engine's charmap (the importer already ported each map's text into the generated block or can show you how it converts control codes: reuse its conversion rather than retyping). Lines must fit the message box.

### Verification (this matters as much as the scripts)
`make modern -j4` after every change (use -j4 when other agents are building). Then play your area in the headless harness: `export DITTO_MGBA=/Users/sashajohnson/projects/.ditto-tools/mgba/build/mgba-headless; python3 tools/ditto/test/run.py` (all existing tests must still pass; update ones your content legitimately changes, never by deleting content). Write new tests named with your area's prefix (given below), one `test()` per file, helper names unique across tools/ditto/test/helpers/*.lua (put yours in a new helper file with your prefix; read the existing helper files first — battle start/win helpers are in helpers/kanto_trainers.lua, script-running in helpers/kanto_rival.lua, walking/surfing/talking helpers in helpers/kanto.lua and hoenn.lua, trainer-flag helpers in helpers/kanto_events.lua; Kanto has wild encounters and trainers who spot the player, so use a strong lead, `repel()`, and mark route trainers beaten where a test just needs to walk). For every set piece: play it through with real inputs, assert the resulting flags, items, party and position, check it cannot be repeated or skipped, and take screenshots at each beat and LOOK at them (text overflow, wrong sprite, NPC in the wrong place, camera or movement glitches). For each roadblock: prove it blocks before its condition and opens after. For each gym: walk in the door, beat the leader for real (level 100 lead), check badge, TM, and that the next gate that depends on it opens.

### Ground rules
- You own only the maps listed for your area. Do not edit another area's maps, tools/ditto/test/lib.lua or run.py, kanto_levels.py, kanto_trainer_teams.py, trainer or wild data, or engine files outside what a small helper needs (if you must touch a shared engine file, keep the change tiny and describe it). When working as one of several parallel agents, leave CLAUDE.md and docs/ditto/status.md to whoever is coordinating and put what future sessions must know in your report.
- Never commit .gba files or screenshots. Commit in logical commits on your worktree branch (one per set piece or town is ideal), each message ending with a Co-Authored-By line naming the model you actually are. Do not push or merge.
- Before your final report: merge the branch you started from (other work may have landed), rebuild, re-run the importer (must be a no-op) and the full test suite.

### Report
Branch name; a table of every set piece in your area: status (done / stub left, why), how it was verified; substitutions made; roadblocks and whether each can be bypassed in this game; flags and vars used; importer changes; test list and results; everything left as a stub in your maps (grep the marker) with a one-line reason each; anything that needs a design decision.

## Areas

Each area lists: test prefix, helper file, its slice in `ditto_kanto_story.h`, the maps it owns, and its set pieces in story order.

### Area 1 — arrival to Brock

Prefix `ka1_`, helpers `helpers/ka1.lua`, story flags 16–55, vars 4–7. Sets the shared `FLAG_KANTO_STORY_GOT_STARTER` and `VAR_KANTO_STARTER`. Builds the sea blockade, which reads `FLAG_KANTO_STORY_SILPH_CLEARED` and `FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE` (set by area 6).

Maps: Route21_North, Route21_South, PalletTown and its interiors, Route1, ViridianCity and its interiors except ViridianCity_Gym, Route22 (not the west gatehouse to Johto, which is finished), Route2 and its buildings, ViridianForest, PewterCity and its interiors including PewterCity_Gym.

1. **Arrival and Oak's lab.** The player comes ashore at Pallet from Route 21. FireRed's "Oak stops you in the grass" opening is replaced: Oak is in his lab. Keep FireRed's beats but for this game's premise: Oak greets the player as Norman's child, sent from Hoenn about the stolen Devon research traced to Kanto (route.md through-line, beats 1–2; a few lines, no new plot). His grandson arrives. The player names the rival here (`special NameKantoRival`, then `waitstate`). The player chooses one of the three starter balls; it is given at level 30 in its middle form, Ivysaur, Charmeleon or Wartortle (decided by Sasha 2026-12-19; the balls still hold Bulbasaur, Charmander and Squirtle in FireRed's text, so say what the player receives), with the nickname prompt and proper handling of a full party. The rival takes the one strong against it. The third ball stays on the table and cannot be taken: route.md says the rival's starter comes later as an egg and the third from Oak when the region is closed, neither of which is part of this area; leave clear hooks. Then the rival battle in the lab (`TRAINER_KANTO_RIVAL_OAKS_LAB_*`), with the party healed after as in FireRed.
2. **Parcel and Pokédex.** Viridian Mart's parcel for Oak; the old man blocking Viridian's north road until it is delivered (FireRed lies him across the road; he was placed standing, so restore the blocking). On delivery Oak upgrades the player's Pokédex to cover Kanto: enable the National Pokédex (check what else that switches on in Emerald and report it) and give FireRed's Poké Balls. Keep the old man's catching dialogue; skip the tutorial battle unless Wally's tutorial code makes it cheap.
3. **Route 22.** The early rival battle trigger, and the north entrance guard who checks the Boulder Badge.
4. **Viridian Forest and Route 2.** Nothing special beyond the generated trainers; walk it in a test. The Flash aide is already scripted.
5. **Pewter City.** The guide who walks the player to the gym when they try to leave east without the Boulder Badge; the museum (fee, guides, Old Amber); the running-shoes aide (substitute reward).
6. **Brock.** A real battle (TM39 Rock Tomb), gym guide, statue.
7. **The Team Rocket sea blockade** (new to this game; route.md, "Gates inside Kanto"). Pick the narrowest line of water on Route 21 south of both Pallet and the Tidal Isle connection and close it completely with a row of blocking objects hidden by `FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE`, for example Emerald's boat sprite as a Rocket patrol boat, one per water tile, each with a Team Rocket line. Prove by a reachability check and an in-game test that nothing surfs past it, that Pallet and the Tidal Isle still reach each other, and that with the flag set Cinnabar is reachable. Record the exact tiles for area 7.

### Area 2 — Route 3 to Misty and Bill

Prefix `ka2_`, helpers `helpers/ka2.lua`, story flags 56–95, vars 8–11. Reads `VAR_KANTO_STARTER`.

Maps: Route3, Route4 and its buildings, all MtMoon maps, CeruleanCity and its interiors including CeruleanCity_Gym, Route24, Route25, Route25_SeaCottage. Not Cerulean Cave (return visit).

1. **Routes 3 and 4.** The Magikarp salesman (¥500, gift at the area's wild level, money and party checks). Move tutors stay stubs.
2. **Mt. Moon.** Super Nerd Miguel on B2F: battle, then the Dome or Helix Fossil, the other taken by him. Both fossils must end up obtainable in this game (design.md, Completeness); do not solve that here, keep FireRed's either/or and note that the second fossil needs a later source.
3. **Cerulean City.** The rival battle at the north exit (coordinate trigger, his walk-in and walk-off); the policeman blocking the burgled house until Bill's quest is done; the burgled house and its Rocket grunt (FireRed gives TM28 Dig; this game's TM28 is a Rock Slide placeholder, so give this game's TM28 and report it); the Bike Shop (the player already owns bikes: adapt the scene, give no bike).
4. **Routes 24 and 25.** Nugget Bridge and the Rocket recruiter; Bill's Sea Cottage: Bill as a Pokémon, the cell separator, the S.S. Ticket, and the flag that releases the policeman.
5. **Misty.** A real battle (TM03 Water Pulse), gym guide, statue.
6. **Roadblocks to prove.** In FireRed the way south from Cerulean opens only through the burgled house after Bill's quest, and east needs Cut. This game's player arrives with Cut, Surf and bikes, so work out exactly what can be reached from Cerulean before Misty and before Bill, with tiles, and report it.

### Area 3 — Vermilion and Lt. Surge

Prefix `ka3_`, helpers `helpers/ka3.lua`, story flags 96–135, vars 12–15.

Maps: Route5, Route6, the north–south Underground Path, Route5 and Route6 buildings, VermilionCity and its interiors including VermilionCity_Gym, all SSAnne maps, Route11 and its buildings, Diglett's Cave (the Dig giver at its south entrance is finished; keep him).

1. **Routes 5 and 6.** The Saffron gate guards are thirsty until given a drink (FireRed's flags); the gatehouses belong here, the drink logic is shared with area 4's Celadon vending machines and area 6's Saffron, so agree the flag name through the generated FireRed flag. The daycare on Route 5 stays a stub unless Emerald's daycare can be pointed at it cheaply.
2. **Vermilion City.** The S.S. Anne ticket check at the dock; the Fan Club chairman (FireRed gives a Bike Voucher: substitute); Oak's aide on Route 11 (Itemfinder); the fishing guru (Old Rod: substitute if owned).
3. **S.S. Anne.** The rival battle on 2F; the seasick captain (FireRed gives HM01 Cut, which the player already has: substitute, and keep his scene); the ship sails after the player leaves, as in FireRed.
4. **Lt. Surge.** Vermilion Gym's trash-can switch puzzle (15 stub scripts) and the electric doors, then a real battle (TM34 Shock Wave). The gym's cut tree outside: the player already has Cut, so the gym is reachable at once; report whether anything else in FireRed's order depended on Cut coming from the captain.
5. **Diglett's Cave and Route 11.** The Snorlax on Route 12 belongs to area 5.

### Area 4 — Rock Tunnel, Lavender, Celadon, Erika

Prefix `ka4_`, helpers `helpers/ka4.lua`, story flags 136–175, vars 16–19. Sets the shared `FLAG_KANTO_STORY_HIDEOUT_CLEARED`.

Maps: Route9, Route10 and its buildings, RockTunnel maps, the Power Plant is NOT here (area 7), LavenderTown and its interiors, all PokemonTower maps, Route8, Route7, the east–west Underground Path and its buildings, CeladonCity and its interiors including CeladonCity_Gym and the Game Corner, all RocketHideout maps.

1. **Rock Tunnel.** Dark without Flash (Flash needs the first Kanto badge); trainers are generated.
2. **Lavender and Pokémon Tower.** The rival battle on 2F; the ghosts that cannot be fought without the Silph Scope; the Marowak ghost; the Rocket grunts on 7F; Mr. Fuji and the Poké Flute.
3. **Celadon.** The Game Corner's Rocket guard and the poster switch that opens the hideout; the Rocket Hideout: lift and Lift Key, spinner tiles (not ported: see CLAUDE.md; report what you do instead), Giovanni's battle and the Silph Scope. The tea lady, the rooftop vending machines and the thirsty-girl gifts, Eevee in the mansion, the department store. Slot machines stay stubs; the prize corner can sell its Pokémon for coins only if a coin source exists, else report.
4. **Erika.** A real battle (TM19 Giga Drain); the gym is behind a cut tree.

### Area 5 — Snorlax to Koga

Prefix `ka5_`, helpers `helpers/ka5.lua`, story flags 176–215, vars 20–23.

Maps: Route12 and its buildings, Routes 13–15 and their buildings, Route16 and its buildings (the Fly giver in Route16_House is finished; keep him), Route17, Route18 and its buildings, FuchsiaCity and its interiors including FuchsiaCity_Gym (the Strength giver in the warden's house is finished; keep him), all Safari Zone maps.

1. **Snorlax** on Routes 12 and 16: static encounters woken by the Poké Flute, gone when beaten or caught.
2. **Fuchsia.** The Safari Zone game is not ported: decide the smallest faithful stand-in (for example ordinary wild battles with an entry fee) and report it for a decision. FireRed's Secret House gives HM03 Surf and the Gold Teeth lead to Strength; this game gives Strength at the warden for the fifth Kanto badge already, so adapt and report.
3. **Koga.** Invisible walls in the gym, then a real battle (TM06 Toxic).
4. **Cycling Road** (Routes 16–18): FireRed forces the bike; the player owns bikes.

### Area 6 — Saffron and Silph Co.

Prefix `ka6_`, helpers `helpers/ka6.lua`, story flags 216–255, vars 24–27. Sets the shared `FLAG_KANTO_STORY_SILPH_CLEARED` and `FLAG_KANTO_STORY_HIDE_SEA_BLOCKADE`.

Maps: SaffronCity and its interiors including SaffronCity_Gym and the Fighting Dojo (the railway station is finished; keep it), all SilphCo maps.

1. **Saffron.** Rocket grunts and townspeople swap on FireRed's flags; the gate guards' drink (shared with area 3).
2. **Silph Co.** Card Key doors, teleport pads (already real teleport tiles), the rival battle, the Lapras gift, Giovanni's battle, the president's Master Ball. Beating Giovanni lifts the sea blockade.
3. **Fighting Dojo** (choice of Hitmonlee or Hitmonchan; both must end up obtainable, note it) and Mr. Psychic.
4. **Sabrina.** Teleport-pad gym (works), then a real battle (TM04 Calm Mind).

### Area 7 — the southern sea and Blaine

Prefix `ka7_`, helpers `helpers/ka7.lua`, story flags 256–295, vars 28–31.

Maps: Route19, Route20, all SeafoamIslands maps, CinnabarIsland and its interiors including CinnabarIsland_Gym (the Waterfall stand-in giver in the lab is finished; keep him until Sevii exists), all PokemonMansion maps, the Power Plant.

1. **The other side of the blockade.** Route 19 below Fuchsia opens onto the same sea as Route 21. Nothing skips a gate that way, but Seafoam and Cinnabar must stay shut until Silph Co. is cleared from both sides. Use area 1's recorded tiles and close Route 19 or 20 the same way.
2. **Seafoam Islands.** The boulder-and-current puzzle; Articuno is behind Rock Climb in this game and belongs to the return visit (route.md), so the first visit only needs the crossing to work.
3. **Cinnabar.** Pokémon Mansion's statue switches and the Secret Key; the gym's quiz machines and doors; the fossil lab (revives Old Amber and the Mt. Moon fossil; both fossils of the pair must end up obtainable, note it).
4. **Blaine.** A real battle (TM38 Fire Blast).
5. **Power Plant.** Zapdos (first visit, per route.md) and the Electrode static encounters.
6. Three hole-landing tiles on Pokémon Mansion 3F push the player into a wall (status.md, small known bugs): fix in the importer.
