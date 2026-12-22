VictoryRoad_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VictoryRoad_1F_OnTransition
	.byte 0

VictoryRoad_1F_OnTransition:
@ Project Ditto: the rival waits out of sight in the last passage until the trigger below the exit
	setflag FLAG_TEMP_11
	call Common_EventScript_SetupRivalGfxId
	call_if_set FLAG_DITTO_BEAT_RIVAL_VICTORY_ROAD, VictoryRoad_1F_EventScript_RivalDone
	call_if_set FLAG_SYS_GAME_CLEAR, VictoryRoad_1F_EventScript_RivalDone
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 1, VictoryRoad_1F_EventScript_SetEntranceWallyPos1
	call_if_eq VAR_VICTORY_ROAD_1F_STATE, 2, VictoryRoad_1F_EventScript_SetEntranceWallyPos2
	end

VictoryRoad_1F_EventScript_SetEntranceWallyPos1::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 2, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_SetEntranceWallyPos2::
	setobjectxyperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, 3, 24
	setobjectmovementtype LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, MOVEMENT_TYPE_FACE_DOWN
	return

VictoryRoad_1F_EventScript_RivalDone::
	setvar VAR_TEMP_1, 1
	return

@ Project Ditto: the Hoenn rival's last battle, after WALLY's (design.md, 2026-12-22). VAR_0x8008 is
@ which of the three tiles across the passage the player is on. Losing is an ordinary blackout and
@ the trigger is still armed on the way back.
VictoryRoad_1F_EventScript_RivalTrigger0::
	lockall
	setvar VAR_0x8008, 0
	goto VictoryRoad_1F_EventScript_RivalFinal

VictoryRoad_1F_EventScript_RivalTrigger1::
	lockall
	setvar VAR_0x8008, 1
	goto VictoryRoad_1F_EventScript_RivalFinal

VictoryRoad_1F_EventScript_RivalTrigger2::
	lockall
	setvar VAR_0x8008, 2
	goto VictoryRoad_1F_EventScript_RivalFinal

VictoryRoad_1F_EventScript_RivalFinal::
	addobject LOCALID_VICTORY_ROAD_RIVAL
	turnobject LOCALID_PLAYER, DIR_NORTH
	checkplayergender
	call_if_eq VAR_RESULT, MALE, VictoryRoad_1F_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, VictoryRoad_1F_EventScript_PlayBrendanMusic
	applymovement LOCALID_VICTORY_ROAD_RIVAL, VictoryRoad_1F_Movement_RivalDown
	waitmovement 0
	call_if_eq VAR_0x8008, 0, VictoryRoad_1F_EventScript_RivalLeft
	call_if_eq VAR_0x8008, 2, VictoryRoad_1F_EventScript_RivalRight
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, VictoryRoad_1F_EventScript_BrendanFinal
@ Project Ditto: NEW LINE for Sasha's review
	msgbox VictoryRoad_1F_Text_MayFinal, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, VictoryRoad_1F_EventScript_MayTreecko
	case 1, VictoryRoad_1F_EventScript_MayTorchic
	trainerbattle_no_intro TRAINER_DITTO_MAY_FINAL_MUDKIP, VictoryRoad_1F_Text_MayFinalDefeat
	goto VictoryRoad_1F_EventScript_MayFinalAfter

VictoryRoad_1F_EventScript_MayTreecko::
	trainerbattle_no_intro TRAINER_DITTO_MAY_FINAL_TREECKO, VictoryRoad_1F_Text_MayFinalDefeat
	goto VictoryRoad_1F_EventScript_MayFinalAfter

VictoryRoad_1F_EventScript_MayTorchic::
	trainerbattle_no_intro TRAINER_DITTO_MAY_FINAL_TORCHIC, VictoryRoad_1F_Text_MayFinalDefeat
	goto VictoryRoad_1F_EventScript_MayFinalAfter

