@ ---- Area 9: the GS BALL (Crystal's GSBallSceneLeft/Right). Crystal's Mobile Adapter condition is replaced by
@ Project Ditto's: it arrives once the Radio Tower is cleared. The receptionist is hand-placed and hidden.
GoldenrodPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodPokecenter1F_OnTransition
	.byte 0

GoldenrodPokecenter1F_OnTransition:
	setrespawn HEAL_LOCATION_JOHTO_GOLDENROD_CITY
	setflag FLAG_TEMP_1
	@ The door's trigger is armed only when the BALL is due: a trigger that runs and does nothing on an
	@ arrow-warp tile would keep the player from leaving.
	goto_if_unset FLAG_JOHTO_STORY_RADIO_TOWER_CLEARED, GoldenrodPokecenter1F_OnTransition_Done
	goto_if_ne VAR_JOHTO_CELEBI_CHAIN, 0, GoldenrodPokecenter1F_OnTransition_Done
	setvar VAR_TEMP_1, 1
GoldenrodPokecenter1F_OnTransition_Done:
	end

GoldenrodPokecenter1F_GsBallLadyScript::
	end

GoldenrodPokecenter1F_GsBallLeft::
	setvar VAR_TEMP_2, 0
	goto GoldenrodPokecenter1F_GsBall
	end

GoldenrodPokecenter1F_GsBallRight::
	setvar VAR_TEMP_2, 1
	goto GoldenrodPokecenter1F_GsBall
	end

GoldenrodPokecenter1F_GsBall::
	setvar VAR_TEMP_1, 0  @ once per visit: with a full BAG it is offered again next time
	lockall
	playse SE_EXIT
	clearflag FLAG_TEMP_1
	addobject LOCALID_GOLDENROD_GS_BALL_LADY
	playbgm MUS_GSC_SHOW_ME_AROUND, FALSE
	call_if_eq VAR_TEMP_2, 0, GoldenrodPokecenter1F_GsBallApproachLeft
	call_if_eq VAR_TEMP_2, 1, GoldenrodPokecenter1F_GsBallApproachRight
	applymovement OBJ_EVENT_ID_PLAYER, GoldenrodPokecenter1F_Movement_FaceUp
	waitmovement 0
	msgbox GoldenrodPokecenter1F_Text_GsBallAccept, MSGBOX_DEFAULT
	checkitemspace ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, GoldenrodPokecenter1F_GsBallNoRoom
	giveitem ITEM_GS_BALL
	setvar VAR_JOHTO_CELEBI_CHAIN, 1
	msgbox GoldenrodPokecenter1F_Text_GsBallComeAgain, MSGBOX_DEFAULT
	goto GoldenrodPokecenter1F_GsBallLeave
	end

GoldenrodPokecenter1F_GsBallNoRoom::
	msgbox GoldenrodPokecenter1F_Text_GsBallNoRoom, MSGBOX_DEFAULT
	goto GoldenrodPokecenter1F_GsBallLeave
	end

GoldenrodPokecenter1F_GsBallLeave::
	closemessage
	call_if_eq VAR_TEMP_2, 0, GoldenrodPokecenter1F_GsBallExitLeft
	call_if_eq VAR_TEMP_2, 1, GoldenrodPokecenter1F_GsBallExitRight
	removeobject LOCALID_GOLDENROD_GS_BALL_LADY
	playse SE_EXIT
	fadedefaultbgm
	releaseall
	end

GoldenrodPokecenter1F_GsBallApproachLeft::
	applymovement LOCALID_GOLDENROD_GS_BALL_LADY, GoldenrodPokecenter1F_Movement_ApproachLeft
	waitmovement 0
	return

GoldenrodPokecenter1F_GsBallApproachRight::
	applymovement LOCALID_GOLDENROD_GS_BALL_LADY, GoldenrodPokecenter1F_Movement_ApproachRight
	waitmovement 0
	return

GoldenrodPokecenter1F_GsBallExitLeft::
	applymovement LOCALID_GOLDENROD_GS_BALL_LADY, GoldenrodPokecenter1F_Movement_ExitLeft
	waitmovement 0
	return

GoldenrodPokecenter1F_GsBallExitRight::
	applymovement LOCALID_GOLDENROD_GS_BALL_LADY, GoldenrodPokecenter1F_Movement_ExitRight
	waitmovement 0
	return

GoldenrodPokecenter1F_Movement_FaceUp:
	face_up
	step_end

GoldenrodPokecenter1F_Movement_ApproachLeft:
	walk_up
	walk_right
	walk_right
	walk_right
	face_down
	step_end

GoldenrodPokecenter1F_Movement_ApproachRight:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	face_down
	step_end

GoldenrodPokecenter1F_Movement_ExitLeft:
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

GoldenrodPokecenter1F_Movement_ExitRight:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

GoldenrodPokecenter1F_Text_GsBallAccept:
	.string "{PLAYER}, isn't it?\p"
	.string "Congratulations!\p"
	.string "As a special deal, a GS BALL has been\n"
	.string "sent just for you!\p"
	.string "Please accept it!$"

GoldenrodPokecenter1F_Text_GsBallComeAgain:
	.string "Please do come again!$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodPokecenter1F_Text_GsBallNoRoom:
	.string "Your BAG is full. I will hold on to it\n"
	.string "until you have room.$"

@ Project Ditto: Crystal asks for EON MAIL, which this game does not have, so there is no trade.
GoldenrodPokecenter1F_PokefanF::
	msgbox GoldenrodPokecenter1F_Text_PokefanF, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodPokecenter1F_Text_PokefanF:
	.string "Oh my, your BAG looks so heavy!\p"
	.string "My daughter wanted some EON MAIL, but\n"
	.string "it can't be found anywhere these days.$"

@ Crystal assigns this object's script at run time (cutscene only); nothing to talk to.
GoldenrodPokecenter1F_ObjectEvent::
	end

GoldenrodPokecenter1F_GameboyKidScript::
	msgbox GoldenrodPokecenter1F_Text_GameboyKid, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodPokecenter1F_Text_GameboyKid:
	.string "The lady at the counter sets up link\n"
	.string "battles by Game Link cable.\p"
	.string "I've been practicing for weeks. I can't\n"
	.string "afford to lose!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodPokecenter1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal trigger not placed: (3, 7) SCENE_GOLDENRODPOKECENTER1F_GS_BALL -> GoldenrodPokecenter1F_GSBallSceneLeft
@ Crystal trigger not placed: (4, 7) SCENE_GOLDENRODPOKECENTER1F_GS_BALL -> GoldenrodPokecenter1F_GSBallSceneRight

GoldenrodPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_GOLDENROD_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

GoldenrodPokecenter1F_LassScript::
	msgbox GoldenrodPokecenter1F_LassText, MSGBOX_NPC
	end

GoldenrodPokecenter1F_LassText:
	.string "A higher level POKéMON doesn't always\n"
	.string "win.\p"
	.string "After all, it may have a type\n"
	.string "disadvantage.\p"
	.string "I don't think there is a single POKéMON\n"
	.string "that is the toughest.$"
@ END ditto:import_crystal_events
