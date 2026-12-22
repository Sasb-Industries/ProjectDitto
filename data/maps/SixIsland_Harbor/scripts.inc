@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SixIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

SixIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed SixIsland_Harbor_EventScript_Sailor)
SixIsland_Harbor_EventScript_Sailor::
	msgbox SixIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

SixIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
