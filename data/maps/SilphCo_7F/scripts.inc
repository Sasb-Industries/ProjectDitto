@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 6). Card-key doors: the doors
@ not yet unlocked are closed when the floor loads (shared code in data/scripts/ditto_silph.inc).
SilphCo_7F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SilphCo_7F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SilphCo_7F_OnTransition
	.byte 0

SilphCo_7F_OnLoad::
	call_if_unset FLAG_KANTO_STORY_SILPH_7F_DOOR_1, SilphCo_EventScript_Close7F1
	call_if_unset FLAG_KANTO_STORY_SILPH_7F_DOOR_2, SilphCo_EventScript_Close7F2
	call_if_unset FLAG_KANTO_STORY_SILPH_7F_DOOR_3, SilphCo_EventScript_Close7F3
	end

SilphCo_7F_EventScript_Door1::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_7F_DOOR_1, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open7F1
	setflag FLAG_KANTO_STORY_SILPH_7F_DOOR_1
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_7F_EventScript_Door2::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_7F_DOOR_2, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open7F2
	setflag FLAG_KANTO_STORY_SILPH_7F_DOOR_2
	goto SilphCo_EventScript_DoorOpened
	end

SilphCo_7F_EventScript_Door3::
	lockall
	goto_if_set FLAG_KANTO_STORY_SILPH_7F_DOOR_3, SilphCo_EventScript_DoorAlreadyOpen
	goto_if_unset FLAG_KANTO_ITEM_SILPH_CO_5F_CARD_KEY, SilphCo_EventScript_NeedCardKey
	call SilphCo_EventScript_CardKeyOpensDoor
	call SilphCo_EventScript_Open7F3
	setflag FLAG_KANTO_STORY_SILPH_7F_DOOR_3
	goto SilphCo_EventScript_DoorOpened
	end

