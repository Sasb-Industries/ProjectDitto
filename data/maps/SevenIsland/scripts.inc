@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SevenIsland_OnTransition

SevenIsland_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed SevenIsland_EventScript_SwordsDanceTutor)
SevenIsland_EventScript_SwordsDanceTutor::
	msgbox SevenIsland_Text_SwordsDanceTeach_Placeholder, MSGBOX_NPC
	end

SevenIsland_EventScript_OldWoman::
	msgbox SevenIsland_Text_IslandsMadeInSevenDays, MSGBOX_NPC
	end

SevenIsland_EventScript_Scientist::
	msgbox SevenIsland_Text_IslandVirtuallyUntouched, MSGBOX_NPC
	end

SevenIsland_EventScript_IslandSign::
	msgbox SevenIsland_Text_IslandSign, MSGBOX_SIGN
	end

SevenIsland_Text_SwordsDanceTeach_Placeholder:
	.string "Not many people come out here.$"

SevenIsland_Text_IslandsMadeInSevenDays:
	.string "These islands are called the SEVII\n"
	.string "ISLANDS because there are seven.\p"
	.string "…Or at least that's what the young\n"
	.string "people believe.\p"
	.string "The truth is, these islands are so\n"
	.string "named because they are said to\l"
	.string "have been made in seven days.$"

SevenIsland_Text_IslandVirtuallyUntouched:
	.string "This island has been left virtually\n"
	.string "untouched in its natural state.\p"
	.string "It could be a little difficult to\n"
	.string "hike around because of that.$"

SevenIsland_Text_IslandSign:
	.string "SEVEN ISLAND\n"
	.string "Quest Island of Infinity$"
@ END ditto:import_frlg_events
