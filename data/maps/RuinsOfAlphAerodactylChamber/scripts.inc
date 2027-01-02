@ ---- Area 2 (Project Ditto): the sliding-panel puzzle, the floor it opens and the wall (Crystal's RuinsOfAlphAerodactylChamber).
@ Metatiles: 39/17 closed wall, 40 open; (3,3) 4 and (4,3) 6 are the floor over the holes (27).
RuinsOfAlphAerodactylChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphAerodactylChamber_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphAerodactylChamber_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphAerodactylChamber_OnFrame
	.byte 0

RuinsOfAlphAerodactylChamber_OnTransition::
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL, RuinsOfAlphAerodactylChamber_OnTransition_Done
	goto_if_unset FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL, RuinsOfAlphAerodactylChamber_OnTransition_Done
	setvar VAR_TEMP_1, 1
RuinsOfAlphAerodactylChamber_OnTransition_Done::
	end

RuinsOfAlphAerodactylChamber_OnLoad::
	call_if_unset FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE, RuinsOfAlphAerodactylChamber_CloseFloor
	call_if_unset FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL, RuinsOfAlphAerodactylChamber_CloseWall
	@ just opened on the way in: still shut until the OnFrame scene shakes it open
	call_if_eq VAR_TEMP_1, 1, RuinsOfAlphAerodactylChamber_CloseWall
	end

RuinsOfAlphAerodactylChamber_CloseFloor::
	setmetatile 3, 3, METATILE_Johto_Ruins_FLOOR_L, FALSE
	setmetatile 4, 3, METATILE_Johto_Ruins_FLOOR_R, FALSE
	return

RuinsOfAlphAerodactylChamber_CloseWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_SHUT, TRUE
	return

RuinsOfAlphAerodactylChamber_OpenWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_HOLE, FALSE
	special DrawWholeMapView
	return

RuinsOfAlphAerodactylChamber_OnFrame::
	map_script_2 VAR_TEMP_1, 1, RuinsOfAlphAerodactylChamber_WallOpens
	.2byte 0

RuinsOfAlphAerodactylChamber_WallOpens::
	lockall
	setvar VAR_TEMP_1, 0
	delay 30
	playse SE_M_ROCK_THROW
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	playse SE_M_ROCK_THROW
	call RuinsOfAlphAerodactylChamber_OpenWall
	releaseall
	end

RuinsOfAlphAerodactylChamber_Puzzle::
	lockall
	goto_if_set FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE, RuinsOfAlphAerodactylChamber_PuzzleDone
	msgbox RuinsOfAlphAerodactylChamber_Text_Panels, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 2
	special DittoStartUnownPuzzle
	waitstate
	goto_if_eq VAR_RESULT, FALSE, RuinsOfAlphAerodactylChamber_PuzzleGivenUp
	setflag FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE
	call RuinsOfAlph_CheckAllPuzzles
	setflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	playse SE_M_ROCK_THROW
	setmetatile 3, 3, METATILE_Johto_Ruins_PIT, FALSE
	setmetatile 4, 3, METATILE_Johto_Ruins_PIT, FALSE
	special DrawWholeMapView
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	playse SE_FALL
	warp MAP_RUINS_OF_ALPH_INNER_CHAMBER, 7
	waitstate
	releaseall
	end

RuinsOfAlphAerodactylChamber_PuzzleGivenUp::
	releaseall
	end

RuinsOfAlphAerodactylChamber_PuzzleDone::
	msgbox RuinsOfAlphAerodactylChamber_Text_PanelsDone, MSGBOX_DEFAULT
	releaseall
	end

RuinsOfAlphAerodactylChamber_WallPatternLeft::
	lockall
	msgbox RuinsOfAlphAerodactylChamber_Text_Patterns, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 1
	special DittoShowUnownWord
	waitstate
	releaseall
	end

RuinsOfAlphAerodactylChamber_WallPatternRight::
	goto_if_set FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL, RuinsOfAlphAerodactylChamber_WallHole
	goto RuinsOfAlphAerodactylChamber_WallPatternLeft

RuinsOfAlphAerodactylChamber_WallHole::
	msgbox RuinsOfAlphAerodactylChamber_Text_WallHole, MSGBOX_SIGN
	end

RuinsOfAlphAerodactylChamber_Text_Panels:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Sliding panels are set in the wall.$"

RuinsOfAlphAerodactylChamber_Text_PanelsDone:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "The panels show a finished picture.$"

RuinsOfAlphAerodactylChamber_Text_Patterns:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphAerodactylChamber_Text_WallHole:
	.string "There's a big hole in the wall!$"

@ Flash used in this chamber (src/ditto_unown_puzzle.c).
RuinsOfAlphAerodactylChamber_FlashOpensWall::
	lockall
	setflag FLAG_JOHTO_A2_OPENED_AERODACTYL_WALL
	playse SE_M_REFLECT
	delay 40
	playse SE_M_ROCK_THROW
	setvar VAR_0x8004, 0
	setvar VAR_0x8005, 2
	setvar VAR_0x8006, 24
	setvar VAR_0x8007, 3
	special ShakeCamera
	waitstate
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	playse SE_M_ROCK_THROW
	call RuinsOfAlphAerodactylChamber_OpenWall
	releaseall
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphAerodactylChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphAerodactylChamberCheckWallScene, SCENE_RUINSOFALPHAERODACTYLCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphAerodactylChamberNoopScene, SCENE_RUINSOFALPHAERODACTYLCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphAerodactylChamberHiddenDoorsCallback

RuinsOfAlphAerodactylChamber_AncientReplica::
	msgbox RuinsOfAlphAerodactylChamber_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphAerodactylChamber_DescriptionSign::
	msgbox RuinsOfAlphAerodactylChamber_DescriptionText, MSGBOX_SIGN
	end

RuinsOfAlphAerodactylChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKéMON.$"

RuinsOfAlphAerodactylChamber_DescriptionText:
	.string "This flying POKéMON attacked its prey\n"
	.string "with saw-like fangs.$"
@ END ditto:import_crystal_events
