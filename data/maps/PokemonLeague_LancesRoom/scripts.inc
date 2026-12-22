@ Project Ditto: LANCE's room, hand-scripted from FireRed. Entering walks you in and shuts the way back;
@ beating LANCE opens the far door. VAR_KANTO_LEAGUE_ROOM counts the rooms entered this run.
PokemonLeague_LancesRoom_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonLeague_LancesRoom_OnLoad
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_LancesRoom_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_LancesRoom_OnFrame
	.byte 0

PokemonLeague_LancesRoom_OnLoad::
	call_if_set FLAG_KANTO_STORY_DEFEATED_LANCE, PokemonLeague_LancesRoom_EventScript_SetDoorOpen
	call_if_ge VAR_KANTO_LEAGUE_ROOM, 4, PokemonLeague_LancesRoom_EventScript_CloseEntry
	end

PokemonLeague_LancesRoom_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_LancesRoom_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_LancesRoom_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_LancesRoom_OnFrame::
	map_script_2 VAR_KANTO_LEAGUE_ROOM, 3, PokemonLeague_LancesRoom_EventScript_EnterRoom
	.2byte 0

PokemonLeague_LancesRoom_EventScript_EnterRoom::
	lockall
	applymovement LOCALID_PLAYER, PokemonLeague_LancesRoom_Movement_WalkIn
	waitmovement 0
	call PokemonLeague_LancesRoom_EventScript_CloseEntry
	playse SE_UNLOCK
	special DrawWholeMapView
	setvar VAR_KANTO_LEAGUE_ROOM, 4
	releaseall
	end

PokemonLeague_LancesRoom_Movement_WalkIn:
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_LancesRoom_EventScript_Lance::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_DEFEATED_LANCE, PokemonLeague_LancesRoom_EventScript_PostBattle
	msgbox PokemonLeague_LancesRoom_Text_Intro
	trainerbattle_no_intro TRAINER_KANTO_ELITE_FOUR_LANCE, PokemonLeague_LancesRoom_Text_Defeat
	setflag FLAG_KANTO_STORY_DEFEATED_LANCE
	call PokemonLeague_LancesRoom_EventScript_OpenDoor
	msgbox PokemonLeague_LancesRoom_Text_PostBattle
	release
	end

PokemonLeague_LancesRoom_EventScript_PostBattle::
	msgbox PokemonLeague_LancesRoom_Text_PostBattle
	release
	end

PokemonLeague_LancesRoom_EventScript_SetDoorOpen::
	setmetatile 6, 4, 0x28E, 1 @ METATILE_PokemonLeague_Door_Top_Open
	setmetatile 6, 5, 0x296, 0 @ METATILE_PokemonLeague_Door_Mid_Open
	return

PokemonLeague_LancesRoom_EventScript_OpenDoor::
	delay 32
	playse SE_DOOR
	call PokemonLeague_LancesRoom_EventScript_SetDoorOpen
	special DrawWholeMapView
	return

PokemonLeague_LancesRoom_EventScript_CloseEntry::
	setmetatile 5, 14, 0x29d, 1
	setmetatile 6, 14, 0x29e, 1
	setmetatile 7, 14, 0x29f, 1
	setmetatile 5, 15, 0x2a5, 1
	setmetatile 6, 15, 0x2a6, 1
	setmetatile 7, 15, 0x2a7, 1
	setmetatile 6, 16, 0x311, 0
	setmetatile 7, 16, 0x311, 0
	return

PokemonLeague_LancesRoom_Text_Intro:
	.string "Ah! I've heard about you,\n"
	.string "{PLAYER}!\p"
	.string "I lead the ELITE FOUR.\p"
	.string "You can call me LANCE the dragon\n"
	.string "TRAINER.\p"
	.string "You know that dragons are\n"
	.string "mythical POKéMON.\p"
	.string "They're hard to catch and raise,\n"
	.string "but their powers are superior.\p"
	.string "They're virtually indestructible.\n"
	.string "There's no being clever with them.\p"
	.string "Well, are you ready to lose?\p"
	.string "Your LEAGUE challenge ends with\n"
	.string "me, {PLAYER}!$"

PokemonLeague_LancesRoom_Text_Defeat:
	.string "That's it!\p"
	.string "I hate to admit it, but you are a\n"
	.string "POKéMON master!$"

PokemonLeague_LancesRoom_Text_PostBattle:
	.string "I still can't believe my dragons\n"
	.string "lost to you, {PLAYER}.\p"
	.string "You are now the POKéMON LEAGUE\n"
	.string "CHAMPION!\p"
	.string "…Or, you would have been, but\n"
	.string "you have one more challenge left.\p"
	.string "There is one more TRAINER to face!\n"
	.string "His name is…\p"
	.string "{KANTO_RIVAL}!\p"
	.string "He beat the ELITE FOUR before\n"
	.string "you.\p"
	.string "He is the real POKéMON LEAGUE\n"
	.string "CHAMPION.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_LancesRoom, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PokemonLeague_LancesRoom_OnResume; MAP_SCRIPT_ON_LOAD PokemonLeague_LancesRoom_OnLoad; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_LancesRoom_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_LancesRoom_OnFrame
@ END ditto:import_frlg_events
