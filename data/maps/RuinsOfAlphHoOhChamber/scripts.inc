@ ---- Area 2 (Project Ditto): the sliding-panel puzzle, the floor it opens and the wall (Crystal's RuinsOfAlphHoOhChamber).
@ Metatiles: 39/17 closed wall, 40 open; (3,3) 4 and (4,3) 6 are the floor over the holes (27).
RuinsOfAlphHoOhChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphHoOhChamber_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphHoOhChamber_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphHoOhChamber_OnFrame
	.byte 0

RuinsOfAlphHoOhChamber_OnTransition::
	setvar VAR_TEMP_1, 0
	goto_if_set FLAG_JOHTO_A2_OPENED_HO_OH_WALL, RuinsOfAlphHoOhChamber_OnTransition_Done
	special DittoUnownWallCheck
	goto_if_unset FLAG_JOHTO_A2_OPENED_HO_OH_WALL, RuinsOfAlphHoOhChamber_OnTransition_Done
	setvar VAR_TEMP_1, 1
RuinsOfAlphHoOhChamber_OnTransition_Done::
	end

RuinsOfAlphHoOhChamber_OnLoad::
	call_if_unset FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE, RuinsOfAlphHoOhChamber_CloseFloor
	call_if_unset FLAG_JOHTO_A2_OPENED_HO_OH_WALL, RuinsOfAlphHoOhChamber_CloseWall
	@ just opened on the way in: still shut until the OnFrame scene shakes it open
	call_if_eq VAR_TEMP_1, 1, RuinsOfAlphHoOhChamber_CloseWall
	end

RuinsOfAlphHoOhChamber_CloseFloor::
	setmetatile 3, 3, METATILE_Johto_Ruins_FLOOR_L, FALSE
	setmetatile 4, 3, METATILE_Johto_Ruins_FLOOR_R, FALSE
	return

RuinsOfAlphHoOhChamber_CloseWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_SHUT, TRUE
	return

RuinsOfAlphHoOhChamber_OpenWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_HOLE, FALSE
	special DrawWholeMapView
	return

RuinsOfAlphHoOhChamber_OnFrame::
	map_script_2 VAR_TEMP_1, 1, RuinsOfAlphHoOhChamber_WallOpens
	.2byte 0

RuinsOfAlphHoOhChamber_WallOpens::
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
	call RuinsOfAlphHoOhChamber_OpenWall
	releaseall
	end

RuinsOfAlphHoOhChamber_Puzzle::
	lockall
	goto_if_set FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE, RuinsOfAlphHoOhChamber_PuzzleDone
	msgbox RuinsOfAlphHoOhChamber_Text_Panels, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 3
	special DittoStartUnownPuzzle
	waitstate
	goto_if_eq VAR_RESULT, FALSE, RuinsOfAlphHoOhChamber_PuzzleGivenUp
	setflag FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE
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
	warp MAP_RUINS_OF_ALPH_INNER_CHAMBER, 1
	waitstate
	releaseall
	end

RuinsOfAlphHoOhChamber_PuzzleGivenUp::
	releaseall
	end

RuinsOfAlphHoOhChamber_PuzzleDone::
	msgbox RuinsOfAlphHoOhChamber_Text_PanelsDone, MSGBOX_DEFAULT
	releaseall
	end

RuinsOfAlphHoOhChamber_WallPatternLeft::
	lockall
	msgbox RuinsOfAlphHoOhChamber_Text_Patterns, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 3
	special DittoShowUnownWord
	waitstate
	releaseall
	end

RuinsOfAlphHoOhChamber_WallPatternRight::
	goto_if_set FLAG_JOHTO_A2_OPENED_HO_OH_WALL, RuinsOfAlphHoOhChamber_WallHole
	goto RuinsOfAlphHoOhChamber_WallPatternLeft

RuinsOfAlphHoOhChamber_WallHole::
	msgbox RuinsOfAlphHoOhChamber_Text_WallHole, MSGBOX_SIGN
	end

RuinsOfAlphHoOhChamber_Text_Panels:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Sliding panels are set in the wall.$"

RuinsOfAlphHoOhChamber_Text_PanelsDone:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "The panels show a finished picture.$"

RuinsOfAlphHoOhChamber_Text_Patterns:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphHoOhChamber_Text_WallHole:
	.string "There's a big hole in the wall!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphHoOhChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphHoOhChamberCheckWallScene, SCENE_RUINSOFALPHHOOHCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphHoOhChamberNoopScene, SCENE_RUINSOFALPHHOOHCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphHoOhChamberHiddenDoorsCallback

RuinsOfAlphHoOhChamber_AncientReplica::
	msgbox RuinsOfAlphHoOhChamber_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphHoOhChamber_DescriptionSign::
	msgbox RuinsOfAlphHoOhChamber_DescriptionText, MSGBOX_SIGN
	end

RuinsOfAlphHoOhChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKéMON.$"

RuinsOfAlphHoOhChamber_DescriptionText:
	.string "A POKéMON that flew gracefully on\n"
	.string "rainbow-colored wings.$"
@ END ditto:import_crystal_events
