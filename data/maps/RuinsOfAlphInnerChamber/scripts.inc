
@ ---- Area 2 hand scripts (Project Ditto). As in Crystal, the scene runs once a puzzle has been solved (the player falls in
@ from the chamber). It sets Crystal's EVENT_MADE_UNOWN_APPEAR_IN_RUINS and shows the tourist outside.
RuinsOfAlphInnerChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphInnerChamber_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphInnerChamber_OnFrame
	.byte 0

RuinsOfAlphInnerChamber_OnTransition::
	goto_if_set FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphInnerChamber_OnTransition_Done
	goto_if_set FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE, RuinsOfAlphInnerChamber_OnTransition_Arm
	goto_if_set FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE, RuinsOfAlphInnerChamber_OnTransition_Arm
	goto_if_set FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE, RuinsOfAlphInnerChamber_OnTransition_Arm
	goto_if_set FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE, RuinsOfAlphInnerChamber_OnTransition_Arm
	end

RuinsOfAlphInnerChamber_OnTransition_Arm::
	setvar VAR_JOHTO_A2_RUINS_SCENE, 2
RuinsOfAlphInnerChamber_OnTransition_Done::
	end

RuinsOfAlphInnerChamber_OnFrame::
	map_script_2 VAR_JOHTO_A2_RUINS_SCENE, 2, RuinsOfAlphInnerChamber_StrangePresenceScript
	.2byte 0

RuinsOfAlphInnerChamber_StrangePresenceScript::
	lockall
	setvar VAR_JOHTO_A2_RUINS_SCENE, 0
	msgbox RuinsOfAlphInnerChamber_Text_RuinsOfAlphStrangePresenceText, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_A2_MADE_UNOWN_APPEAR
	clearflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_OUTSIDE_TOURIST_FISHER
	releaseall
	end

@ Project Ditto (Sasha, 2026-12-21): the fourth puzzle brings out the "!" and "?" UNOWN. Called by each chamber
@ as its puzzle is solved.
RuinsOfAlph_CheckAllPuzzles::
	goto_if_unset FLAG_JOHTO_A2_SOLVED_KABUTO_PUZZLE, RuinsOfAlph_CheckAllPuzzles_No
	goto_if_unset FLAG_JOHTO_A2_SOLVED_OMANYTE_PUZZLE, RuinsOfAlph_CheckAllPuzzles_No
	goto_if_unset FLAG_JOHTO_A2_SOLVED_AERODACTYL_PUZZLE, RuinsOfAlph_CheckAllPuzzles_No
	goto_if_unset FLAG_JOHTO_A2_SOLVED_HO_OH_PUZZLE, RuinsOfAlph_CheckAllPuzzles_No
	msgbox RuinsOfAlph_Text_AllPuzzlesSolved, MSGBOX_DEFAULT
	closemessage
RuinsOfAlph_CheckAllPuzzles_No::
	return

@ Project Ditto: NEW LINE for Sasha's review
RuinsOfAlph_Text_AllPuzzlesSolved:
	.string "Two new kinds of UNOWN are stirring\n"
	.string "in the RUINS!$"

RuinsOfAlphInnerChamber_Text_RuinsOfAlphStrangePresenceText:
	.string "There is a strange presence here…$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphInnerChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphInnerChamberNoopScene, SCENE_RUINSOFALPHINNERCHAMBER_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphInnerChamberStrangePresenceScene, SCENE_RUINSOFALPHINNERCHAMBER_STRANGE_PRESENCE

RuinsOfAlphInnerChamber_FisherScript::
	msgbox RuinsOfAlphInnerChamber_FisherText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_TeacherScript::
	msgbox RuinsOfAlphInnerChamber_TeacherText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_GrampsScript::
	msgbox RuinsOfAlphInnerChamber_GrampsText, MSGBOX_NPC
	end

RuinsOfAlphInnerChamber_Statue::
	msgbox RuinsOfAlphInnerChamber_StatueText, MSGBOX_SIGN
	end

RuinsOfAlphInnerChamber_FisherText:
	.string "This is a big room, but there's nothing\n"
	.string "here.$"

RuinsOfAlphInnerChamber_TeacherText:
	.string "This place has a mystical quality to it.\p"
	.string "It feels sort of ethereal even.$"

RuinsOfAlphInnerChamber_GrampsText:
	.string "Ancient buildings are often tombs of\n"
	.string "kings.\p"
	.string "Like the pyramids, for instance.$"

RuinsOfAlphInnerChamber_StatueText:
	.string "It's a replica of an ancient POKé MON.$"
@ END ditto:import_crystal_events
