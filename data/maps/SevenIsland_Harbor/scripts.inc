@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SevenIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

SevenIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed SevenIsland_Harbor_EventScript_Sailor)
SevenIsland_Harbor_EventScript_Sailor::
	msgbox SevenIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

SevenIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
