
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order.
.set RuinsOfAlphOutside_Obj_Scientist, 2
.set RuinsOfAlphOutside_Obj_Youngster3, 5

RuinsOfAlphOutside_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RuinsOfAlphOutside_OnTransition
	.byte 0

@ Crystal's RuinsOfAlphOutsideScientistCallback: once the Inner Chamber's strange presence has been met (and the Unown
@ Dex scene not yet done) the scientist waits at (11,15). Crystal also wants three kinds of UNOWN caught; Emerald's
@ Pokedex cannot count kinds (see the report), so only the chamber scene is required.
RuinsOfAlphOutside_OnTransition::
	goto_if_set FLAG_JOHTO_A2_GOT_UNOWN_DEX, RuinsOfAlphOutside_OnTransition_NoScientist
	goto_if_unset FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphOutside_OnTransition_NoScientist
	clearflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_OUTSIDE_SCIENTIST
	end

RuinsOfAlphOutside_OnTransition_NoScientist::
	setflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_OUTSIDE_SCIENTIST
	end

RuinsOfAlphOutside_ScientistScene1::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_JOHTO_A2_GOT_UNOWN_DEX, RuinsOfAlphOutside_ScientistScene_None
	goto_if_unset FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphOutside_ScientistScene_None
	lockall
	applymovement RuinsOfAlphOutside_Obj_Scientist, Common_Movement_FaceUp
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	setvar VAR_0x8004, 1
	goto RuinsOfAlphOutside_ScientistSceneContinue

RuinsOfAlphOutside_ScientistScene2::
	setvar VAR_TEMP_0, 1
	goto_if_set FLAG_JOHTO_A2_GOT_UNOWN_DEX, RuinsOfAlphOutside_ScientistScene_None
	goto_if_unset FLAG_JOHTO_A2_MADE_UNOWN_APPEAR, RuinsOfAlphOutside_ScientistScene_None
	lockall
	applymovement RuinsOfAlphOutside_Obj_Scientist, Common_Movement_FaceLeft
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	setvar VAR_0x8004, 2
	goto RuinsOfAlphOutside_ScientistSceneContinue

RuinsOfAlphOutside_ScientistScene_None::
	end

RuinsOfAlphOutside_ScientistScript::
	lockall
	faceplayer
	setvar VAR_0x8004, 0
	@ which side he was spoken to from decides how the two of them set off
	call_if_eq VAR_FACING, DIR_SOUTH, RuinsOfAlphOutside_FromAbove
	call_if_eq VAR_FACING, DIR_EAST, RuinsOfAlphOutside_FromLeft
	call_if_eq VAR_FACING, DIR_WEST, RuinsOfAlphOutside_FromRight
