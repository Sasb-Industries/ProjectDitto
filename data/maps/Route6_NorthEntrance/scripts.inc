@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route6_NorthEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (3, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route6_NorthEntrance_EventScript_GuardTriggerLeft
@ FireRed trigger not placed: (4, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route6_NorthEntrance_EventScript_GuardTriggerMid
@ FireRed trigger not placed: (5, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route6_NorthEntrance_EventScript_GuardTriggerRight

Route6_NorthEntrance_MapScripts::
	.byte 0

Route6_NorthEntrance_EventScript_Guard::
	msgbox Route6_NorthEntrance_Text_HiHowsItGoing, MSGBOX_NPC
	end

Route6_NorthEntrance_Text_HiHowsItGoing:
	.string "Hi, how's it going?$"
@ END ditto:import_frlg_events
