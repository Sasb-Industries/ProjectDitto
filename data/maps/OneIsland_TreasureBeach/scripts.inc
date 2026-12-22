@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland_TreasureBeach, translated by tools/ditto/import_frlg_events.py.

OneIsland_TreasureBeach_MapScripts::
	.byte 0

OneIsland_TreasureBeach_EventScript_Amara::
	trainerbattle_single TRAINER_KANTO_SWIMMER_FEMALE_AMARA, OneIsland_TreasureBeach_Text_AmaraIntro, OneIsland_TreasureBeach_Text_AmaraDefeat
	msgbox OneIsland_TreasureBeach_Text_AmaraPostBattle, MSGBOX_AUTOCLOSE
	end

OneIsland_TreasureBeach_EventScript_Boy::
	msgbox OneIsland_TreasureBeach_Text_GoodThingsWashUpOnBeach, MSGBOX_NPC
	end

OneIsland_TreasureBeach_Text_AmaraIntro:
	.string "Lying back, rocked by the waves…\n"
	.string "It's exquisite.$"

OneIsland_TreasureBeach_Text_AmaraDefeat:
	.string "I lost…\n"
	.string "It feels awful.$"

OneIsland_TreasureBeach_Text_AmaraPostBattle:
	.string "The sea is pleasantly warm in these\n"
	.string "parts.$"

OneIsland_TreasureBeach_Text_GoodThingsWashUpOnBeach:
	.string "Good things get washed up by the\n"
	.string "ocean current onto this beach.\p"
	.string "That's why I often come here for\n"
	.string "some beachcombing.$"
@ END ditto:import_frlg_events