VictoryRoad_1F_EventScript_MayFinalAfter::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox VictoryRoad_1F_Text_MayFinalAfter, MSGBOX_DEFAULT
	goto VictoryRoad_1F_EventScript_RivalLeaves

VictoryRoad_1F_EventScript_BrendanFinal::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox VictoryRoad_1F_Text_BrendanFinal, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, VictoryRoad_1F_EventScript_BrendanTreecko
	case 1, VictoryRoad_1F_EventScript_BrendanTorchic
	trainerbattle_no_intro TRAINER_DITTO_BRENDAN_FINAL_MUDKIP, VictoryRoad_1F_Text_BrendanFinalDefeat
	goto VictoryRoad_1F_EventScript_BrendanFinalAfter

VictoryRoad_1F_EventScript_BrendanTreecko::
	trainerbattle_no_intro TRAINER_DITTO_BRENDAN_FINAL_TREECKO, VictoryRoad_1F_Text_BrendanFinalDefeat
	goto VictoryRoad_1F_EventScript_BrendanFinalAfter

VictoryRoad_1F_EventScript_BrendanTorchic::
	trainerbattle_no_intro TRAINER_DITTO_BRENDAN_FINAL_TORCHIC, VictoryRoad_1F_Text_BrendanFinalDefeat
	goto VictoryRoad_1F_EventScript_BrendanFinalAfter

VictoryRoad_1F_EventScript_BrendanFinalAfter::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox VictoryRoad_1F_Text_BrendanFinalAfter, MSGBOX_DEFAULT
	goto VictoryRoad_1F_EventScript_RivalLeaves

VictoryRoad_1F_EventScript_RivalLeaves::
	setflag FLAG_DITTO_BEAT_RIVAL_VICTORY_ROAD
	setvar VAR_TEMP_1, 1
	closemessage
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_VICTORY_ROAD_RIVAL
	fadescreen FADE_FROM_BLACK
	fadedefaultbgm
	releaseall
	end

VictoryRoad_1F_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

VictoryRoad_1F_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

VictoryRoad_1F_EventScript_RivalLeft::
	applymovement LOCALID_VICTORY_ROAD_RIVAL, VictoryRoad_1F_Movement_RivalLeft
	waitmovement 0
	return

VictoryRoad_1F_EventScript_RivalRight::
	applymovement LOCALID_VICTORY_ROAD_RIVAL, VictoryRoad_1F_Movement_RivalRight
	waitmovement 0
	return

VictoryRoad_1F_Movement_RivalDown:
	walk_down
	walk_down
	step_end

VictoryRoad_1F_Movement_RivalLeft:
	walk_left
	walk_in_place_faster_down
	step_end

VictoryRoad_1F_Movement_RivalRight:
	walk_right
	walk_in_place_faster_down
	step_end

VictoryRoad_1F_Text_MayFinal:
	.string "MAY: {PLAYER}!\n"
	.string "I knew you'd come through here.\p"
	.string "All those places you went… I heard\n"
	.string "about every one of them, you know?\p"
	.string "I was busy filling my POKéDEX, but I\n"
	.string "was training, too!\p"
	.string "The POKéMON LEAGUE is just ahead.\n"
	.string "Before you go, battle me one last time!$"

VictoryRoad_1F_Text_MayFinalDefeat:
	.string "Aww… You're still a step ahead!$"

VictoryRoad_1F_Text_MayFinalAfter:
	.string "MAY: You know, I'm not even upset.\p"
	.string "The first time we battled, you'd only\n"
	.string "just gotten your POKéMON.\p"
	.string "Now look at you!\p"
	.string "Go on, {PLAYER}. Show them what a\n"
	.string "kid from LITTLEROOT can do!$"

VictoryRoad_1F_Text_BrendanFinal:
	.string "BRENDAN: Hey, {PLAYER}.\n"
	.string "I figured you'd come this way.\p"
	.string "You've been all over the place.\n"
	.string "Me, I stuck with my fieldwork…\p"
	.string "But I didn't slack off on training.\p"
	.string "The POKéMON LEAGUE is right up ahead.\n"
	.string "Let's have one more battle first!$"

