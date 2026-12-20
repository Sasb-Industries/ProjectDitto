@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route18_EastEntrance_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route18_EastEntrance_1F_OnTransition
@ FireRed trigger not placed: (2, 6) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad
@ FireRed trigger not placed: (6, 4) VAR_TEMP_1 == 0 -> Route18_EastEntrance_1F_EventScript_NeedBikeTriggerTop
@ FireRed trigger not placed: (6, 5) VAR_TEMP_1 == 0 -> Route18_EastEntrance_1F_EventScript_NeedBikeTriggerMidTop
@ FireRed trigger not placed: (6, 6) VAR_TEMP_1 == 0 -> Route18_EastEntrance_1F_EventScript_NeedBikeTriggerMid
@ FireRed trigger not placed: (6, 7) VAR_TEMP_1 == 0 -> Route18_EastEntrance_1F_EventScript_NeedBikeTriggerMidBottom
@ FireRed trigger not placed: (6, 8) VAR_TEMP_1 == 0 -> Route18_EastEntrance_1F_EventScript_NeedBikeTriggerBottom
@ FireRed trigger not placed: (10, 6) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (11, 5) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (11, 7) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (1, 5) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad
@ FireRed trigger not placed: (1, 7) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad

Route18_EastEntrance_1F_MapScripts::
	.byte 0

Route18_EastEntrance_1F_EventScript_Guard::
	msgbox Route18_EastEntrance_1F_Text_CyclingRoadAllUphillFromHere, MSGBOX_NPC
	end

Route18_EastEntrance_1F_Text_CyclingRoadAllUphillFromHere:
	.string "CYCLING ROAD is all uphill from\n"
	.string "here.$"
@ END ditto:import_frlg_events
