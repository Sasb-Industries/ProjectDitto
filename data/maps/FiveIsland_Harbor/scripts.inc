@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FiveIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

FiveIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed FiveIsland_Harbor_EventScript_Sailor)
FiveIsland_Harbor_EventScript_Sailor::
	msgbox FiveIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

FiveIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