RuinsOfAlphOutside_ScientistSceneContinue::
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphOutsideScientistText, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_JOHTO_A2_MET_RUINS_SCIENTIST
	playbgm MUS_GSC_SHOW_ME_AROUND, FALSE
	@ the scientist leads, the player follows one step behind (Crystal's `follow`)
	goto_if_eq VAR_0x8004, 3, RuinsOfAlphOutside_Follow3
	applymovement RuinsOfAlphOutside_Obj_Scientist, RuinsOfAlphOutside_Movement_ScientistWalksToLab
	goto_if_eq VAR_0x8004, 1, RuinsOfAlphOutside_Follow1
	goto_if_eq VAR_0x8004, 2, RuinsOfAlphOutside_Follow2
	goto RuinsOfAlphOutside_Follow0

RuinsOfAlphOutside_FromAbove::
	setvar VAR_0x8004, 1
	return

RuinsOfAlphOutside_FromLeft::
	setvar VAR_0x8004, 2
	return

RuinsOfAlphOutside_FromRight::
	setvar VAR_0x8004, 3
	return

@ Spoken to from the east, the player stands on his road: he goes round by the north and the player falls in behind.
@ (Crystal walks him straight through.)
RuinsOfAlphOutside_Follow3::
	applymovement RuinsOfAlphOutside_Obj_Scientist, RuinsOfAlphOutside_Movement_ScientistGoesRound
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutside_Movement_PlayerFollowsFromRight
	goto RuinsOfAlphOutside_FollowDone

RuinsOfAlphOutside_Follow1::
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutside_Movement_PlayerFollowsFromAbove
	goto RuinsOfAlphOutside_FollowDone

RuinsOfAlphOutside_Follow2::
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutside_Movement_PlayerFollowsFromLeft
	goto RuinsOfAlphOutside_FollowDone

RuinsOfAlphOutside_Follow0::
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutside_Movement_PlayerFollowsFromBelow
RuinsOfAlphOutside_FollowDone::
	waitmovement 0
	removeobject RuinsOfAlphOutside_Obj_Scientist
	setflag FLAG_JOHTO_HIDE_RUINS_OF_ALPH_OUTSIDE_SCIENTIST
	applymovement OBJ_EVENT_ID_PLAYER, RuinsOfAlphOutside_Movement_StepUp
	waitmovement 0
	setvar VAR_JOHTO_A2_RUINS_SCENE, 1
	warp MAP_RUINS_OF_ALPH_RESEARCH_CENTER, 2, 7
	waitstate
	releaseall
	end

@ Scientist: (11,15) -> RIGHT x4, UP x2, RIGHT x2, UP x2 -> the lab door (17,11).
RuinsOfAlphOutside_Movement_ScientistWalksToLab:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

@ The player's trail: first into the scientist's tile, one step behind from there. (The delay lets the scientist leave.)
@ (11,15) -> UP, RIGHT x4, UP, RIGHT x2, UP x2 -> (17,11)
RuinsOfAlphOutside_Movement_ScientistGoesRound:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

RuinsOfAlphOutside_Movement_PlayerFollowsFromRight:
	delay_16
	walk_left
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

RuinsOfAlphOutside_Movement_PlayerFollowsFromAbove:
	delay_16
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

RuinsOfAlphOutside_Movement_PlayerFollowsFromLeft:
	delay_16
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

RuinsOfAlphOutside_Movement_PlayerFollowsFromBelow:
	delay_16
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_right
	walk_up
	step_end

@ Crystal's tourist fisherman: shows once the strange presence has been met (Crystal clears his hide flag then).
RuinsOfAlphOutside_FisherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_TALKED_TO_RUINS_COWARD, RuinsOfAlphOutside_FisherScript_Next
	setflag FLAG_JOHTO_A2_TALKED_TO_RUINS_COWARD
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphOutsideFisherText1, MSGBOX_DEFAULT
RuinsOfAlphOutside_FisherScript_Next::
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphOutsideFisherText2, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphOutside_Youngster2Script::
	lock
	faceplayer
	msgbox RuinsOfAlphOutside_Text_RuinsOfAlphOutsideYoungster2Text, MSGBOX_DEFAULT
	applymovement RuinsOfAlphOutside_Obj_Youngster3, Common_Movement_FaceUp
	waitmovement 0
	release
	end

RuinsOfAlphOutside_Movement_StepUp:
	walk_up
	step_end

@ Project Ditto: NEW LINE for Sasha's review
RuinsOfAlphOutside_Text_RuinsOfAlphOutsideScientistText:
	.string "Hm? That's a POKéDEX, isn't it? May I\n"
	.string "see it?\p"
	.string "There are so many kinds of POKéMON.\p"
	.string "Hm? What's this?\p"
	.string "What is this POKéMON?\p"
	.string "It looks like the strange writing on the\n"
	.string "walls of the RUINS.\p"
	.string "If those drawings are really POKéMON,\n"
	.string "there should be many more.\p"
	.string "I know! Bring that POKéDEX to the lab.\n"
	.string "Follow me.$"

RuinsOfAlphOutside_Text_RuinsOfAlphOutsideFisherText1:
	.string "While exploring the RUINS, we suddenly\n"
	.string "noticed an odd presence.\p"
	.string "We all got scared and ran away.\p"
	.string "You should be careful too.$"

RuinsOfAlphOutside_Text_RuinsOfAlphOutsideFisherText2:
	.string "The RUINS hide a huge secret!\p"
	.string "…I think…$"

RuinsOfAlphOutside_Text_RuinsOfAlphOutsideYoungster2Text:
	.string "A… H… E… A… D… Hmm…\p"
	.string "What?\p"
	.string "I'm decoding this message!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for RuinsOfAlphOutside, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): RuinsOfAlphOutsideNoop1Scene, SCENE_RUINSOFALPHOUTSIDE_NOOP
@ Crystal scene script not ported (story state): RuinsOfAlphOutsideNoop2Scene, SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, RuinsOfAlphOutsideScientistCallback
@ Crystal trigger not placed: (11, 14) SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX -> RuinsOfAlphOutsideScientistScene1
@ Crystal trigger not placed: (10, 15) SCENE_RUINSOFALPHOUTSIDE_GET_UNOWN_DEX -> RuinsOfAlphOutsideScientistScene2

RuinsOfAlphOutside_TrainerPsychicNathan::
	trainerbattle_single TRAINER_JOHTO_PSYCHIC_T_NATHAN, RuinsOfAlphOutside_PsychicNathanSeenText, RuinsOfAlphOutside_PsychicNathanBeatenText
	msgbox RuinsOfAlphOutside_PsychicNathanAfterBattleText, MSGBOX_AUTOCLOSE
	end

RuinsOfAlphOutside_Youngster1Script::
	lock
	faceplayer
	msgbox RuinsOfAlphOutside_Youngster1Text, MSGBOX_DEFAULT
	release
	end

RuinsOfAlphOutside_MysteryChamberSign::
	msgbox RuinsOfAlphOutside_MysteryChamberSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_RuinsOfAlphSign::
	msgbox RuinsOfAlphOutside_RuinsOfAlphSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_RuinsOfAlphResearchCenterSign::
	msgbox RuinsOfAlphOutside_RuinsOfAlphResearchCenterSignText, MSGBOX_SIGN
	end

RuinsOfAlphOutside_PsychicNathanSeenText:
	.string "Hmmm… This is a strange place.$"

RuinsOfAlphOutside_PsychicNathanBeatenText:
	.string "…$"

RuinsOfAlphOutside_PsychicNathanAfterBattleText:
	.string "I like thinking here.$"

RuinsOfAlphOutside_Youngster1Text:
	.string "There are many kinds of UNOWN, so we\n"
	.string "use them for our secret codes.$"

RuinsOfAlphOutside_MysteryChamberSignText:
	.string "MYSTERY STONE PANEL CHAMBER$"

RuinsOfAlphOutside_RuinsOfAlphSignText:
	.string "RUINS OF ALPH VISITORS WELCOME$"

RuinsOfAlphOutside_RuinsOfAlphResearchCenterSignText:
	.string "RUINS OF ALPH RESEARCH CENTER\n"
	.string "THE AUTHORITY ON THE RUINS OF ALPH$"
@ END ditto:import_crystal_events
