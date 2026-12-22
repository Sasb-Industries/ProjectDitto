@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_House4, translated by tools/ditto/import_frlg_events.py.

ThreeIsland_House4_MapScripts::
	.byte 0

ThreeIsland_House4_EventScript_BaldingMan::
	msgbox ThreeIsland_House4_Text_GhostsInBerryForest, MSGBOX_NPC
	end

ThreeIsland_House4_EventScript_LittleBoy::
	msgbox ThreeIsland_House4_Text_PapaKeepsLyingToMe, MSGBOX_NPC
	end

ThreeIsland_House4_Text_GhostsInBerryForest:
	.string "You must never, ever go out to\n"
	.string "the BERRY FOREST alone.\p"
	.string "Why?\n"
	.string "There are ghosts there.$"

ThreeIsland_House4_Text_PapaKeepsLyingToMe:
	.string "Papa keeps lying to me, and won't\n"
	.string "let me go out and play!$"
@ END ditto:import_frlg_events