VictoryRoad_1F_Text_BrendanFinalDefeat:
	.string "…Huh. You're really something.$"

VictoryRoad_1F_Text_BrendanFinalAfter:
	.string "BRENDAN: I gave it everything I had.\p"
	.string "When you first showed up, I thought\n"
	.string "I'd be the one showing you the ropes.\p"
	.string "Go on, {PLAYER}.\n"
	.string "Don't you dare lose in there!$"

VictoryRoad_1F_EventScript_WallyBattleTrigger1::
	lockall
	setvar VAR_0x8008, 1
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applywaitmovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer1
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyBattleTrigger2::
	lockall
	setvar VAR_0x8008, 2
	addobject LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	applywaitmovement LOCALID_VICTORY_ROAD_ENTRANCE_WALLY, VictoryRoad_1F_Movement_WallyApproachPlayer2
	goto VictoryRoad_1F_EventScript_WallyEntranceBattle
	end

VictoryRoad_1F_EventScript_WallyEntranceBattle::
	applywaitmovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	msgbox VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_VR_1, VictoryRoad_1F_Text_WallyEntranceDefeat
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_VICTORY_ROAD_ENTRANCE_WALLY
	copyobjectxytoperm LOCALID_VICTORY_ROAD_ENTRANCE_WALLY
	setflag FLAG_DEFEATED_WALLY_VICTORY_ROAD
	copyvar VAR_VICTORY_ROAD_1F_STATE, VAR_0x8008
	releaseall
	end

VictoryRoad_1F_Movement_WallyApproachPlayer1:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

VictoryRoad_1F_Movement_WallyApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

@ This Wally appears near the entrance once his battle is triggered and remains there until the Hall of Fame is entered
VictoryRoad_1F_EventScript_EntranceWally::
	msgbox VictoryRoad_1F_Text_WallyPostEntranceBattle, MSGBOX_NPC
	end

@ This Wally appears and remains at the exit after the Hall of Fame is entered
VictoryRoad_1F_EventScript_ExitWally::
	trainerbattle_single TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, VictoryRoad_1F_EventScript_RematchWally
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_RematchWally::
	trainerbattle_rematch TRAINER_WALLY_VR_2, VictoryRoad_1F_Text_WallyIntro, VictoryRoad_1F_Text_WallyDefeat
	msgbox VictoryRoad_1F_Text_WallyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Edgar::
	trainerbattle_single TRAINER_EDGAR, VictoryRoad_1F_Text_EdgarIntro, VictoryRoad_1F_Text_EdgarDefeat
	msgbox VictoryRoad_1F_Text_EdgarPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Albert::
	trainerbattle_single TRAINER_ALBERT, VictoryRoad_1F_Text_AlbertIntro, VictoryRoad_1F_Text_AlbertDefeat
	msgbox VictoryRoad_1F_Text_AlbertPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Hope::
	trainerbattle_single TRAINER_HOPE, VictoryRoad_1F_Text_HopeIntro, VictoryRoad_1F_Text_HopeDefeat
	msgbox VictoryRoad_1F_Text_HopePostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Quincy::
	trainerbattle_single TRAINER_QUINCY, VictoryRoad_1F_Text_QuincyIntro, VictoryRoad_1F_Text_QuincyDefeat
	msgbox VictoryRoad_1F_Text_QuincyPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_EventScript_Katelynn::
	trainerbattle_single TRAINER_KATELYNN, VictoryRoad_1F_Text_KatelynnIntro, VictoryRoad_1F_Text_KatelynnDefeat
	msgbox VictoryRoad_1F_Text_KatelynnPostBattle, MSGBOX_AUTOCLOSE
	end

