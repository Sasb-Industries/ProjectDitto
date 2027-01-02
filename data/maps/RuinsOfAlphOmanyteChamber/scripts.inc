@ ---- Area 2 (Project Ditto): the sliding-panel puzzle, the floor it opens and the wall (Crystal's RuinsOfAlphOmanyteChamber).
@ Metatiles: 39/17 closed wall, 40 open; (3,3) 4 and (4,3) 6 are the floor over the holes (27).
RuinsOfAlphOmanyteChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphOmanyteChamber_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphOmanyteChamber_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphOmanyteChamber_OnFrame
	.byte 0

RuinsOfAlphOmanyteChamber_OnTransition::
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_JOHTO_A2_OPENED_OMANYTE_WALL, RuinsOfAlphOmanyteChamber_OnTransition_Done
	special DittoUnownWallCheck
	goto_if_unset FLAG_JOHTO_A2_OPENED_OMANYTE_WALL, RuinsOfAlphOmanyteChamber_OnTransition_Done
	setvar VAR_TEMP_1, 1
RuinsOfAlphOmanyteChamber_OnTransition_Done::
	end

RuinsOfAlphOmanyteChamber_OnLoad::
	call_if_unset FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE, RuinsOfAlphOmanyteChamber_CloseFloor
	call_if_unset FLAG_JOHTO_A2_OPENED_OMANYTE_WALL, RuinsOfAlphOmanyteChamber_CloseWall
	@ just opened on the way in: still shut until the OnFrame scene shakes it open
	call_if_eq VAR_TEMP_1, 1, RuinsOfAlphOmanyteChamber_CloseWall
	end

RuinsOfAlphOmanyteChamber_CloseFloor::
	setmetatile 3, 3, METATILE_Johto_Ruins_FLOOR_L, FALSE
	setmetatile 4, 3, METATILE_Johto_Ruins_FLOOR_R, FALSE
	return

RuinsOfAlphOmanyteChamber_CloseWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_SHUT, TRUE
	return

RuinsOfAlphOmanyteChamber_OpenWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_HOLE, FALSE
	special DrawWholeMapView
	return

RuinsOfAlphOmanyteChamber_OnFrame::
	map_script_2 VAR_TEMP_1, 1, RuinsOfAlphOmanyteChamber_WallOpens
	.2byte 0

RuinsOfAlphOmanyteChamber_WallOpens::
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
	call RuinsOfAlphOmanyteChamber_OpenWall
	releaseall
	end

RuinsOfAlphOmanyteChamber_Puzzle::
	lockall
	goto_if_set FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE, RuinsOfAlphOmanyteChamber_PuzzleDone
	msgbox RuinsOfAlphOmanyteChamber_Text_Panels, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 1
	special DittoStartUnownPuzzle
	waitstate
	goto_if_eq VAR_RESULT, FALSE, RuinsOfAlphOmanyteChamber_PuzzleGivenUp
	setflag FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE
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
	warp MAP_RUINS_OF_ALPH_INNER_CHAMBER, 5
	waitstate
	releaseall
	end

RuinsOfAlphOmanyteChamber_PuzzleGivenUp::
	releaseall
	end

RuinsOfAlphOmanyteChamber_PuzzleDone::
	msgbox RuinsOfAlphOmanyteChamber_Text_PanelsDone, MSGBOX_DEFAULT
	releaseall
	end

RuinsOfAlphOmanyteChamber_WallPatternLeft::
	lockall
	msgbox RuinsOfAlphOmanyteChamber_Text_Patterns, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 2
	special DittoShowUnownWord
	waitstate
	releaseall
	end

RuinsOfAlphOmanyteChamber_WallPatternRight::
	goto_if_set FLAG_JOHTO_A2_OPENED_OMANYTE_WALL, RuinsOfAlphOmanyteChamber_WallHole
	goto RuinsOfAlphOmanyteChamber_WallPatternLeft

RuinsOfAlphOmanyteChamber_WallHole::
	msgbox RuinsOfAlphOmanyteChamber_Text_WallHole, MSGBOX_SIGN
	end

RuinsOfAlphOmanyteChamber_Text_Panels:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Sliding panels are set in the wall.$"

RuinsOfAlphOmanyteChamber_Text_PanelsDone:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "The panels show a finished picture.$"

RuinsOfAlphOmanyteChamber_Text_Patterns:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphOmanyteChamber_Text_WallHole:
	.string "There's a big hole in the wall!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphOmanyteChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphOmanyteChamberCheckWallScene, SCENE_RUINSOFALPHOMANYTECHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphOmanyteChamberNoopScene, SCENE_RUINSOFALPHOMANYTECHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphOmanyteChamberHiddenDoorsCallback

RuinsOfAlphOmanyteChamber_AncientReplica::
	msgbox RuinsOfAlphOmanyteChamber_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphOmanyteChamber_DescriptionSign::
	msgbox RuinsOfAlphOmanyteChamber_DescriptionText, MSGBOX_SIGN
	end

RuinsOfAlphOmanyteChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKéMON.$"

RuinsOfAlphOmanyteChamber_DescriptionText:
	.string "This POKéMON drifted in the sea by\n"
	.string "twisting its ten tentacles.$"
@ END ditto:import_crystal_events
