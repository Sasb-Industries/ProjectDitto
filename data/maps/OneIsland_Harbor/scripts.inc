@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland_Harbor, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE OneIsland_Harbor_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE OneIsland_Harbor_OnFrame

OneIsland_Harbor_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (FireRed special: special DrawSeagallopDestinationMenu; FireRed OneIsland_Harbor_EventScript_Sailor)
OneIsland_Harbor_EventScript_Sailor::
	msgbox OneIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder, MSGBOX_NPC
	end

OneIsland_Harbor_Text_WhereDoYouWantToSail_Placeholder:
	.string "Ahoy, there!\n"
	.string "Where do you want to sail?$"
@ END ditto:import_frlg_events
