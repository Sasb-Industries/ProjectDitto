@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION OneIsland_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE OneIsland_OnFrame

OneIsland_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (depends on FLAG_SYS_CAN_LINK_WITH_RS; FireRed OneIsland_EventScript_OldMan)
OneIsland_EventScript_OldMan::
	msgbox OneIsland_Text_LuckyToHaveCelioHere_Placeholder, MSGBOX_NPC
	end

OneIsland_EventScript_BaldingMan::
	msgbox OneIsland_Text_IsntWarmClimateHereGreat, MSGBOX_NPC
	end

OneIsland_EventScript_IslandSign::
	msgbox OneIsland_Text_IslandSign, MSGBOX_SIGN
	end

OneIsland_EventScript_PokemonNetCenterSign::
	msgbox OneIsland_Text_PokemonNetCenterSign, MSGBOX_SIGN
	end

OneIsland_Text_LuckyToHaveCelioHere_Placeholder:
	.string "Here we are on an island smack in\n"
	.string "the middle of nowhere.$"

OneIsland_Text_IsntWarmClimateHereGreat:
	.string "Hi, sight-seeing, are you?\n"
	.string "Isn't the warm climate here great?$"

OneIsland_Text_IslandSign:
	.string "ONE ISLAND\n"
	.string "Friends Gather at Knot Island$"

OneIsland_Text_PokemonNetCenterSign:
	.string "Expanding the POKéMON World!\n"
	.string "POKéMON NET CENTER$"
@ END ditto:import_frlg_events