@ Workers who talk differently once SILPH is cleared (FireRed's VAR_MAP_SCENE_SILPH_CO_11F >= 1).
SilphCo_7F_EventScript_WorkerM1::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_7F_EventScript_WorkerM1RocketsGone
	msgbox SilphCo_7F_Text_RocketsAfterMasterBall
	release
	end

SilphCo_7F_EventScript_WorkerM2::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_7F_EventScript_WorkerM2RocketsGone
	msgbox SilphCo_7F_Text_BadIfTeamRocketTookOver
	release
	end

SilphCo_7F_EventScript_WorkerF::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_7F_EventScript_WorkerFRocketsGone
	msgbox SilphCo_7F_Text_ReallyDangerousHere
	release
	end

SilphCo_7F_EventScript_WorkerM1RocketsGone::
	msgbox SilphCo_7F_Text_CanceledMasterBallProject
	release
	end

SilphCo_7F_EventScript_WorkerM2RocketsGone::
	msgbox SilphCo_7F_Text_WowYouChasedOffTeamRocket
	release
	end

SilphCo_7F_EventScript_WorkerFRocketsGone::
	msgbox SilphCo_7F_Text_ThankYouSoMuch
	release
	end

SilphCo_7F_Text_RocketsAfterMasterBall:
	.string "TEAM ROCKET was after the MASTER\n"
	.string "BALL, which catches any POKéMON.$"

SilphCo_7F_Text_BadIfTeamRocketTookOver:
	.string "It would be bad if TEAM ROCKET\n"
	.string "took over SILPH or our POKéMON.$"

SilphCo_7F_Text_ReallyDangerousHere:
	.string "You!\n"
	.string "It's really dangerous here!\p"
	.string "You came to save me?\n"
	.string "You can't!$"

SilphCo_7F_Text_CanceledMasterBallProject:
	.string "We canceled the MASTER BALL\n"
	.string "project because of TEAM ROCKET.$"

SilphCo_7F_Text_WowYouChasedOffTeamRocket:
	.string "Wow!\p"
	.string "You chased off TEAM ROCKET all by\n"
	.string "yourself?$"

SilphCo_7F_Text_ThankYouSoMuch:
	.string "Thank you so much!$"

@ After SILPH is cleared the worker pacing left and right stands still (FireRed's SetObjRocketsGone).
SilphCo_7F_OnTransition::
	call_if_set FLAG_KANTO_STORY_SILPH_CLEARED, SilphCo_7F_EventScript_SetObjRocketsGone
	end

SilphCo_7F_EventScript_SetObjRocketsGone::
	setobjectmovementtype LOCALID_SILPH_CO_7F_WORKER_M2, MOVEMENT_TYPE_FACE_UP
	return

@ The rival waits at the top of the stairs. Both triggers fire while
@ VAR_KANTO_STORY_SILPH_7F_RIVAL is 0; once he has been beaten his object is gone.
SilphCo_7F_EventScript_RivalTriggerTop::
	lockall
	setvar VAR_TEMP_1, 0
	goto SilphCo_7F_EventScript_RivalScene
	end

SilphCo_7F_EventScript_RivalTriggerBottom::
	lockall
	setvar VAR_TEMP_1, 1
	goto SilphCo_7F_EventScript_RivalScene
	end

SilphCo_7F_EventScript_RivalScene::
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	applymovement LOCALID_SILPH_CO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_SILPH_CO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	msgbox SilphCo_7F_Text_RivalWhatKeptYou, MSGBOX_DEFAULT
	call_if_eq VAR_TEMP_1, 0, SilphCo_7F_EventScript_RivalApproachTop
	call_if_eq VAR_TEMP_1, 1, SilphCo_7F_EventScript_RivalApproachBottom
	msgbox SilphCo_7F_Text_RivalIntro, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_SILPH_CO_RIVAL
	@ VAR_KANTO_STARTER is the player's starter; the rival holds the one strong against it.
	call_if_eq VAR_KANTO_STARTER, 1, SilphCo_7F_EventScript_RivalCharmander
	call_if_eq VAR_KANTO_STARTER, 2, SilphCo_7F_EventScript_RivalBulbasaur
	call_if_eq VAR_KANTO_STARTER, 3, SilphCo_7F_EventScript_RivalSquirtle
	msgbox SilphCo_7F_Text_RivalPostBattle, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, FALSE
	call_if_eq VAR_TEMP_1, 0, SilphCo_7F_EventScript_RivalExitTop
	call_if_eq VAR_TEMP_1, 1, SilphCo_7F_EventScript_RivalExitBottom
	playse SE_WARP_IN
	fadedefaultbgm
	removeobject LOCALID_SILPH_CO_RIVAL
	waitse
	setvar VAR_KANTO_STORY_SILPH_7F_RIVAL, 1
	releaseall
	end

SilphCo_7F_EventScript_RivalApproachTop::
	closemessage
	applymovement LOCALID_SILPH_CO_RIVAL, SilphCo_7F_Movement_RivalApproachTop
	waitmovement 0
	return

SilphCo_7F_EventScript_RivalApproachBottom::
	return

SilphCo_7F_EventScript_RivalSquirtle::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_SILPH_SQUIRTLE, SilphCo_7F_Text_RivalDefeat
	return

SilphCo_7F_EventScript_RivalBulbasaur::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_SILPH_BULBASAUR, SilphCo_7F_Text_RivalDefeat
	return

SilphCo_7F_EventScript_RivalCharmander::
	trainerbattle_no_intro TRAINER_KANTO_RIVAL_SILPH_CHARMANDER, SilphCo_7F_Text_RivalDefeat
	return

SilphCo_7F_EventScript_RivalExitTop::
	applymovement LOCALID_SILPH_CO_RIVAL, SilphCo_7F_Movement_RivalExitTop
	waitmovement 0
	return

SilphCo_7F_EventScript_RivalExitBottom::
	applymovement LOCALID_SILPH_CO_RIVAL, SilphCo_7F_Movement_RivalExitBottom
	waitmovement 0
	return

SilphCo_7F_Movement_RivalApproachTop:
	walk_up
	step_end

SilphCo_7F_Movement_RivalExitTop:
	walk_right
	walk_right
	walk_right
	walk_up
	delay_16
	step_end

SilphCo_7F_Movement_RivalExitBottom:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	delay_16
	step_end

@ The gift LAPRAS, at the top of this area's wild band (tools/ditto/kanto_levels.py, stage
@ "sabrina": 44-47), rounded to a multiple of 5 (Sasha, 2026-12-21), instead of FireRed's level 25.
SilphCo_7F_EventScript_LaprasGuy::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_LAPRAS_FROM_SILPH, SilphCo_7F_EventScript_AlreadyGotLapras
	msgbox SilphCo_7F_Text_HaveMonForSavingUs, MSGBOX_DEFAULT
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LAPRAS
	givemon SPECIES_LAPRAS, 45
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, SilphCo_7F_EventScript_ReceiveLaprasParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, SilphCo_7F_EventScript_ReceiveLaprasPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

SilphCo_7F_EventScript_ReceiveLaprasParty::
	playfanfare MUS_LEVEL_UP
	message SilphCo_7F_Text_ObtainedLaprasFromEmployee
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_LAPRAS
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SilphCo_7F_EventScript_EndReceiveLapras
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto SilphCo_7F_EventScript_EndReceiveLapras
	end

SilphCo_7F_EventScript_ReceiveLaprasPC::
	playfanfare MUS_LEVEL_UP
	message SilphCo_7F_Text_ObtainedLaprasFromEmployee
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_LAPRAS
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SilphCo_7F_EventScript_LaprasTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto SilphCo_7F_EventScript_LaprasTransferredToPC
	end

SilphCo_7F_EventScript_LaprasTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto SilphCo_7F_EventScript_EndReceiveLapras
	end

SilphCo_7F_EventScript_EndReceiveLapras::
	msgbox SilphCo_7F_Text_ExplainLapras, MSGBOX_DEFAULT
	setflag FLAG_KANTO_GOT_LAPRAS_FROM_SILPH
	release
	end

SilphCo_7F_EventScript_AlreadyGotLapras::
	msgbox SilphCo_7F_Text_RocketBossWentToBoardroom, MSGBOX_DEFAULT
	release
	end

SilphCo_7F_Text_HaveMonForSavingUs:
	.string "Oh! Hi! You're not a ROCKET!\n"
	.string "You came to save us?\l"
	.string "Why, thank you!\p"
	.string "I want you to have this POKéMON\n"
	.string "for saving us.$"

SilphCo_7F_Text_ObtainedLaprasFromEmployee:
	.string "{PLAYER} obtained a LAPRAS from\n"
	.string "the SILPH employee!$"

SilphCo_7F_Text_ExplainLapras:
	.string "It's a LAPRAS.\n"
	.string "It's a very intelligent POKéMON.\p"
	.string "We kept it in our lab, but it will\n"
	.string "be much better off with you.\p"
	.string "I think you will be a good TRAINER\n"
	.string "for LAPRAS!\p"
	.string "It's a good swimmer.\n"
	.string "It'll give you a lift across water!$"

SilphCo_7F_Text_RocketBossWentToBoardroom:
	.string "TEAM ROCKET's BOSS went to the\n"
	.string "boardroom!\p"
	.string "Is our PRESIDENT okay?\n"
	.string "I'm worried.$"

SilphCo_7F_Text_RivalWhatKeptYou:
	.string "{KANTO_RIVAL}: What kept you, {PLAYER}?$"

SilphCo_7F_Text_RivalIntro:
	.string "{KANTO_RIVAL}: Hahaha! I thought you'd\n"
	.string "turn up if I waited here!\p"
	.string "I guess TEAM ROCKET slowed you\n"
	.string "down! Not that I care!\p"
	.string "I saw you in SAFFRON, so I decided\n"
	.string "to see if you got better!$"

SilphCo_7F_Text_RivalDefeat:
	.string "Oh, man!\n"
	.string "So, you are ready for BOSS\l"
	.string "ROCKET!$"

SilphCo_7F_Text_RivalPostBattle:
	.string "Well, {PLAYER}!\n"
	.string "I'm moving on up and ahead!\p"
	.string "By checking my POKéDEX, I'm\n"
	.string "starting to see what's strong and\l"
	.string "how they evolve!\p"
	.string "Am I a genius or what?\p"
	.string "I'm going to the POKéMON LEAGUE to\n"
	.string "boot out the ELITE FOUR.\p"
	.string "I'll become the world's most\n"
	.string "powerful TRAINER!\p"
	.string "{PLAYER}, well, good luck to you!\n"
	.string "Don't sweat it!\l"
	.string "Smell ya!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for SilphCo_7F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD SilphCo_7F_OnLoad; MAP_SCRIPT_ON_TRANSITION SilphCo_7F_OnTransition
@ FireRed trigger not placed: (2, 4) VAR_MAP_SCENE_SILPH_CO_7F == 0 -> SilphCo_7F_EventScript_RivalTriggerTop
@ FireRed trigger not placed: (2, 5) VAR_MAP_SCENE_SILPH_CO_7F == 0 -> SilphCo_7F_EventScript_RivalTriggerBottom

SilphCo_7F_EventScript_Grunt1::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_33, SilphCo_7F_Text_Grunt1Intro, SilphCo_7F_Text_Grunt1Defeat
	msgbox SilphCo_7F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_Grunt2::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_34, SilphCo_7F_Text_Grunt2Intro, SilphCo_7F_Text_Grunt2Defeat
	msgbox SilphCo_7F_Text_Grunt2PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_Grunt3::
	trainerbattle_single TRAINER_KANTO_TEAM_ROCKET_GRUNT_35, SilphCo_7F_Text_Grunt3Intro, SilphCo_7F_Text_Grunt3Defeat
	msgbox SilphCo_7F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_Joshua::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_JOSHUA, SilphCo_7F_Text_JoshuaIntro, SilphCo_7F_Text_JoshuaDefeat
	msgbox SilphCo_7F_Text_JoshuaPostBattle, MSGBOX_AUTOCLOSE
	end

SilphCo_7F_EventScript_ItemCalcium::
	finditem ITEM_CALCIUM
	end

SilphCo_7F_EventScript_ItemTM08::
	finditem ITEM_TM08
	end

SilphCo_7F_EventScript_FloorSign::
	msgbox SilphCo_7F_Text_FloorSign, MSGBOX_SIGN
	end

SilphCo_7F_Text_Grunt1Intro:
	.string "I am one of the four ROCKET\n"
	.string "BROTHERS!$"

SilphCo_7F_Text_Grunt1Defeat:
	.string "Aack!\n"
	.string "Brothers, I lost!$"

SilphCo_7F_Text_Grunt1PostBattle:
	.string "Doesn't matter.\n"
	.string "My brothers will repay the favor!$"

SilphCo_7F_Text_Grunt2Intro:
	.string "A child intruder?\n"
	.string "That must be you!$"

SilphCo_7F_Text_Grunt2Defeat:
	.string "Fine!\n"
	.string "I lost!$"

SilphCo_7F_Text_Grunt2PostBattle:
	.string "Go on home before my BOSS gets\n"
	.string "ticked off!$"

SilphCo_7F_Text_Grunt3Intro:
	.string "Uh-oh!\n"
	.string "I smell a little mouse!$"

SilphCo_7F_Text_Grunt3Defeat:
	.string "Lights out!$"

SilphCo_7F_Text_Grunt3PostBattle:
	.string "You won't find my BOSS by just\n"
	.string "scurrying around!$"

SilphCo_7F_Text_JoshuaIntro:
	.string "Heheh!\p"
	.string "You mistook me for a SILPH worker?$"

SilphCo_7F_Text_JoshuaDefeat:
	.string "I'm done!$"

SilphCo_7F_Text_JoshuaPostBattle:
	.string "Despite your age, you are a\n"
	.string "skilled TRAINER!$"

SilphCo_7F_Text_FloorSign:
	.string "SILPH CO. HEAD OFFICE\n"
	.string "7F$"
@ END ditto:import_frlg_events
