@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_House2, translated by tools/ditto/import_frlg_events.py.

ThreeIsland_House2_MapScripts::
	.byte 0

ThreeIsland_House2_EventScript_Rocker::
	msgbox ThreeIsland_House2_Text_CantMakeThisSpoonBend, MSGBOX_NPC
	end

ThreeIsland_House2_EventScript_Man::
	lock
	faceplayer
	msgbox ThreeIsland_House2_Text_IAdmireSabrina
	release
	end

ThreeIsland_House2_Text_CantMakeThisSpoonBend:
	.string "Urrrrrrrrgggghhhh…\n"
	.string "Kwaaaaah!\p"
	.string "…It's useless! I can't make this\n"
	.string "spoon bend with my mind.\p"
	.string "Maybe I really don't have any\n"
	.string "psychic powers.$"

ThreeIsland_House2_Text_IAdmireSabrina:
	.string "You know about a girl GYM LEADER\n"
	.string "in SAFFRON CITY?\p"
	.string "She uses PSYCHIC-type POKéMON,\n"
	.string "right?\p"
	.string "I admire her, I really do.\p"
	.string "I've heard that she's one cool\n"
	.string "customer and beautiful, too.$"
@ END ditto:import_frlg_events
