
@ ---- Area 2 hand scripts (Project Ditto). Crystal starts this scene when the player falls in from a solved puzzle
@ chamber. The puzzles are not built (their panels stay stubs), so the scene runs on the first visit instead, whichever
@ way the player gets in. It sets Crystal's EVENT_MADE_UNOWN_APPEAR_IN_RUINS and shows the tourists.
RuinsOfAlphInnerChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphInnerChamber_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RuinsOfAlphInnerChamber_OnFrame
	.byte 0

RuinsOfAlphInnerChamber_OnTransition::
	goto_if_set FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphInnerChamber_OnTransition_Done
	clearflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_INNER_CHAMBER_TOURISTS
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
