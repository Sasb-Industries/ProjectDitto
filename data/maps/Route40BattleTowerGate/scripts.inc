@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route40BattleTowerGate, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RouteBattleTowerGateShowSailorCallback

Route40BattleTowerGate_MapScripts::
	.byte 0

Route40BattleTowerGate_RockerScript::
	msgbox Route40BattleTowerGate_RockerText, MSGBOX_NPC
	end

Route40BattleTowerGate_TwinScript::
	msgbox Route40BattleTowerGate_TwinText, MSGBOX_NPC
	end

Route40BattleTowerGate_RockerText:
	.string "Are you going to the BATTLE TOWER?\p"
	.string "This is a secret, but if you win a whole\n"
	.string "lot, you can win special gifts.$"

Route40BattleTowerGate_TwinText:
	.string "The levels of the POKéMON I want to use\n"
	.string "are all different.\p"
	.string "I have to go train them now!$"
@ END ditto:import_crystal_events
