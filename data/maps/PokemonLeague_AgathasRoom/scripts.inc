@ Project Ditto: AGATHA's room, hand-scripted from FireRed. Entering walks you in and shuts the way back;
@ beating AGATHA opens the far door. VAR_KANTO_LEAGUE_ROOM counts the rooms entered this run.
PokemonLeague_AgathasRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_AgathasRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_AgathasRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_AgathasRoom_OnFrame
	.byte 0

PokemonLeague_AgathasRoom_OnLoad::
	call_if_set FLAG_KANTO_STORY_DEFEATED_AGATHA, PokemonLeague_AgathasRoom_EventScript_SetDoorOpen
	call_if_ge VAR_KANTO_LEAGUE_ROOM, 3, PokemonLeague_AgathasRoom_EventScript_CloseEntry
	end

PokemonLeague_AgathasRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_AgathasRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_AgathasRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_AgathasRoom_OnFrame::
	map_script_2 VAR_KANTO_LEAGUE_ROOM, 2, PokemonLeague_AgathasRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_AgathasRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, PokemonLeague_AgathasRoom_Movement_WalkIn
	waitmovement 0
	call PokemonLeague_AgathasRoom_EventScript_CloseEntry
	playse SE_UNLOCK
	special DrawWholeMapView
	setvar VAR_KANTO_LEAGUE_ROOM, 3
	releaseall
	end

PokemonLeague_AgathasRoom_Movement_WalkIn:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_AgathasRoom_EventScript_Agatha::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_DEFEATED_AGATHA, PokemonLeague_AgathasRoom_EventScript_PostBattle
	msgbox PokemonLeague_AgathasRoom_Text_Intro
	trainerbattle_no_intro TRAINER_KANTO_ELITE_FOUR_AGATHA, PokemonLeague_AgathasRoom_Text_Defeat
	setflag FLAG_KANTO_STORY_DEFEATED_AGATHA
	call PokemonLeague_AgathasRoom_EventScript_OpenDoor
	msgbox PokemonLeague_AgathasRoom_Text_PostBattle
	release
	end

PokemonLeague_AgathasRoom_EventScript_PostBattle::
	msgbox PokemonLeague_AgathasRoom_Text_PostBattle
	release
	end

PokemonLeague_AgathasRoom_EventScript_SetDoorOpen::
	setmetatile 6, 1, 0x28E, 1 @ METATILE_PokemonLeague_Door_Top_Open
	setmetatile 6, 2, 0x296, 0 @ METATILE_PokemonLeague_Door_Mid_Open
	return

PokemonLeague_AgathasRoom_EventScript_OpenDoor::
	delay 32
	playse SE_DOOR
	call PokemonLeague_AgathasRoom_EventScript_SetDoorOpen
	special DrawWholeMapView
	return

PokemonLeague_AgathasRoom_EventScript_CloseEntry::
	setmetatile 5, 11, 0x29d, 1
	setmetatile 6, 11, 0x29e, 1
	setmetatile 7, 11, 0x29f, 1
	setmetatile 5, 12, 0x2a5, 1
	setmetatile 6, 12, 0x2a6, 1
	setmetatile 7, 12, 0x2a7, 1
	return

PokemonLeague_AgathasRoom_Text_Intro:
	.string "I am AGATHA of the ELITE FOUR.\p"
	.string "I hear OAK's taken a lot of\n"
	.string "interest in you, child.\p"
	.string "That old duff was once tough and\n"
	.string "handsome.\p"
	.string "But that was decades ago.\n"
	.string "He's a shadow of his former self.\p"
	.string "Now he just wants to fiddle with\n"
	.string "his POKéDEX.\p"
	.string "He's wrong.\n"
	.string "POKéMON are for battling!\p"
	.string "{PLAYER}! I'll show you how a real\n"
	.string "TRAINER battles!$"

PokemonLeague_AgathasRoom_Text_Defeat:
	.string "Oh, my!\n"
	.string "You're something special, child!$"

PokemonLeague_AgathasRoom_Text_PostBattle:
	.string "You win!\p"
	.string "I see what the old duff sees in\n"
	.string "you now.\p"
	.string "I have nothing else to say.\n"
	.string "Run along now, child!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_AgathasRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_AgathasRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_AgathasRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_AgathasRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_AgathasRoom_OnFrame
@ END ditto:import_frlg_events
