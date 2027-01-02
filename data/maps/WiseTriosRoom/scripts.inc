@ Project Ditto: Crystal's Wise Trio. Before the CLEAR BELL (FLAG_JOHTO_STORY_GOT_CLEAR_BELL stands in for
@ checkitem CLEAR_BELL) three talkers stand here and the one at (7,5) pushes the player back from (7,4); once
@ the player has the bell (or Koji has let them through) they are replaced by three trainers, and beating Koji
@ opens the way. VAR_JOHTO_WISE_TRIO_SCENE: 0 = the push-back is armed, 1 = off.
WiseTriosRoom_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WiseTriosRoom_OnTransition
	.byte 0

WiseTriosRoom_OnTransition:
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_SUICUNE, WiseTriosRoom_NoWiseTrio
	goto_if_set FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE, WiseTriosRoom_WiseTrio2
	goto_if_set FLAG_JOHTO_STORY_GOT_CLEAR_BELL, WiseTriosRoom_WiseTrio2
	clearflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoom_WiseTrio2:
	setflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_1
	clearflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoom_NoWiseTrio:
	setflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_1
	setflag FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_2
	end

WiseTriosRoom_CannotEnterTinTower::
	goto_if_set FLAG_JOHTO_HIDE_WISE_TRIOS_ROOM_WISE_TRIO_1, WiseTriosRoom_CannotEnterTinTowerEnd
	lockall
	applymovement LOCALID_WISE_TRIOS_ROOM_SAGE3, Common_Movement_FaceUp
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_WISE_TRIOS_ROOM_SAGE3, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_WISE_TRIOS_ROOM_SAGE3, WiseTriosRoom_Movement_SageFollows
	applymovement LOCALID_PLAYER, WiseTriosRoom_Movement_SageBlocksPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	msgbox WiseTriosRoom_Text_BlocksExit, MSGBOX_DEFAULT
	applymovement LOCALID_WISE_TRIOS_ROOM_SAGE3, WiseTriosRoom_Movement_SageReturns
	waitmovement 0
	releaseall
WiseTriosRoom_CannotEnterTinTowerEnd:
	@ a coord event that does nothing must still release, or it fires again every frame and no input gets through
	releaseall
	end

WiseTriosRoom_TrainerSageKoji::
	trainerbattle_single TRAINER_JOHTO_SAGE_KOJI, WiseTriosRoom_SageKojiSeenText, WiseTriosRoom_SageKojiBeatenText, WiseTriosRoom_KojiBeaten
	goto_if_set FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE, WiseTriosRoom_KojiAllowsPassage
WiseTriosRoom_KojiBeaten::
	lockall
	delay 10
	applymovement LOCALID_WISE_TRIOS_ROOM_KOJI, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox WiseTriosRoom_SageKojiAfterBattleQuestionText, MSGBOX_DEFAULT
	msgbox WiseTriosRoom_Text_KojiSpeech, MSGBOX_DEFAULT
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 7, WiseTriosRoom_KojiStepsDown
	call_if_ne VAR_0x8004, 7, WiseTriosRoom_KojiStepsAside
	setflag FLAG_JOHTO_STORY_KOJI_ALLOWS_PASSAGE
	setvar VAR_JOHTO_WISE_TRIO_SCENE, 1
	releaseall
	end

WiseTriosRoom_KojiStepsAside:
	applymovement LOCALID_WISE_TRIOS_ROOM_KOJI, WiseTriosRoom_Movement_KojiAllowsPassage
	waitmovement 0
	applymovement LOCALID_WISE_TRIOS_ROOM_KOJI, Common_Movement_FaceUp
	waitmovement 0
	return

WiseTriosRoom_KojiStepsDown:
	applymovement LOCALID_WISE_TRIOS_ROOM_KOJI, WiseTriosRoom_Movement_KojiStepsDown
	waitmovement 0
	return

WiseTriosRoom_KojiAllowsPassage:
	msgbox WiseTriosRoom_Text_KojiFinal, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_Movement_SageBlocksPlayer:
	lock_facing_direction
	walk_left
	walk_left
	unlock_facing_direction
	step_end

@ a frame behind the player, into the tile the player has just left
WiseTriosRoom_Movement_SageFollows:
	delay_1
	walk_up
	walk_left
	step_end

WiseTriosRoom_Movement_SageReturns:
	walk_right
	walk_down
	walk_in_place_faster_left
	step_end

@ KOJI steps aside by the right; with the player standing there, only down
WiseTriosRoom_Movement_KojiStepsDown:
	walk_down
	walk_in_place_faster_up
	step_end

WiseTriosRoom_Movement_KojiAllowsPassage:
	walk_right
	walk_down
	step_end

WiseTriosRoom_Text_BlocksExit:
	.string "TIN TOWER may be entered by those\n"
	.string "bearing ECRUTEAK's GYM BADGE.\p"
	.string "However, now that SUICUNE, RAIKOU and\n"
	.string "ENTEI have arisen, I ask you to refrain\l"
	.string "from entering!$"

