@ Project Ditto: the Indigo Hall of Fame. Emerald's game-clear (Hall of Fame record, credits, waking in
@ Littleroot) ends the game and is kept for Hoenn's league, so this ends with Oak's scene and the machine's
@ lights, sets FLAG_DITTO_INDIGO_CLEARED (which opens leg 5), heals, and wakes the player at home in Pallet.
PokemonLeague_HallOfFame_MapScripts::
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PokemonLeague_HallOfFame_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PokemonLeague_HallOfFame_OnFrame
	.byte 0

PokemonLeague_HallOfFame_OnWarp::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFame_EventScript_TurnPlayerNorth
	.2byte 0

PokemonLeague_HallOfFame_EventScript_TurnPlayerNorth::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PokemonLeague_HallOfFame_OnFrame::
	map_script_2 VAR_TEMP_1, 0, PokemonLeague_HallOfFame_EventScript_EnterRoom
	.2byte 0

PokemonLeague_HallOfFame_EventScript_EnterRoom::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, PokemonLeague_HallOfFame_Movement_EnterRoom
	waitmovement 0
	applymovement LOCALID_HALL_OF_FAME_PROF_OAK, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 18
	msgbox PokemonLeague_HallOfFame_Text_OakCongratulations
	closemessage
	applymovement LOCALID_HALL_OF_FAME_PROF_OAK, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	waitfanfare
	setflag FLAG_DITTO_INDIGO_CLEARED
	special HealPlayerParty
	setrespawn HEAL_LOCATION_PALLET_TOWN_PLAYERS_HOUSE
	msgbox PokemonLeague_HallOfFame_Text_HomeToPallet
	closemessage
	fadescreenspeed FADE_TO_BLACK, 24
	warp MAP_PALLET_TOWN_PLAYERS_HOUSE_1F, 8, 5
	waitstate
	releaseall
	end

PokemonLeague_HallOfFame_Movement_EnterRoom:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PokemonLeague_HallOfFame_Text_OakCongratulations:
	.string "OAK: Er-hem!\n"
	.string "Congratulations, {PLAYER}!\p"
	.string "This floor is the POKéMON HALL OF\n"
	.string "FAME.\p"
	.string "POKéMON LEAGUE CHAMPIONS are\n"
	.string "honored for their exploits here.\p"
	.string "Their POKéMON are also recorded in\n"
	.string "the HALL OF FAME.\p"
	.string "{PLAYER}!\p"
	.string "You have worked hard to become\n"
	.string "the new LEAGUE CHAMPION.\p"
	.string "Congratulations, {PLAYER}, you and\n"
	.string "your POKéMON are HALL OF FAMERS!$"

@ Project Ditto: story thread
PokemonLeague_HallOfFame_Text_HomeToPallet:
	.string "OAK: Go home and rest, {PLAYER}.\n"
	.string "Your story isn't over yet.\p"
	.string "Stop by my LAB when you've rested. Your\n"
	.string "father has been trying to reach you.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonLeague_HallOfFame, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_FRAME_TABLE PokemonLeague_HallOfFame_OnFrame; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PokemonLeague_HallOfFame_OnWarp
@ END ditto:import_frlg_events
