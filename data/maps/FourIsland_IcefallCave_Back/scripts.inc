@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for FourIsland_IcefallCave_Back, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION FourIsland_IcefallCave_Back_OnTransition
@ FireRed trigger not placed: (11, 18) VAR_MAP_SCENE_ICEFALL_CAVE_BACK == 0 -> FourIsland_IcefallCave_Back_EventScript_LoreleiRocketsScene
@ FireRed trigger not placed: (12, 18) VAR_MAP_SCENE_ICEFALL_CAVE_BACK == 0 -> FourIsland_IcefallCave_Back_EventScript_LoreleiRocketsScene
@ FireRed trigger not placed: (13, 18) VAR_MAP_SCENE_ICEFALL_CAVE_BACK == 0 -> FourIsland_IcefallCave_Back_EventScript_LoreleiRocketsScene

FourIsland_IcefallCave_Back_MapScripts::
	.byte 0

FourIsland_IcefallCave_Back_EventScript_Lorelei::
	msgbox FourIsland_IcefallCave_Back_Text_ThankYouThisIsAwful, MSGBOX_NPC
	end

FourIsland_IcefallCave_Back_Text_ThankYouThisIsAwful:
	.string "{PLAYER}, thank you.\n"
	.string "But this is awful…\p"
	.string "I was born and raised here on\n"
	.string "these islands.\p"
	.string "I had no idea that those horrible\n"
	.string "criminals were loose here…$"
@ END ditto:import_frlg_events
