@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route22_NorthEntrance, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (7, 2) VAR_MAP_SCENE_ROUTE23 == 0 -> Route22_NorthEntrance_EventScript_BoulderBadgeGuardTrigger

Route22_NorthEntrance_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (sets story state: setvar; FireRed Route22_NorthEntrance_EventScript_BoulderBadgeGuard)
Route22_NorthEntrance_EventScript_BoulderBadgeGuard::
	msgbox Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead_Placeholder, MSGBOX_NPC
	end

Route22_NorthEntrance_Text_OhThatsBadgeGoRightAhead_Placeholder:
	.string "Oh! That is the …!\n"
	.string "Go right ahead.$"
@ END ditto:import_frlg_events
