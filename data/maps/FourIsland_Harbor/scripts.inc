@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

FourIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed FourIsland_Harbor_EventScript_Sailor)
FourIsland_Harbor_EventScript_Sailor::
	msgbox FourIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

FourIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
