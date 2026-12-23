
OneIsland_Harbor_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, OneIsland_Harbor_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OneIsland_Harbor_OnFrame
	.byte 0

OneIsland_Harbor_OnWarp:
	map_script_2 VAR_KANTO_SEVII, 2, OneIsland_Harbor_EventScript_FaceNorth
	.2byte 0

OneIsland_Harbor_EventScript_FaceNorth::
	turnobject OBJ_EVENT_ID_PLAYER, DIR_NORTH
	end

OneIsland_Harbor_OnFrame:
	map_script_2 VAR_KANTO_SEVII, 2, OneIsland_Harbor_EventScript_FirstArrival
	.2byte 0

OneIsland_Harbor_EventScript_FirstArrival::
	lockall
	applymovement OBJ_EVENT_ID_PLAYER, OneIsland_Harbor_Movement_Ashore
	waitmovement 0
	warp MAP_ONE_ISLAND, 12, 18
	waitstate
	releaseall
	end

OneIsland_Harbor_Movement_Ashore:
	walk_up
	walk_up
	walk_up
	step_end

OneIsland_Harbor_EventScript_Sailor::
	setvar VAR_0x8004, DITTO_SEA_ONE
	goto DittoSeagallop_Sailor
	end

OneIsland_Harbor_EventScript_DittoOldFisherman::
	goto DittoSeagallop_OldFisherman
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for OneIsland_Harbor, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE OneIsland_Harbor_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE OneIsland_Harbor_OnFrame
@ END ditto:import_frlg_events
