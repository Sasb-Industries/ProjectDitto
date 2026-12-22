@ Project Ditto: FireRed's Seafoam Islands current puzzle, ported faithfully (FireRed's B4F map scripts).
@ Two boulders stand at (8,18) and (9,18) once B3F's boulders have fallen through its holes. With both
@ there the current is blocked (FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT, "current stopped" layout)
@ and the water beside the stairs is calm. Without them the current carries the player in from B3F, or
@ out again, and dumps them on land. Articuno's own script is still the generated placeholder
@ (it belongs to the Rock Climb return visit).
.equ NUM_BOULDERS_PRESENT, VAR_TEMP_2

SeafoamIslands_B4F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SeafoamIslands_B4F_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, SeafoamIslands_B4F_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SeafoamIslands_B4F_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SeafoamIslands_B4F_OnFrame
	.byte 0

SeafoamIslands_B4F_OnTransition::
	call_if_unset FLAG_KANTO_STORY_FOUGHT_ARTICUNO, SeafoamIslands_B4F_EventScript_ShowArticuno
	call_if_unset FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT, SeafoamIslands_B4F_EventScript_CheckStoppedCurrent
	call_if_set FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT, SeafoamIslands_B4F_EventScript_SetNoCurrentLayout
	end

SeafoamIslands_B4F_EventScript_ShowArticuno::
	clearflag FLAG_KANTO_HIDE_ARTICUNO
	return

SeafoamIslands_B4F_EventScript_CheckStoppedCurrent::
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_StoppedCurrent
	return

SeafoamIslands_B4F_EventScript_StoppedCurrent::
	setflag FLAG_KANTO_STORY_STOPPED_SEAFOAM_B4F_CURRENT
	return

SeafoamIslands_B4F_EventScript_SetNoCurrentLayout::
	setmaplayoutindex LAYOUT_SEAFOAM_ISLANDS_B4F_CURRENT_STOPPED
	return

SeafoamIslands_B4F_OnLoad::
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	goto_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_SetCalmWaterNearStairs
	end

SeafoamIslands_B4F_EventScript_SetCalmWaterNearStairs::
	setmetatile 12, 14, 0x12B, 0 @ FireRed's METATILE_General_CalmWater
	setmetatile 13, 14, 0x12B, 0
	end

