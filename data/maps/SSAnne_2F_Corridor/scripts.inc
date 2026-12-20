@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SSAnne_2F_Corridor, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (30, 6) VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR == 0 -> SSAnne_2F_Corridor_EventScript_RivalTriggerLeft
@ FireRed trigger not placed: (31, 6) VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR == 0 -> SSAnne_2F_Corridor_EventScript_RivalTriggerMid
@ FireRed trigger not placed: (32, 6) VAR_MAP_SCENE_S_S_ANNE_2F_CORRIDOR == 0 -> SSAnne_2F_Corridor_EventScript_RivalTriggerRight

SSAnne_2F_Corridor_MapScripts::
	.byte 0

SSAnne_2F_Corridor_EventScript_Sailor::
	msgbox SSAnne_2F_Corridor_Text_ThisShipIsLuxuryLiner, MSGBOX_NPC
	end

SSAnne_2F_Corridor_Text_ThisShipIsLuxuryLiner:
	.string "This ship, she is a luxury liner for\n"
	.string "TRAINERS of the world!\p"
	.string "At every port, we hold parties with\n"
	.string "invited TRAINERS.$"
@ END ditto:import_frlg_events
