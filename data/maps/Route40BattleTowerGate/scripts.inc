
Route40BattleTowerGate_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route40BattleTowerGate_OnTransition
	.byte 0

Route40BattleTowerGate_OnTransition:
	call_if_set FLAG_SYS_GAME_CLEAR, BattleTowerOutside_EventScript_ShowCivilians
	end

Route40BattleTowerGate_TwinScript::
	lock
	faceplayer
	goto_if_unset FLAG_SYS_GAME_CLEAR, Route40BattleTowerGate_EventScript_TwinClosed
	msgbox Route40BattleTowerGate_Text_TwinOpen, MSGBOX_DEFAULT
	release
	end

Route40BattleTowerGate_EventScript_TwinClosed::
	msgbox Route40BattleTowerGate_Text_TwinClosed, MSGBOX_DEFAULT
	release
	end

Route40BattleTowerGate_Text_TwinOpen:
	.string "The levels of the POKéMON I want to use\n"
	.string "are all different.\p"
	.string "I have to go train them now!$"

Route40BattleTowerGate_Text_TwinClosed:
	.string "Did you come to see the BATTLE TOWER\n"
	.string "too?\p"
	.string "But I guess you can't go in yet.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route40BattleTowerGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RouteBattleTowerGateShowSailorCallback

Route40BattleTowerGate_RockerScript::
	msgbox Route40BattleTowerGate_RockerText, MSGBOX_NPC
	end

Route40BattleTowerGate_RockerText:
	.string "Are you going to the BATTLE TOWER?\p"
	.string "This is a secret, but if you win a whole\n"
	.string "lot, you can win special gifts.$"
@ END ditto:import_crystal_events
