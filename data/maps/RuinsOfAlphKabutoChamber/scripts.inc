@ ---- Area 2 (Project Ditto): the sliding-panel puzzle, the floor it opens and the wall (Crystal's RuinsOfAlphKabutoChamber).
@ Metatiles: 39/17 closed wall, 40 open; (3,3) 4 and (4,3) 6 are the floor over the holes (27).
RuinsOfAlphKabutoChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphKabutoChamber_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, RuinsOfAlphKabutoChamber_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphKabutoChamber_OnFrame
	.byte 0

RuinsOfAlphKabutoChamber_OnTransition::
	setvar VAR_TEMP_1, 0
	@ The wall is opened by leaving with an ESCAPE ROPE or DIG (DittoUnownOnEscape); Crystal shows it move on the
	@ next visit.
	goto_if_unset FLAG_JOHTO_A2_OPENED_KABUTO_WALL, RuinsOfAlphKabutoChamber_OnTransition_Done
	goto_if_set FLAG_JOHTO_A2_SAW_KABUTO_WALL_OPEN, RuinsOfAlphKabutoChamber_OnTransition_Done
	setvar VAR_TEMP_1, 1
RuinsOfAlphKabutoChamber_OnTransition_Done::
	end

RuinsOfAlphKabutoChamber_OnLoad::
	call_if_unset FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE, RuinsOfAlphKabutoChamber_CloseFloor
	call_if_unset FLAG_JOHTO_A2_OPENED_KABUTO_WALL, RuinsOfAlphKabutoChamber_CloseWall
	@ just opened on the way in: still shut until the OnFrame scene shakes it open
	call_if_eq VAR_TEMP_1, 1, RuinsOfAlphKabutoChamber_CloseWall
	end

RuinsOfAlphKabutoChamber_CloseFloor::
	setmetatile 3, 3, METATILE_Johto_Ruins_FLOOR_L, FALSE
	setmetatile 4, 3, METATILE_Johto_Ruins_FLOOR_R, FALSE
	return

RuinsOfAlphKabutoChamber_CloseWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_SHUT, TRUE
	return

RuinsOfAlphKabutoChamber_OpenWall::
	setmetatile 4, 0, METATILE_Johto_Ruins_WALL_HOLE, FALSE
	special DrawWholeMapView
	return

RuinsOfAlphKabutoChamber_OnFrame::
	map_script_2 VAR_TEMP_1, 1, RuinsOfAlphKabutoChamber_WallOpens
	.2byte 0

RuinsOfAlphKabutoChamber_WallOpens::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_JOHTO_A2_SAW_KABUTO_WALL_OPEN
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
	call RuinsOfAlphKabutoChamber_OpenWall
	releaseall
	end

RuinsOfAlphKabutoChamber_Puzzle::
	lockall
	goto_if_set FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE, RuinsOfAlphKabutoChamber_PuzzleDone
	msgbox RuinsOfAlphKabutoChamber_Text_Panels, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	setvar VAR_0x8004, 0
	special DittoStartUnownPuzzle
	waitstate
	goto_if_eq VAR_RESULT, FALSE, RuinsOfAlphKabutoChamber_PuzzleGivenUp
	setflag FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE
	call RuinsOfAlph_CheckAllPuzzles
	setflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
	setflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_KABUTO_CHAMBER_RECEPTIONIST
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
	warp MAP_RUINS_OF_ALPH_INNER_CHAMBER, 3
	waitstate
	releaseall
	end

RuinsOfAlphKabutoChamber_PuzzleGivenUp::
	releaseall
	end

RuinsOfAlphKabutoChamber_PuzzleDone::
	msgbox RuinsOfAlphKabutoChamber_Text_PanelsDone, MSGBOX_DEFAULT
	releaseall
	end

RuinsOfAlphKabutoChamber_WallPatternLeft::
	lockall
	msgbox RuinsOfAlphKabutoChamber_Text_Patterns, MSGBOX_DEFAULT
	closemessage
	setvar VAR_0x8004, 0
	special DittoShowUnownWord
	waitstate
	releaseall
	end

RuinsOfAlphKabutoChamber_WallPatternRight::
	goto_if_set FLAG_JOHTO_A2_OPENED_KABUTO_WALL, RuinsOfAlphKabutoChamber_WallHole
	goto RuinsOfAlphKabutoChamber_WallPatternLeft

RuinsOfAlphKabutoChamber_WallHole::
	msgbox RuinsOfAlphKabutoChamber_Text_WallHole, MSGBOX_SIGN
	end

RuinsOfAlphKabutoChamber_Text_Panels:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "Sliding panels are set in the wall.$"

RuinsOfAlphKabutoChamber_Text_PanelsDone:
	@ Project Ditto: NEW LINE for Sasha's review
	.string "The panels show a finished picture.$"

RuinsOfAlphKabutoChamber_Text_Patterns:
	.string "Patterns appeared on the walls…$"

RuinsOfAlphKabutoChamber_Text_WallHole:
	.string "There's a big hole in the wall!$"


@ ---- Area 2: the chamber's scientist (Crystal RuinsOfAlphKabutoChamberScientistScript; "all UNOWN caught" not ported,
@ Emerald's Pokedex does not count kinds).
RuinsOfAlphKabutoChamber_ScientistScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_OPENED_KABUTO_WALL, RuinsOfAlphKabutoChamber_ScientistHole
	goto_if_unset FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE, RuinsOfAlphKabutoChamber_ScientistCryptic
	msgbox RuinsOfAlphKabutoChamber_Text_Tremor, MSGBOX_DEFAULT
RuinsOfAlphKabutoChamber_ScientistCryptic::
	msgbox RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberScientistCrypticText, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_NORTH
	release
	end

RuinsOfAlphKabutoChamber_ScientistHole::
	msgbox RuinsOfAlphKabutoChamber_Text_ScientistHole, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphKabutoChamber_Text_Tremor:
	.string "That tremor was pretty scary!\p"
	.string "But I'm more concerned about this wall\n"
	.string "here…$"

RuinsOfAlphKabutoChamber_Text_ScientistHole:
	.string "Ah! Here's another huge hole!\p"
	.string "It's big enough to go through!$"

RuinsOfAlphKabutoChamber_Text_RuinsOfAlphKabutoChamberScientistCrypticText:
	.string "Recently, strange, cryptic patterns\n"
	.string "have appeared.\p"
	.string "It's odd. They weren't here a little\n"
	.string "while ago…\p"
	.string "You should take a look at the walls.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphKabutoChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberCheckWallScene, SCENE_RUINSOFALPHKABUTOCHAMBER_CHECK_WALL
@ Crystal scene script not ported (story state): RuinsOfAlphKabutoChamberNoopScene, SCENE_RUINSOFALPHKABUTOCHAMBER_NOOP
@ Crystal map callback not ported: MAPCALLBACK_TILES, RuinsOfAlphKabutoChamberHiddenDoorsCallback

RuinsOfAlphKabutoChamber_ReceptionistScript::
	msgbox RuinsOfAlphKabutoChamber_ReceptionistText, MSGBOX_NPC
	end

RuinsOfAlphKabutoChamber_AncientReplica::
	msgbox RuinsOfAlphKabutoChamber_AncientReplicaText, MSGBOX_SIGN
	end

RuinsOfAlphKabutoChamber_DescriptionSign::
	msgbox RuinsOfAlphKabutoChamber_DescriptionText, MSGBOX_SIGN
	end

RuinsOfAlphKabutoChamber_ReceptionistText:
	.string "Welcome to this chamber.\p"
	.string "There are sliding panels that depict a\n"
	.string "POKéMON drawn by the ancients.\p"
	.string "Slide the panels around to form the\n"
	.string "picture.\p"
	.string "To the right is a description of the\n"
	.string "POKéMON.\p"
	.string "Scientists in the back are examining\n"
	.string "some newly found patterns.$"

RuinsOfAlphKabutoChamber_AncientReplicaText:
	.string "It's a replica of an ancient POKéMON.$"

RuinsOfAlphKabutoChamber_DescriptionText:
	.string "A POKéMON that hid on the sea floor.\p"
	.string "Eyes on its back scanned the area.$"
@ END ditto:import_crystal_events
