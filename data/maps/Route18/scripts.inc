@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route18, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route18_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE Route18_OnWarp

Route18_MapScripts::
	.byte 0

Route18_EventScript_Jacob::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_JACOB, Route18_Text_JacobIntro, Route18_Text_JacobDefeat
	msgbox Route18_Text_JacobPostBattle, MSGBOX_AUTOCLOSE
	end

Route18_EventScript_Ramiro::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_RAMIRO, Route18_Text_RamiroIntro, Route18_Text_RamiroDefeat
	msgbox Route18_Text_RamiroPostBattle, MSGBOX_AUTOCLOSE
	end

Route18_EventScript_Wilton::
	trainerbattle_single TRAINER_KANTO_BIRD_KEEPER_WILTON, Route18_Text_WiltonIntro, Route18_Text_WiltonDefeat
	msgbox Route18_Text_WiltonPostBattle, MSGBOX_AUTOCLOSE
	end

Route18_EventScript_CyclingRoadSign::
	msgbox Route18_Text_CyclingRoadSign, MSGBOX_SIGN
	end

Route18_EventScript_RouteSign::
	msgbox Route18_Text_RouteSign, MSGBOX_SIGN
	end

Route18_Text_JacobIntro:
	.string "This is my turf!\n"
	.string "Get out of here!$"

Route18_Text_JacobDefeat:
	.string "Darn!$"

Route18_Text_JacobPostBattle:
	.string "This is my fave area for catching\n"
	.string "POKéMON.$"

Route18_Text_RamiroIntro:
	.string "Kurukkoo!\n"
	.string "How do you like my birdcall?$"

Route18_Text_RamiroDefeat:
	.string "I had to bug you!$"

Route18_Text_RamiroPostBattle:
	.string "I collect sea POKéMON on weekends\n"
	.string "because the sea is so close.$"

Route18_Text_WiltonIntro:
	.string "I always check every grassy area\n"
	.string "for new POKéMON.$"

Route18_Text_WiltonDefeat:
	.string "Tch!$"

Route18_Text_WiltonPostBattle:
	.string "I wish I had a BIKE!$"

Route18_Text_CyclingRoadSign:
	.string "CYCLING ROAD\n"
	.string "No pedestrians permitted!$"

Route18_Text_RouteSign:
	.string "ROUTE 18\n"
	.string "CELADON CITY - FUCHSIA CITY$"
@ END ditto:import_frlg_events