WiseTriosRoom_Text_KojiSpeech:
	.string "I see…\p"
	.string "We, the WISE TRIO, have been given the\n"
	.string "responsibility of protecting the\l"
	.string "legendary POKéMON. We are to allow\l"
	.string "passage only to those people who\l"
	.string "possess the power and soul of truth.\p"
	.string "Please, do go on and enter the TIN\n"
	.string "TOWER ahead.\p"
	.string "SUICUNE will put you to the test.$"

WiseTriosRoom_Text_KojiFinal:
	.string "Please, do go on.\p"
	.string "SUICUNE will put you to the test.$"

WiseTriosRoom_SageKojiSeenText:
	.string "Let me see your power!$"

WiseTriosRoom_SageKojiBeatenText:
	.string "Too strong! Why?$"

WiseTriosRoom_SageKojiAfterBattleQuestionText:
	.string "You… Are you the trainer who is awaited\n"
	.string "by the legendary POKéMON?$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for WiseTriosRoom, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): WiseTriosRoomNoop1Scene, SCENE_WISETRIOSROOM_SAGE_BLOCKS
@ Crystal scene script not ported (story state): WiseTriosRoomNoop2Scene, SCENE_WISETRIOSROOM_NOOP
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, WiseTriosRoomWiseTrioCallback
@ Crystal trigger not placed: (7, 4) SCENE_WISETRIOSROOM_SAGE_BLOCKS -> WiseTriosRoom_CannotEnterTinTowerScript

WiseTriosRoom_Sage1Script::
	msgbox WiseTriosRoom_Sage1Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage2Script::
	msgbox WiseTriosRoom_Sage2Text, MSGBOX_NPC
	end

WiseTriosRoom_Sage3Script::
	msgbox WiseTriosRoom_Sage3Text, MSGBOX_NPC
	end

WiseTriosRoom_TrainerSageGaku::
	trainerbattle_single TRAINER_JOHTO_SAGE_GAKU, WiseTriosRoom_SageGakuSeenText, WiseTriosRoom_SageGakuBeatenText
	msgbox WiseTriosRoom_SageGakuAfterBattleText, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_TrainerSageMasa::
	trainerbattle_single TRAINER_JOHTO_SAGE_MASA, WiseTriosRoom_SageMasaSeenText, WiseTriosRoom_SageMasaBeatenText
	msgbox WiseTriosRoom_SageMasaAfterBattleText, MSGBOX_AUTOCLOSE
	end

WiseTriosRoom_Sage1Text:
	.string "Astounding…\p"
	.string "SUICUNE, ENTEI and RAIKOU have arisen\n"
	.string "from their sleep…\p"
	.string "Is the legend coming true?$"

WiseTriosRoom_Sage2Text:
	.string "We train at the BURNED TOWER, but we've\n"
	.string "never heard of a hole opening up there\l"
	.string "before. It must have been deliberately\l"
	.string "made by someone.$"

WiseTriosRoom_Sage3Text:
	.string "We, the WISE TRIO, are the protectors\n"
	.string "of the legendary POKéMON.$"

WiseTriosRoom_SageGakuSeenText:
	.string "Legend has it that upon the emergence\n"
	.string "of a trainer who has the ability to\l"
	.string "touch the souls of POKéMON, a POKéMON\l"
	.string "will come forth to put that trainer to\l"
	.string "test at the TIN TOWER.\p"
	.string "The legend has come true!\p"
	.string "The legendary POKéMON SUICUNE has\n"
	.string "arrived!\p"
	.string "We, the WISE TRIO, shall test your\n"
	.string "worthiness to go inside!$"

WiseTriosRoom_SageGakuBeatenText:
	.string "Stronger than we thought? Perhaps…$"

WiseTriosRoom_SageGakuAfterBattleText:
	.string "Ah, so it is you who claim to have seen\n"
	.string "SUICUNE, ENTEI and RAIKOU while they\l"
	.string "slept?\p"
	.string "Unbelievable!\p"
	.string "Legend has it that they can't be seen\n"
	.string "while they sleep…$"

WiseTriosRoom_SageMasaSeenText:
	.string "Can you be trusted with the truth?\p"
	.string "I must ascertain your worthiness.$"

WiseTriosRoom_SageMasaBeatenText:
	.string "…I will tell you the truth…$"

WiseTriosRoom_SageMasaAfterBattleText:
	.string "In the past, there were two nine-tier\n"
	.string "towers here.\p"
	.string "The BRASS TOWER, which was said to\n"
	.string "awaken POKéMON, and the TIN TOWER,\l"
	.string "where POKéMON were said to rest.\p"
	.string "The view from the tops of the TOWERS\n"
	.string "must have been magnificent.\p"
	.string "At the time, an immense, silver-colored\n"
	.string "POKéMON was said to make its roost atop\l"
	.string "the BRASS TOWER.\p"
	.string "However…\p"
	.string "About 150 years ago, a lightning bolt\n"
	.string "struck one of the TOWERS.\p"
	.string "It was engulfed in flames that raged\n"
	.string "for three days.\p"
	.string "A sudden downpour finally put out the\n"
	.string "blaze.\p"
	.string "And that is how the BURNED TOWER came\n"
	.string "to be.$"
@ END ditto:import_crystal_events
