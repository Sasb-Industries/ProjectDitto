@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route22, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (33, 4) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerTop
@ FireRed trigger not placed: (33, 5) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerMid
@ FireRed trigger not placed: (33, 6) VAR_MAP_SCENE_ROUTE22 == 1 -> Route22_EventScript_EarlyRivalTriggerBottom
@ FireRed trigger not placed: (33, 4) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerTop
@ FireRed trigger not placed: (33, 5) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerMid
@ FireRed trigger not placed: (33, 6) VAR_MAP_SCENE_ROUTE22 == 3 -> Route22_EventScript_LateRivalTriggerBottom

Route22_MapScripts::
	.byte 0

Route22_EventScript_LeagueGateSign::
	msgbox Route22_Text_LeagueGateSign, MSGBOX_SIGN
	end

Route22_Text_LeagueGateSign:
	.string "POKéMON LEAGUE\n"
	.string "Front Gate$"
@ END ditto:import_frlg_events
