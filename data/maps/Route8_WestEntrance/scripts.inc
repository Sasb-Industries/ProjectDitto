@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route8_WestEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (6, 4) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerTop
@ FireRed trigger not placed: (6, 5) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerMid
@ FireRed trigger not placed: (6, 6) VAR_MAP_SCENE_ROUTE5_ROUTE6_ROUTE7_ROUTE8_GATES == 0 -> Route8_WestEntrance_EventScript_GuardTriggerBottom

Route8_WestEntrance_MapScripts::
	.byte 0

Route8_WestEntrance_EventScript_Guard::
	msgbox Route8_WestEntrance_Text_HiHowsItGoing, MSGBOX_NPC
	end

Route8_WestEntrance_Text_HiHowsItGoing:
	.string "Hi, how's it going?$"
@ END ditto:import_frlg_events
