@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SeafoamIslands_B4F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SeafoamIslands_B4F_OnTransition; MAP_SCRIPT_ON_RESUME SeafoamIslands_B4F_OnResume; MAP_SCRIPT_ON_LOAD SeafoamIslands_B4F_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE SeafoamIslands_B4F_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE SeafoamIslands_B4F_OnFrame
@ FireRed trigger not placed: (26, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent
@ FireRed trigger not placed: (27, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent
@ FireRed trigger not placed: (28, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent

SeafoamIslands_B4F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed SeafoamIslands_B4F_EventScript_Articuno)
SeafoamIslands_B4F_EventScript_Articuno::
	msgbox SeafoamIslands_B4F_Text_Gyaoo_Placeholder, MSGBOX_NPC
	end

SeafoamIslands_B4F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

SeafoamIslands_B4F_EventScript_FastCurrentSign::
	msgbox SeafoamIslands_B4F_Text_DangerFastCurrent, MSGBOX_SIGN
	end

SeafoamIslands_B4F_EventScript_BoulderHintSign::
	msgbox SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow, MSGBOX_SIGN
	end

SeafoamIslands_B4F_Text_Gyaoo_Placeholder:
	.string "Gyaoo!$"

SeafoamIslands_B4F_Text_DangerFastCurrent:
	.string "DANGER\n"
	.string "Fast current!$"

SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow:
	.string "Hint: Boulders might change the\n"
	.string "flow of water.$"
@ END ditto:import_frlg_events
