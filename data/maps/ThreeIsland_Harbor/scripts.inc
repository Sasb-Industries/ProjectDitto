@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_Harbor, translated by tools/ditto/import_frlg_events.py.

ThreeIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed ThreeIsland_Harbor_EventScript_Sailor)
ThreeIsland_Harbor_EventScript_Sailor::
	msgbox ThreeIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

ThreeIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
