@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route7_EastEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (6, 4) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route7_EastEntrance_EventScript_GuardTriggerTop
@ FireRed trigger not placed: (6, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route7_EastEntrance_EventScript_GuardTriggerMid
@ FireRed trigger not placed: (6, 6) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route7_EastEntrance_EventScript_GuardTriggerBottom

Route7_EastEntrance_MapScripts::
	.byte 0

Route7_EastEntrance_EventScript_Guard::
	msgbox Route7_EastEntrance_Text_HiHowsItGoing, MSGBOX_NPC
	end

Route7_EastEntrance_Text_HiHowsItGoing:
	.string "Hi, how's it going?$"
@ END ditto:import_frlg_events
