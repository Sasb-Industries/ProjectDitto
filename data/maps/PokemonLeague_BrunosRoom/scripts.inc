@ Project Ditto: BRUNO's room, hand-scripted from FireRed. Entering walks you in and shuts the way back;
@ beating BRUNO opens the far door. VAR_KANTO_LEAGUE_ROOM counts the rooms entered this run.
PokemonLeague_BrunosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_BrunosRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_BrunosRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_BrunosRoom_OnFrame
	.byte 0

PokemonLeague_BrunosRoom_OnLoad::
	call_if_set FLAG_KANTO_STORY_DEFEATED_BRUNO, PokemonLeague_BrunosRoom_EventScript_SetDoorOpen
	call_if_ge VAR_KANTO_LEAGUE_ROOM, 2, PokemonLeague_BrunosRoom_EventScript_CloseEntry
	end

PokemonLeague_BrunosRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_BrunosRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_BrunosRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_BrunosRoom_OnFrame::
	map_script_2 VAR_KANTO_LEAGUE_ROOM, 1, PokemonLeague_BrunosRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_BrunosRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, PokemonLeague_BrunosRoom_Movement_WalkIn
	waitmovement 0
	call PokemonLeague_BrunosRoom_EventScript_CloseEntry
	playse SE_UNLOCK
	special DrawWholeMapView
	setvar VAR_KANTO_LEAGUE_ROOM, 2
	releaseall
	end

PokemonLeague_BrunosRoom_Movement_WalkIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_BrunosRoom_EventScript_Bruno::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_DEFEATED_BRUNO, PokemonLeague_BrunosRoom_EventScript_PostBattle
	msgbox PokemonLeague_BrunosRoom_Text_Intro
	trainerbattle_no_intro TRAINER_KANTO_ELITE_FOUR_BRUNO, PokemonLeague_BrunosRoom_Text_Defeat
	setflag FLAG_KANTO_STORY_DEFEATED_BRUNO
	call PokemonLeague_BrunosRoom_EventScript_OpenDoor
	msgbox PokemonLeague_BrunosRoom_Text_PostBattle
	release
	end

PokemonLeague_BrunosRoom_EventScript_PostBattle::
	msgbox PokemonLeague_BrunosRoom_Text_PostBattle
	release
	end

PokemonLeague_BrunosRoom_EventScript_SetDoorOpen::
	setmetatile 6, 1, 0x28E, 1 @ METATILE_PokemonLeague_Door_Top_Open
	setmetatile 6, 2, 0x296, 0 @ METATILE_PokemonLeague_Door_Mid_Open
	return

PokemonLeague_BrunosRoom_EventScript_OpenDoor::
	delay 32
	playse SE_DOOR
	call PokemonLeague_BrunosRoom_EventScript_SetDoorOpen
	special DrawWholeMapView
	return

PokemonLeague_BrunosRoom_EventScript_CloseEntry::
	setmetatile 5, 11, 0x29d, 1
	setmetatile 6, 11, 0x29e, 1
	setmetatile 7, 11, 0x29f, 1
	setmetatile 5, 12, 0x2a5, 1
	setmetatile 6, 12, 0x2a6, 1
	setmetatile 7, 12, 0x2a7, 1
	return

PokemonLeague_BrunosRoom_Text_Intro:
	.string "I am BRUNO of the ELITE FOUR!\p"
	.string "Through rigorous training, people\n"
	.string "and POKéMON can become stronger\l"
	.string "without limit.\p"
	.string "I've lived and trained with my\n"
	.string "fighting POKéMON!\l"
	.string "And that will never change!\p"
	.string "{PLAYER}!\p"
	.string "We will grind you down with our\n"
	.string "superior power!\p"
	.string "Hoo hah!$"

PokemonLeague_BrunosRoom_Text_Defeat:
	.string "Why?\n"
	.string "How could I lose?$"

PokemonLeague_BrunosRoom_Text_PostBattle:
	.string "My job is done.\n"
	.string "Go face your next challenge.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_BrunosRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_BrunosRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_BrunosRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_BrunosRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_BrunosRoom_OnFrame
@ END ditto:import_frlg_events