@ The first entry: carried in from B3F by the current (FireRed's warp-in script). The second stands in
@ for FireRed's falling effect, which sets VAR_TEMP_1 on arrival: the holes from B3F land on (8,17) and (9,17).
SeafoamIslands_B4F_OnWarp::
	map_script_2 VAR_KANTO_STORY_SEAFOAM_B4F_SCENE, 1, SeafoamIslands_B4F_EventScript_WarpInOnCurrent
	map_script_2 VAR_TEMP_1, 0, SeafoamIslands_B4F_EventScript_CheckFell
	.2byte 0

SeafoamIslands_B4F_EventScript_WarpInOnCurrent::
	turnobject LOCALID_PLAYER, DIR_NORTH
	special DittoForcePlayerToStartSurfing
	end

SeafoamIslands_B4F_EventScript_CheckFell::
	getplayerxy VAR_0x8008, VAR_0x8009
	goto_if_ne VAR_0x8009, 17, SeafoamIslands_B4F_EventScript_NotFell
	goto_if_lt VAR_0x8008, 8, SeafoamIslands_B4F_EventScript_NotFell
	goto_if_gt VAR_0x8008, 9, SeafoamIslands_B4F_EventScript_NotFell
	setvar VAR_TEMP_1, 1
SeafoamIslands_B4F_EventScript_NotFell::
	end

SeafoamIslands_B4F_OnFrame::
	map_script_2 VAR_KANTO_STORY_SEAFOAM_B4F_SCENE, 1, SeafoamIslands_B4F_EventScript_EnterOnCurrent
	map_script_2 VAR_TEMP_1, 1, SeafoamIslands_B4F_EventScript_EnterByFalling
	.2byte 0

@ The current the player is forced in on from B3F
SeafoamIslands_B4F_EventScript_EnterOnCurrent::
	lockall
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_EnterOnCurrent
	waitmovement 0
	setvar VAR_KANTO_STORY_SEAFOAM_B4F_SCENE, 0
	releaseall
	end

SeafoamIslands_B4F_Movement_EnterOnCurrent::
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

@ The current the player lands on when entering the map by falling
SeafoamIslands_B4F_EventScript_EnterByFalling::
	lockall
	setvar NUM_BOULDERS_PRESENT, 0
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_1, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	call_if_unset FLAG_KANTO_HIDE_SEAFOAM_B4F_BOULDER_2, SeafoamIslands_B4F_EventScript_AddBoulderPresent
	goto_if_eq NUM_BOULDERS_PRESENT, 2, SeafoamIslands_B4F_EventScript_CurrentBlocked
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_lt VAR_0x8008, 9, SeafoamIslands_B4F_EventScript_RideCurrentFar
	call_if_ge VAR_0x8008, 9, SeafoamIslands_B4F_EventScript_RideCurrentClose
	special DittoCurrentDumpsPlayerOnLand
	setvar VAR_TEMP_1, 0
	releaseall
	end

SeafoamIslands_B4F_EventScript_AddBoulderPresent::
	addvar NUM_BOULDERS_PRESENT, 1
	return

SeafoamIslands_B4F_EventScript_RideCurrentFar::
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_RideCurrentFar
	waitmovement 0
	return

SeafoamIslands_B4F_EventScript_RideCurrentClose::
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_RideCurrentClose
	waitmovement 0
	return

SeafoamIslands_B4F_EventScript_CurrentBlocked::
	setvar VAR_TEMP_1, 0
	releaseall
	end

SeafoamIslands_B4F_Movement_RideCurrentFar::
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

SeafoamIslands_B4F_Movement_RideCurrentClose::
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

@ Triggers blocking re-entry to B3F
SeafoamIslands_B4F_EventScript_UpwardCurrent::
	lockall
	applymovement LOCALID_PLAYER, SeafoamIslands_B4F_Movement_WalkUp
	waitmovement 0
	releaseall
	end

SeafoamIslands_B4F_Movement_WalkUp::
	walk_up
	step_end

@ Project Ditto: ARTICUNO, from FireRed, on the ice ledge above the water, reached with ROCK CLIMB
@ (tools/ditto/map_overrides.py and src/data/ditto_rock_climb_spots.h). A legendary's level is FireRed's
@ 50 or the area band's top + 5, whichever is higher (kanto_scripting.md): 55. Gone once beaten or caught;
@ run from, it is back the next time you come.
SeafoamIslands_B4F_EventScript_Articuno::
	lock
	faceplayer
	seteventmon SPECIES_ARTICUNO, 55
	waitse
	playmoncry SPECIES_ARTICUNO, CRY_MODE_ENCOUNTER
	message SeafoamIslands_B4F_Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, FALSE
	waitbuttonpress
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, SeafoamIslands_B4F_EventScript_Articuno_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, SeafoamIslands_B4F_EventScript_Articuno_Ran
	setflag FLAG_KANTO_STORY_FOUGHT_ARTICUNO
	setflag FLAG_KANTO_HIDE_ARTICUNO
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SeafoamIslands_B4F_EventScript_Articuno_Won
	removeobject VAR_LAST_TALKED
	release
	end

SeafoamIslands_B4F_EventScript_Articuno_Won::
	goto Common_EventScript_RemoveStaticPokemon

SeafoamIslands_B4F_EventScript_Articuno_Ran::
	setvar VAR_0x8004, SPECIES_ARTICUNO
	setflag FLAG_KANTO_HIDE_ARTICUNO
	goto Common_EventScript_LegendaryFlewAway

SeafoamIslands_B4F_Text_Gyaoo:
	.string "Gyaoo!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SeafoamIslands_B4F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION SeafoamIslands_B4F_OnTransition; MAP_SCRIPT_ON_RESUME SeafoamIslands_B4F_OnResume; MAP_SCRIPT_ON_LOAD SeafoamIslands_B4F_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE SeafoamIslands_B4F_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE SeafoamIslands_B4F_OnFrame
@ FireRed trigger not placed: (26, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent
@ FireRed trigger not placed: (27, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent
@ FireRed trigger not placed: (28, 19) VAR_MAP_SCENE_SEAFOAM_ISLANDS_B4F == 0 -> SeafoamIslands_B4F_EventScript_UpwardCurrent

SeafoamIslands_B4F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

SeafoamIslands_B4F_EventScript_FastCurrentSign::
	msgbox SeafoamIslands_B4F_Text_DangerFastCurrent, MSGBOX_SIGN
	end

SeafoamIslands_B4F_EventScript_BoulderHintSign::
	msgbox SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow, MSGBOX_SIGN
	end

SeafoamIslands_B4F_Text_DangerFastCurrent:
	.string "DANGER\n"
	.string "Fast current!$"

SeafoamIslands_B4F_Text_BouldersMightChangeWaterFlow:
	.string "Hint: Boulders might change the\n"
	.string "flow of water.$"
@ END ditto:import_frlg_events