VictoryRoad_1F_Text_WallyNotGoingToLoseAnymore:
	.string "WALLY: Hi! {PLAYER}!\p"
	.string "I bet you're surprised to see me here!\p"
	.string "I made it all the way here, and it's\n"
	.string "all thanks to you!\p"
	.string "{PLAYER}, losing to you that time\n"
	.string "made me stronger!\p"
	.string "But I'm not going to lose anymore!\p"
	.string "I'm going to win! For the POKéMON who\n"
	.string "gave me courage and strength!\p"
	.string "Okay… Here I come!$"

VictoryRoad_1F_Text_WallyEntranceDefeat:
	.string "Wow!\n"
	.string "{PLAYER}, you are strong, after all!$"

VictoryRoad_1F_Text_WallyPostEntranceBattle:
	.string "WALLY: I couldn't beat you today,\n"
	.string "{PLAYER}, but one of these days, I'll\l"
	.string "catch up to you!$"

VictoryRoad_1F_Text_WallyIntro:
	.string "WALLY: Hi! {PLAYER}!\p"
	.string "I've gotten stronger since that last\n"
	.string "time! I wanted to show you, {PLAYER}!\p"
	.string "Okay… Here I come!$"

VictoryRoad_1F_Text_WallyDefeat:
	.string "Wow!\n"
	.string "{PLAYER}, you are strong, after all!$"

VictoryRoad_1F_Text_WallyPostBattle:
	.string "WALLY: I couldn't beat you this time,\n"
	.string "too… But one of these days, {PLAYER},\l"
	.string "I'm going to catch up to you…\p"
	.string "And challenge the POKéMON LEAGUE!$"

VictoryRoad_1F_Text_EdgarIntro:
	.string "I've made it this far a couple times,\n"
	.string "but the last stretch is so long…$"

VictoryRoad_1F_Text_EdgarDefeat:
	.string "My dream ends here again…$"

VictoryRoad_1F_Text_EdgarPostBattle:
	.string "You've made it this far. Keep the\n"
	.string "momentum going and become the\l"
	.string "CHAMPION! If anyone can, it's you!$"

VictoryRoad_1F_Text_AlbertIntro:
	.string "I didn't come all this way to lose now.\n"
	.string "That possibility doesn't exist!$"

VictoryRoad_1F_Text_AlbertDefeat:
	.string "Impossible…\n"
	.string "I lost?$"

VictoryRoad_1F_Text_AlbertPostBattle:
	.string "I lost here…\p"
	.string "That means I lack the qualifications\n"
	.string "to become the CHAMPION…$"

VictoryRoad_1F_Text_HopeIntro:
	.string "This seemingly infinite and harsh road\n"
	.string "lives up to its name of VICTORY.$"

VictoryRoad_1F_Text_HopeDefeat:
	.string "Your battle style is fantastic…$"

VictoryRoad_1F_Text_HopePostBattle:
	.string "You seem to have the potential for\n"
	.string "becoming the CHAMPION.$"

VictoryRoad_1F_Text_QuincyIntro:
	.string "What is the VICTORY ROAD?\n"
	.string "I'll tell you if you win!$"

VictoryRoad_1F_Text_QuincyDefeat:
	.string "Okay!\n"
	.string "Well done!$"

VictoryRoad_1F_Text_QuincyPostBattle:
	.string "Getting through here safely--that's\n"
	.string "the final test for any TRAINER aiming\l"
	.string "to become the POKéMON CHAMPION.\p"
	.string "That's why it's called the VICTORY\n"
	.string "ROAD.$"

VictoryRoad_1F_Text_KatelynnIntro:
	.string "I have nothing to say to anyone\n"
	.string "that's come this far. Come on!$"

VictoryRoad_1F_Text_KatelynnDefeat:
	.string "This is a disgrace…$"

VictoryRoad_1F_Text_KatelynnPostBattle:
	.string "Humph, go right on ahead.\n"
	.string "See if I care.$"
