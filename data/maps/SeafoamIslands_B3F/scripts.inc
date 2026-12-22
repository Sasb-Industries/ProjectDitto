@ Project Ditto: FireRed's Seafoam Islands current puzzle, ported faithfully (FireRed's B3F map scripts).
@ Two boulders stand in the fast current at (23,8) and (24,8) once the boulders from B2F have fallen
@ through B2F's holes. With both there, the current is blocked: FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT
@ is set and the map switches to the "current stopped" layout. Without them, falling in at (23,9) or
@ (24,9) carries the player down the current to B4F. (Boulders falling through a hole: src/ditto_boulders.c.)
.equ NUM_BOULDERS_PRESENT, VAR_TEMP_2

SeafoamIslands_B3F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafoamIslands_B3F_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SeafoamIslands_B3F_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SeafoamIslands_B3F_OnFrame
	.byte 0

SeafoamIslands_B3F_OnTransition::
	call_if_unset FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT, SeafoamIslands_B3F_EventScript_CheckStoppedCurrent
	call_if_set FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT, SeafoamIslands_B3F_EventScript_SetNoCurrentLayout
	end

SeafoamIslands_B3F_EventScript_CheckStoppedCurrent::
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_1, SeafoamIslands_B3F_EventScript_AddBoulderPresent
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_2, SeafoamIslands_B3F_EventScript_AddBoulderPresent
	call_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B3F_EventScript_StoppedCurrent
	return

SeafoamIslands_B3F_EventScript_StoppedCurrent::
	setflag FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT
	return

SeafoamIslands_B3F_EventScript_SetNoCurrentLayout::
	setmaplayoutindex LAYOUT_SEAFOAM_ISLANDS_B3F_CURRENT_STOPPED
	return

@ FireRed's falling effect sets VAR_TEMP_1 on arrival; the holes here are plain warps, so the
@ landing tiles (23,9) and (24,9) are recognised by position instead.
SeafoamIslands_B3F_OnWarp::
	map_script_2 VAR_TEMP_1, 0, SeafoamIslands_B3F_EventScript_CheckFell
	.2byte 0

SeafoamIslands_B3F_EventScript_CheckFell::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8009, 9, SeafoamIslands_B3F_EventScript_NotFell
	goto_if_lt VAR_0x8008, 23, SeafoamIslands_B3F_EventScript_NotFell
	goto_if_gt VAR_0x8008, 24, SeafoamIslands_B3F_EventScript_NotFell
	setvar VAR_TEMP_1, 1
SeafoamIslands_B3F_EventScript_NotFell::
	end

SeafoamIslands_B3F_OnFrame::
	map_script_2 VAR_TEMP_1, 1, SeafoamIslands_B3F_EventScript_EnterByFalling
	.2byte 0

SeafoamIslands_B3F_EventScript_EnterByFalling::
	lockall
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_1, SeafoamIslands_B3F_EventScript_AddBoulderPresent
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B3F_BOULDER_2, SeafoamIslands_B3F_EventScript_AddBoulderPresent
	goto_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B3F_EventScript_CurrentBlocked
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_lt VAR_0x8008, 24, SeafoamIslands_B3F_EventScript_RideCurrentFar
	call_if_ge VAR_0x8008, 24, SeafoamIslands_B3F_EventScript_RideCurrentClose
	setvar VAR_KANTO_STORY_SEAFOAM_B4F_SCENE, 1
	warp MAP_SEAFOAM_ISLANDS_B4F, 27, 21
	waitstate
	releaseall
	end

SeafoamIslands_B3F_EventScript_AddBoulderPresent::
	addvar NUM_BOULDERS_PRESENT, 1
	return

SeafoamIslands_B3F_EventScript_RideCurrentFar::
	applymovement LOCALID_PLAYER, SeafoamIslands_B3F_Movement_RideCurrentFar
	waitmovement 0
	return

SeafoamIslands_B3F_EventScript_RideCurrentClose::
	applymovement LOCALID_PLAYER, SeafoamIslands_B3F_Movement_RideCurrentClose
	waitmovement 0
	return

SeafoamIslands_B3F_EventScript_CurrentBlocked::
	setvar VAR_TEMP_1, 0
	releaseall
	end

SeafoamIslands_B3F_Movement_RideCurrentFar::
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

SeafoamIslands_B3F_Movement_RideCurrentClose::
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ Project Ditto departure from FireRed (decided 2026-12-20): FireRed's fast current ends in a pocket the
@ player can never leave (still water at (25..26,18), then the waterfall chute below). Here, while the
@ current runs, arriving on (25,18) or (26,18) (the first non-current tile of the stream, whichever way the
@ player got onto it: from (28,12)/(27,13), or along row 13 from (20,10)) carries them on down to B4F,
@ exactly as for a player who fell in at (23,9)/(24,9): VAR_KANTO_STORY_SEAFOAM_B4F_SCENE = 1 and
@ warp to B4F (27,21), where the existing scene rides the current up onto land. Forced movement runs no
@ step triggers, but the stream's last tile is not a current, so the step that lands on it does.
@ With the dam in (FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT) nothing happens.
SeafoamIslands_B3F_EventScript_CurrentCarriesDown::
	goto_if_set FLAG_KANTO_STORY_STOPPED_SEAFOAM_B3F_CURRENT, SeafoamIslands_B3F_EventScript_CurrentCarriesDownEnd
	lockall
	setvar VAR_KANTO_STORY_SEAFOAM_B4F_SCENE, 1
	warp MAP_SEAFOAM_ISLANDS_B4F, 27, 21
	waitstate
	releaseall
SeafoamIslands_B3F_EventScript_CurrentCarriesDownEnd::
	@ a coord event that does nothing must still release, or it fires again every frame and no input gets through
	releaseall
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SeafoamIslands_B3F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SeafoamIslands_B3F_OnTransition; MAP_SCRIPT_ON_FRAME_TABLE SeafoamIslands_B3F_OnFrame
@ END ditto:import_frlg_events
