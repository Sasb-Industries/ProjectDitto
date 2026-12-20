@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route16_NorthEntrance_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION Route16_NorthEntrance_1F_OnTransition
@ FireRed trigger not placed: (10, 12) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (2, 12) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad
@ FireRed trigger not placed: (6, 10) VAR_TEMP_1 == 0 -> Route16_NorthEntrance_1F_EventScript_NeedBikeTriggerTop
@ FireRed trigger not placed: (6, 11) VAR_TEMP_1 == 0 -> Route16_NorthEntrance_1F_EventScript_NeedBikeTriggerMidTop
@ FireRed trigger not placed: (1, 13) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad
@ FireRed trigger not placed: (1, 11) VAR_MAP_SCENE_ROUTE16 == 0 -> EventScript_SetEnteringCyclingRoad
@ FireRed trigger not placed: (11, 11) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (11, 13) VAR_MAP_SCENE_ROUTE16 == 1 -> EventScript_SetExitingCyclingRoad
@ FireRed trigger not placed: (6, 12) VAR_TEMP_1 == 0 -> Route16_NorthEntrance_1F_EventScript_NeedBikeTriggerMid
@ FireRed trigger not placed: (6, 13) VAR_TEMP_1 == 0 -> Route16_NorthEntrance_1F_EventScript_NeedBikeTriggerMidBottom
@ FireRed trigger not placed: (6, 14) VAR_TEMP_1 == 0 -> Route16_NorthEntrance_1F_EventScript_NeedBikeTriggerBottom

Route16_NorthEntrance_1F_MapScripts::
	.byte 0

Route16_NorthEntrance_1F_EventScript_Guard::
	msgbox Route16_NorthEntrance_1F_Text_CyclingRoadIsDownhillCourse, MSGBOX_NPC
	end

Route16_NorthEntrance_1F_EventScript_OldMan::
	msgbox Route16_NorthEntrance_1F_Text_HowdYouGetInGoodEffort, MSGBOX_NPC
	end

Route16_NorthEntrance_1F_Text_CyclingRoadIsDownhillCourse:
	.string "CYCLING ROAD is a downhill course\n"
	.string "by the sea. It's a great ride.$"

Route16_NorthEntrance_1F_Text_HowdYouGetInGoodEffort:
	.string "How'd you get in?\n"
	.string "Good effort!$"
@ END ditto:import_frlg_events
