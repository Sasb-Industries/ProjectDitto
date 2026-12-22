@ Project Ditto: Oak's lab, hand-scripted from FireRed (kanto_scripting.md, area 1).
@ The player arrives from HOENN with a full team; Oak waits in his lab instead of stopping
@ them in the grass. His grandson arrives, the player names him, then both pick a starter
@ (given at level 30 in its middle form) and battle on the way out. The parcel from the
@ VIRIDIAN MART brings the POKéDEX scene: Oak upgrades the player's POKéDEX to the National
@ one and gives FireRed's five POKé BALLS.
@ State: VAR_KANTO_OAKS_LAB_SCENE (include/constants/ditto_kanto_story.h).
@ After Indigo (FLAG_DITTO_INDIGO_CLEARED) Kanto is closed: Oak gives the third ball's starter
@ (level 30, middle form; asking him or the ball), and the rival, back in the lab, gives the EGG of
@ the starter their own team used. Both offers stay open until taken.

PalletTown_ProfessorOaksLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PalletTown_ProfessorOaksLab_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, PalletTown_ProfessorOaksLab_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PalletTown_ProfessorOaksLab_OnFrame
	.byte 0

PalletTown_ProfessorOaksLab_OnTransition::
	@ FireRed hides Oak until he walks the player in from the grass; here he is always home.
	clearflag FLAG_KANTO_HIDE_OAK_IN_HIS_LAB
	call_if_eq VAR_KANTO_OAKS_LAB_SCENE, 0, PalletTown_ProfessorOaksLab_EventScript_HideRivalUntilArrival
	call_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_RivalReturns
	call_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_CheckNews
	end

@ Project Ditto: story thread. VAR_TEMP_1 picks what OAK has to say on the way in:
@ 1 NORMAN's phone call (after Indigo, until the player is home), 2 MT. SILVER (after HOENN's league).
PalletTown_ProfessorOaksLab_EventScript_CheckNews::
	goto_if_set FLAG_SYS_GAME_CLEAR, PalletTown_ProfessorOaksLab_EventScript_CheckNewsSilver
	goto_if_set FLAG_DITTO_SAID_OAK_PHONE, Common_EventScript_NopReturn
	goto_if_set FLAG_DITTO_RETURNED_TO_HOENN, Common_EventScript_NopReturn
	goto_if_set FLAG_BADGE08_GET, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 1
	return

PalletTown_ProfessorOaksLab_EventScript_CheckNewsSilver::
	goto_if_set FLAG_DITTO_SAID_OAK_SILVER, Common_EventScript_NopReturn
	goto_if_defeated TRAINER_JOHTO_RED1, Common_EventScript_NopReturn
	setvar VAR_TEMP_1, 2
	return

@ After Indigo the rival waits here until their EGG has been taken.
PalletTown_ProfessorOaksLab_EventScript_RivalReturns::
	goto_if_lt VAR_KANTO_OAKS_LAB_SCENE, 6, Common_EventScript_NopReturn
	goto_if_eq VAR_KANTO_STARTER, 0, Common_EventScript_NopReturn
	setflag FLAG_KANTO_HIDE_RIVAL_IN_LAB
	goto_if_set FLAG_KANTO_STORY_GOT_RIVAL_EGG, Common_EventScript_NopReturn
	clearflag FLAG_KANTO_HIDE_RIVAL_IN_LAB
	return

PalletTown_ProfessorOaksLab_EventScript_HideRivalUntilArrival::
	setflag FLAG_KANTO_HIDE_RIVAL_IN_LAB
	return

PalletTown_ProfessorOaksLab_OnWarp::
	map_script_2 VAR_KANTO_OAKS_LAB_SCENE, 0, PalletTown_ProfessorOaksLab_EventScript_ReadyPlayerForArrival
	.2byte 0

PalletTown_ProfessorOaksLab_EventScript_ReadyPlayerForArrival::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

PalletTown_ProfessorOaksLab_OnFrame::
	map_script_2 VAR_KANTO_OAKS_LAB_SCENE, 0, PalletTown_ProfessorOaksLab_EventScript_ArrivalScene
	map_script_2 VAR_TEMP_1, 1, PalletTown_ProfessorOaksLab_EventScript_PhoneNews
	map_script_2 VAR_TEMP_1, 2, PalletTown_ProfessorOaksLab_EventScript_SilverNews
	.2byte 0

@ Up from the door to OAK's side, as on the first arrival. Anywhere else the player stays put.
PalletTown_ProfessorOaksLab_EventScript_WalkUpToOak::
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
	goto_if_ne VAR_TEMP_2, 6, Common_EventScript_NopReturn
	goto_if_ne VAR_TEMP_3, 12, Common_EventScript_NopReturn
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerEnter
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_PhoneNews::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_DITTO_SAID_OAK_PHONE
	call PalletTown_ProfessorOaksLab_EventScript_WalkUpToOak
	msgbox PalletTown_ProfessorOaksLab_Text_DittoNormanPhoned, MSGBOX_DEFAULT
	goto_if_set FLAG_DITTO_EAST_HOENN_OPEN, PalletTown_ProfessorOaksLab_EventScript_PhoneNewsRoadOpen
	msgbox PalletTown_ProfessorOaksLab_Text_DittoRoadBuried, MSGBOX_DEFAULT
	goto_if_set FLAG_DITTO_RECEIVED_HM11, PalletTown_ProfessorOaksLab_EventScript_PhoneNewsDone
	msgbox PalletTown_ProfessorOaksLab_Text_DittoDiglettMan, MSGBOX_DEFAULT
	goto PalletTown_ProfessorOaksLab_EventScript_PhoneNewsDone

PalletTown_ProfessorOaksLab_EventScript_PhoneNewsRoadOpen::
	msgbox PalletTown_ProfessorOaksLab_Text_DittoWantsYouHome, MSGBOX_DEFAULT
PalletTown_ProfessorOaksLab_EventScript_PhoneNewsDone::
	releaseall
	end

PalletTown_ProfessorOaksLab_EventScript_SilverNews::
	lockall
	setvar VAR_TEMP_1, 0
	setflag FLAG_DITTO_SAID_OAK_SILVER
	call PalletTown_ProfessorOaksLab_EventScript_WalkUpToOak
	msgbox PalletTown_ProfessorOaksLab_Text_DittoMtSilver, MSGBOX_DEFAULT
	releaseall
	end

PalletTown_ProfessorOaksLab_EventScript_ArrivalScene::
	lockall
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerEnter
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_OakWelcomeFromHoenn
	closemessage
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	setobjectxyperm LOCALID_OAKS_LAB_RIVAL, 5, 11
	setobjectmovementtype LOCALID_OAKS_LAB_RIVAL, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_KANTO_HIDE_RIVAL_IN_LAB
	addobject LOCALID_OAKS_LAB_RIVAL
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchRivalArrive
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalArrive
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_RivalFedUpWithWaiting
	closemessage
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_OakWhatWasHisName
	closemessage
	special NameKantoRival
	waitstate
	msgbox PalletTown_ProfessorOaksLab_Text_OakHisNameIsRival
	closemessage
	fadedefaultbgm
	delay 30
	msgbox PalletTown_ProfessorOaksLab_Text_OakThreeMonsChooseOne
	closemessage
	delay 30
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalReact
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_RivalNoFairWhatAboutMe
	msgbox PalletTown_ProfessorOaksLab_Text_OakBePatientRival
	@ The rival stands where FireRed has him from here on.
	setobjectxyperm LOCALID_OAKS_LAB_RIVAL, 5, 4
	setobjectmovementtype LOCALID_OAKS_LAB_RIVAL, MOVEMENT_TYPE_FACE_DOWN
	setvar VAR_KANTO_OAKS_LAB_SCENE, 2
	releaseall
	end

PalletTown_ProfessorOaksLab_Movement_RivalArrive:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

PalletTown_ProfessorOaksLab_Movement_WatchRivalArrive:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

@ ---------------------------------------------------------------- Oak

PalletTown_ProfessorOaksLab_EventScript_ProfOak::
	lock
	faceplayer
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_CheckThirdStarter
	goto_if_eq VAR_RESULT, TRUE, PalletTown_ProfessorOaksLab_EventScript_ThirdStarter
	goto_if_ge VAR_KANTO_OAKS_LAB_SCENE, 6, PalletTown_ProfessorOaksLab_EventScript_MonsAroundWorldWait
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 5, PalletTown_ProfessorOaksLab_EventScript_ReceiveDexScene
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 4, PalletTown_ProfessorOaksLab_EventScript_OakBattleMonForItToGrow
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 3, PalletTown_ProfessorOaksLab_EventScript_OakCanReachNextTownWithMon
	msgbox PalletTown_ProfessorOaksLab_Text_OakWhichOneWillYouChoose
	release
	end

PalletTown_ProfessorOaksLab_EventScript_MonsAroundWorldWait::
	msgbox PalletTown_ProfessorOaksLab_Text_OakMonsAroundWorldWait
	release
	end

PalletTown_ProfessorOaksLab_EventScript_OakCanReachNextTownWithMon::
	msgbox PalletTown_ProfessorOaksLab_Text_OakCanReachNextTownWithMon
	release
	end

PalletTown_ProfessorOaksLab_EventScript_OakBattleMonForItToGrow::
	msgbox PalletTown_ProfessorOaksLab_Text_OakBattleMonForItToGrow
	release
	end

@ FireRed's ReceiveDexScene. The player already has a POKéDEX from HOENN, so instead of
@ handing one over Oak upgrades it (FireRed's own National Dex upgrade lines), and gives the
@ rival his.
PalletTown_ProfessorOaksLab_EventScript_ReceiveDexScene::
	msgbox PalletTown_ProfessorOaksLab_Text_OakHaveSomethingForMe
	playfanfare MUS_OBTAIN_TMHM
	message PalletTown_ProfessorOaksLab_Text_DeliveredOaksParcel
	waitmessage
	waitfanfare
	removeitem ITEM_OAKS_PARCEL
	setflag FLAG_KANTO_STORY_HIDE_VIRIDIAN_GARDENER
	msgbox PalletTown_ProfessorOaksLab_Text_OakCustomBallIOrdered
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	msgbox PalletTown_ProfessorOaksLab_Text_RivalGramps
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterSouth
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterEastWest
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterEastWest
	fadedefaultbgm
	msgbox PalletTown_ProfessorOaksLab_Text_RivalWhatDidYouCallMeFor
	closemessage
	delay 30
	playse SE_PIN
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_Delay48
	waitmovement 0
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalSouth
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalEast
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalWest
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalNorth
	msgbox PalletTown_ProfessorOaksLab_Text_OakHaveRequestForYouTwo
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskSouth
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskEast
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskWest
	msgbox PalletTown_ProfessorOaksLab_Text_OakPokedexOnDesk
	closemessage
	delay 40
	msgbox PalletTown_ProfessorOaksLab_Text_OakLetMeSeeYourPokedex
	closemessage
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	removeobject LOCALID_POKEDEX_1
	delay 10
	removeobject LOCALID_POKEDEX_2
	delay 25
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverSouth
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverEast
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverWest
	delay 10
	msgbox PalletTown_ProfessorOaksLab_Text_OakNowTheseUnitsCanRecordMoreData
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message PalletTown_ProfessorOaksLab_Text_PlayersPokedexWasUpgraded
	waitmessage
	waitfanfare
	special EnableNationalPokedex
	msgbox PalletTown_ProfessorOaksLab_Text_OakCatchMonsForDataTakeThese
	giveitem ITEM_POKE_BALL, 5
	msgbox PalletTown_ProfessorOaksLab_Text_OakCompleteMonGuideWasMyDream
	msgbox PalletTown_ProfessorOaksLab_Text_RivalLeaveItToMeGramps
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerSouth
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerEastWest
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerEastWest
	msgbox PalletTown_ProfessorOaksLab_Text_RivalTellSisNotToGiveYouMap
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, FALSE
	call_if_eq VAR_FACING, DIR_NORTH, PalletTown_ProfessorOaksLab_EventScript_RivalExitNorth
	call_if_eq VAR_FACING, DIR_SOUTH, PalletTown_ProfessorOaksLab_EventScript_RivalExit
	call_if_eq VAR_FACING, DIR_EAST, PalletTown_ProfessorOaksLab_EventScript_RivalExit
	call_if_eq VAR_FACING, DIR_WEST, PalletTown_ProfessorOaksLab_EventScript_RivalExit
	removeobject LOCALID_OAKS_LAB_RIVAL
	fadedefaultbgm
	setvar VAR_KANTO_OAKS_LAB_SCENE, 6
	release
	end

@ ---------------------------------------------------------------- rival

PalletTown_ProfessorOaksLab_EventScript_Rival::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_RivalAfterIndigo
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 3, PalletTown_ProfessorOaksLab_EventScript_RivalChoseStarter
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 2, PalletTown_ProfessorOaksLab_EventScript_RivalWaitingForStarter
	msgbox PalletTown_ProfessorOaksLab_Text_RivalGrampsIsntAround
	release
	end

@ ---------------------------------------------------------------- after Indigo

@ VAR_RESULT = TRUE while Oak's third starter is still to be given.
PalletTown_ProfessorOaksLab_EventScript_CheckThirdStarter::
	goto_if_lt VAR_KANTO_OAKS_LAB_SCENE, 6, Common_EventScript_NopReturn
	goto_if_eq VAR_KANTO_STARTER, 0, Common_EventScript_NopReturn
	goto_if_set FLAG_KANTO_STORY_GOT_THIRD_STARTER, Common_EventScript_NopReturn
	setvar VAR_RESULT, TRUE
	return

@ VAR_TEMP_7 the species given, VAR_TEMP_9 the ball left on the table.
PalletTown_ProfessorOaksLab_EventScript_ThirdStarter::
	switch VAR_KANTO_STARTER
	case KANTO_STARTER_BULBASAUR, PalletTown_ProfessorOaksLab_EventScript_ThirdIsSquirtle
	case KANTO_STARTER_SQUIRTLE, PalletTown_ProfessorOaksLab_EventScript_ThirdIsCharmander
	setvar VAR_TEMP_7, SPECIES_IVYSAUR
	setvar VAR_TEMP_9, LOCALID_BULBASAUR_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_OfferThird

PalletTown_ProfessorOaksLab_EventScript_ThirdIsSquirtle::
	setvar VAR_TEMP_7, SPECIES_WARTORTLE
	setvar VAR_TEMP_9, LOCALID_SQUIRTLE_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_OfferThird

PalletTown_ProfessorOaksLab_EventScript_ThirdIsCharmander::
	setvar VAR_TEMP_7, SPECIES_CHARMELEON
	setvar VAR_TEMP_9, LOCALID_CHARMANDER_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_OfferThird

PalletTown_ProfessorOaksLab_EventScript_OfferThird::
	bufferspeciesname STR_VAR_1, VAR_TEMP_7
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_OakThirdOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_ProfessorOaksLab_EventScript_ThirdLater
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_7
	givemon VAR_TEMP_7, 30
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	copyvar VAR_TEMP_5, VAR_RESULT
	setflag FLAG_KANTO_STORY_GOT_THIRD_STARTER
	removeobject VAR_TEMP_9
	bufferspeciesname STR_VAR_1, VAR_TEMP_7
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message PalletTown_ProfessorOaksLab_Text_ReceivedMonFromOak
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_ProfessorOaksLab_EventScript_ThirdNamed
	goto_if_eq VAR_TEMP_5, MON_GIVEN_TO_PC, PalletTown_ProfessorOaksLab_EventScript_NameThirdInPC
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto PalletTown_ProfessorOaksLab_EventScript_ThirdNamed

PalletTown_ProfessorOaksLab_EventScript_NameThirdInPC::
	call Common_EventScript_NameReceivedBoxMon
	goto PalletTown_ProfessorOaksLab_EventScript_ThirdNamed

PalletTown_ProfessorOaksLab_EventScript_ThirdNamed::
	call_if_eq VAR_TEMP_5, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	release
	end

PalletTown_ProfessorOaksLab_EventScript_ThirdLater::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_OakThirdLater
	release
	end

@ The rival's EGG: the starter their team used (the one strong against the player's), base form.
PalletTown_ProfessorOaksLab_EventScript_RivalEgg::
	switch VAR_KANTO_STARTER
	case KANTO_STARTER_BULBASAUR, PalletTown_ProfessorOaksLab_EventScript_EggIsCharmander
	case KANTO_STARTER_SQUIRTLE, PalletTown_ProfessorOaksLab_EventScript_EggIsBulbasaur
	setvar VAR_TEMP_8, SPECIES_SQUIRTLE
	goto PalletTown_ProfessorOaksLab_EventScript_OfferEgg

PalletTown_ProfessorOaksLab_EventScript_EggIsCharmander::
	setvar VAR_TEMP_8, SPECIES_CHARMANDER
	goto PalletTown_ProfessorOaksLab_EventScript_OfferEgg

PalletTown_ProfessorOaksLab_EventScript_EggIsBulbasaur::
	setvar VAR_TEMP_8, SPECIES_BULBASAUR
	goto PalletTown_ProfessorOaksLab_EventScript_OfferEgg

PalletTown_ProfessorOaksLab_EventScript_OfferEgg::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_RivalEggOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_ProfessorOaksLab_EventScript_EggLater
	giveegg VAR_TEMP_8
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, PalletTown_ProfessorOaksLab_EventScript_EggNoRoom
	copyvar VAR_TEMP_5, VAR_RESULT
	setflag FLAG_KANTO_STORY_GOT_RIVAL_EGG
	playfanfare MUS_OBTAIN_ITEM
@ Project Ditto: NEW LINE for Sasha's review
	message PalletTown_ProfessorOaksLab_Text_ReceivedRivalEgg
	waitmessage
	waitfanfare
	call DittoIncubator_EventScript_TellIfSent
	call_if_eq VAR_TEMP_5, MON_GIVEN_TO_PC, PalletTown_ProfessorOaksLab_EventScript_EggToPC
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_RivalEggGiven
	release
	end

PalletTown_ProfessorOaksLab_EventScript_EggToPC::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_EggSentToPC
	return

PalletTown_ProfessorOaksLab_EventScript_EggLater::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_RivalEggLater
	release
	end

PalletTown_ProfessorOaksLab_EventScript_EggNoRoom::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox PalletTown_ProfessorOaksLab_Text_RivalEggNoRoom
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
PalletTown_ProfessorOaksLab_Text_OakThirdOffer:
	.string "OAK: You've beaten the LEAGUE!\p"
	.string "The last of my three has waited long\n"
	.string "enough. Will you take {STR_VAR_1}?$"

PalletTown_ProfessorOaksLab_Text_OakThirdLater:
	.string "OAK: It'll be waiting right here.$"

PalletTown_ProfessorOaksLab_Text_RivalEggOffer:
	.string "{KANTO_RIVAL}: So you're the CHAMPION now.\p"
	.string "My partner had an EGG. I can't raise\n"
	.string "two, so you take it. Well?$"

PalletTown_ProfessorOaksLab_Text_ReceivedRivalEgg:
	.string "{PLAYER} received an EGG from\n"
	.string "{KANTO_RIVAL}!$"

PalletTown_ProfessorOaksLab_Text_EggSentToPC:
	.string "Your party is full.\n"
	.string "The EGG was sent to the PC.$"

PalletTown_ProfessorOaksLab_Text_RivalEggGiven:
	.string "{KANTO_RIVAL}: Raise it right.\n"
	.string "I'll know if you don't.$"

PalletTown_ProfessorOaksLab_Text_RivalEggLater:
	.string "{KANTO_RIVAL}: Fine. I'll hang on to it.\n"
	.string "I'm not going anywhere.$"

PalletTown_ProfessorOaksLab_Text_RivalEggNoRoom:
	.string "{KANTO_RIVAL}: You've got nowhere to put\n"
	.string "it! Make some room.$"

PalletTown_ProfessorOaksLab_EventScript_RivalAfterIndigo::
	goto_if_unset FLAG_KANTO_STORY_GOT_RIVAL_EGG, PalletTown_ProfessorOaksLab_EventScript_RivalEgg
	msgbox PalletTown_ProfessorOaksLab_Text_RivalEggGiven
	release
	end

PalletTown_ProfessorOaksLab_EventScript_RivalWaitingForStarter::
	msgbox PalletTown_ProfessorOaksLab_Text_RivalGoChoosePlayer
	release
	end

PalletTown_ProfessorOaksLab_EventScript_RivalChoseStarter::
	msgbox PalletTown_ProfessorOaksLab_Text_RivalMyMonLooksTougher
	release
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattle::
	playbgm MUS_RG_ENCOUNTER_RIVAL, FALSE
	applymovement LOCALID_OAKS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_RivalLetsCheckOutMons
	closemessage
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceDown
	waitmovement 0
	@ VAR_KANTO_STARTER is the player's; the rival holds the one strong against it.
	goto_if_eq VAR_KANTO_STARTER, KANTO_STARTER_BULBASAUR, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmander
	goto_if_eq VAR_KANTO_STARTER, KANTO_STARTER_SQUIRTLE, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaur
	goto PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtle
	end

@ ---------------------------------------------------------------- the three balls

PalletTown_ProfessorOaksLab_EventScript_BulbasaurBall::
	lock
	setvar VAR_TEMP_6, KANTO_STARTER_BULBASAUR
	setvar VAR_TEMP_7, SPECIES_IVYSAUR
	setvar VAR_TEMP_8, SPECIES_CHARMELEON
	setvar VAR_TEMP_9, LOCALID_CHARMANDER_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_StarterBall
	end

PalletTown_ProfessorOaksLab_EventScript_SquirtleBall::
	lock
	setvar VAR_TEMP_6, KANTO_STARTER_SQUIRTLE
	setvar VAR_TEMP_7, SPECIES_WARTORTLE
	setvar VAR_TEMP_8, SPECIES_IVYSAUR
	setvar VAR_TEMP_9, LOCALID_BULBASAUR_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_StarterBall
	end

PalletTown_ProfessorOaksLab_EventScript_CharmanderBall::
	lock
	setvar VAR_TEMP_6, KANTO_STARTER_CHARMANDER
	setvar VAR_TEMP_7, SPECIES_CHARMELEON
	setvar VAR_TEMP_8, SPECIES_WARTORTLE
	setvar VAR_TEMP_9, LOCALID_SQUIRTLE_BALL
	goto PalletTown_ProfessorOaksLab_EventScript_StarterBall
	end

PalletTown_ProfessorOaksLab_EventScript_StarterBall::
	goto_if_ge VAR_KANTO_OAKS_LAB_SCENE, 3, PalletTown_ProfessorOaksLab_EventScript_LastPokeBall
	goto_if_eq VAR_KANTO_OAKS_LAB_SCENE, 2, PalletTown_ProfessorOaksLab_EventScript_ConfirmStarterChoice
	msgbox PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls
	release
	end

PalletTown_ProfessorOaksLab_EventScript_LastPokeBall::
	setvar VAR_RESULT, FALSE
	call_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_CheckThirdStarter
	goto_if_eq VAR_RESULT, TRUE, PalletTown_ProfessorOaksLab_EventScript_ThirdStarter
	msgbox PalletTown_ProfessorOaksLab_Text_OaksLastMon
	release
	end

PalletTown_ProfessorOaksLab_EventScript_ConfirmStarterChoice::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceRight
	waitmovement 0
	showmonpic VAR_TEMP_7, 10, 3
	goto_if_eq VAR_TEMP_6, KANTO_STARTER_BULBASAUR, PalletTown_ProfessorOaksLab_EventScript_ConfirmBulbasaur
	goto_if_eq VAR_TEMP_6, KANTO_STARTER_SQUIRTLE, PalletTown_ProfessorOaksLab_EventScript_ConfirmSquirtle
	goto PalletTown_ProfessorOaksLab_EventScript_ConfirmCharmander
	end

PalletTown_ProfessorOaksLab_EventScript_ConfirmBulbasaur::
	msgbox PalletTown_ProfessorOaksLab_Text_OakChoosingBulbasaur, MSGBOX_YESNO
	goto PalletTown_ProfessorOaksLab_EventScript_ConfirmedStarter
	end

PalletTown_ProfessorOaksLab_EventScript_ConfirmSquirtle::
	msgbox PalletTown_ProfessorOaksLab_Text_OakChoosingSquirtle, MSGBOX_YESNO
	goto PalletTown_ProfessorOaksLab_EventScript_ConfirmedStarter
	end

PalletTown_ProfessorOaksLab_EventScript_ConfirmCharmander::
	msgbox PalletTown_ProfessorOaksLab_Text_OakChoosingCharmander, MSGBOX_YESNO
	goto PalletTown_ProfessorOaksLab_EventScript_ConfirmedStarter
	end

PalletTown_ProfessorOaksLab_EventScript_ConfirmedStarter::
	hidemonpic
	goto_if_eq VAR_RESULT, NO, PalletTown_ProfessorOaksLab_EventScript_DeclinedStarter
	@ Party full: it goes to the PC. PC full too: nothing happens and the ball stays.
	copyvar VAR_TEMP_TRANSFERRED_SPECIES, VAR_TEMP_7
	givemon VAR_TEMP_7, 30
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, Common_EventScript_NoMoreRoomForPokemon
	copyvar VAR_TEMP_5, VAR_RESULT
	removeobject VAR_LAST_TALKED
	msgbox PalletTown_ProfessorOaksLab_Text_OakThisMonIsEnergetic
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_KANTO_STORY_GOT_STARTER
	copyvar VAR_KANTO_STARTER, VAR_TEMP_6
	setvar VAR_KANTO_OAKS_LAB_SCENE, 3
	bufferspeciesname STR_VAR_1, VAR_TEMP_7
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message PalletTown_ProfessorOaksLab_Text_ReceivedMonFromOak
	waitmessage
	waitfanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PalletTown_ProfessorOaksLab_EventScript_StarterNamed
	goto_if_eq VAR_TEMP_5, MON_GIVEN_TO_PC, PalletTown_ProfessorOaksLab_EventScript_NameStarterInPC
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto PalletTown_ProfessorOaksLab_EventScript_StarterNamed
	end

PalletTown_ProfessorOaksLab_EventScript_NameStarterInPC::
	call Common_EventScript_NameReceivedBoxMon
	goto PalletTown_ProfessorOaksLab_EventScript_StarterNamed
	end

PalletTown_ProfessorOaksLab_EventScript_StarterNamed::
	call_if_eq VAR_TEMP_5, MON_GIVEN_TO_PC, Common_EventScript_TransferredToPC
	closemessage
	goto_if_eq VAR_TEMP_6, KANTO_STARTER_BULBASAUR, PalletTown_ProfessorOaksLab_EventScript_RivalWalksToCharmander
	goto_if_eq VAR_TEMP_6, KANTO_STARTER_SQUIRTLE, PalletTown_ProfessorOaksLab_EventScript_RivalWalksToBulbasaur
	goto PalletTown_ProfessorOaksLab_EventScript_RivalWalksToSquirtle
	end

PalletTown_ProfessorOaksLab_EventScript_DeclinedStarter::
	release
	end

PalletTown_ProfessorOaksLab_EventScript_RivalWalksToCharmander::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalWalksToCharmander
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalTakesStarter
	end

PalletTown_ProfessorOaksLab_EventScript_RivalWalksToSquirtle::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalWalksToSquirtle
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalTakesStarter
	end

PalletTown_ProfessorOaksLab_EventScript_RivalWalksToBulbasaur::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalWalksToBulbasaur
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalTakesStarter
	end

PalletTown_ProfessorOaksLab_EventScript_RivalTakesStarter::
	msgbox PalletTown_ProfessorOaksLab_Text_RivalIllTakeThisOneThen
	removeobject VAR_TEMP_9
	bufferspeciesname STR_VAR_1, VAR_TEMP_8
	playfanfare MUS_RG_OBTAIN_KEY_ITEM
	message PalletTown_ProfessorOaksLab_Text_RivalReceivedMonFromOak
	waitmessage
	waitfanfare
	closemessage
	@ He stays where he took it (FireRed keeps him there for the battle).
	copyobjectxytoperm LOCALID_OAKS_LAB_RIVAL
	release
	end

@ ---------------------------------------------------------------- signs

PalletTown_ProfessorOaksLab_EventScript_RightSign::
	lockall
	goto_if_ge VAR_KANTO_OAKS_LAB_SCENE, 6, PalletTown_ProfessorOaksLab_EventScript_RightSignAlt
	msgbox PalletTown_ProfessorOaksLab_Text_SaveOptionInMenu
	releaseall
	end

PalletTown_ProfessorOaksLab_EventScript_RightSignAlt::
	msgbox PalletTown_ProfessorOaksLab_Text_AllMonTypesHaveStrongAndWeakPoints
	releaseall
	end

PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger::
	lockall
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FaceDown
	waitmovement 0
	msgbox PalletTown_ProfessorOaksLab_Text_OakHeyDontGoAwayYet
	closemessage
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerWalkUp
	waitmovement 0
	releaseall
	end

PalletTown_ProfessorOaksLab_Movement_PlayerWalkUp:
	walk_up
	step_end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerLeft::
	lockall
	setvar VAR_TEMP_2, 1
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerMid::
	lockall
	setvar VAR_TEMP_2, 2
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerRight::
	lockall
	setvar VAR_TEMP_2, 3
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtle::
	goto_if_eq VAR_TEMP_2, 1, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleLeft
	goto_if_eq VAR_TEMP_2, 2, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleMid
	goto_if_eq VAR_TEMP_2, 3, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleRight
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleLeft::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleLeft
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleSquirtle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleMid::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleMid
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleSquirtle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleSquirtleRight::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleRight
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleSquirtle
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleSquirtle::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_OAKS_LAB_SQUIRTLE, RIVAL_BATTLE_TUTORIAL, PalletTown_ProfessorOaksLab_Text_RivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	goto PalletTown_ProfessorOaksLab_EventScript_EndRivalBattle
	end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleMid:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleSquirtleRight:
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmander::
	goto_if_eq VAR_TEMP_2, 1, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderLeft
	goto_if_eq VAR_TEMP_2, 2, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderMid
	goto_if_eq VAR_TEMP_2, 3, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderRight
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderLeft::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderLeft
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleCharmander
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderMid::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderMid
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleCharmander
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleCharmanderRight::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderRight
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleCharmander
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleCharmander::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_OAKS_LAB_CHARMANDER, RIVAL_BATTLE_TUTORIAL, PalletTown_ProfessorOaksLab_Text_RivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	goto PalletTown_ProfessorOaksLab_EventScript_EndRivalBattle
	end

PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderMid:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_ApproachForBattleCharmanderRight:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaur::
	goto_if_eq VAR_TEMP_2, 1, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurLeft
	goto_if_eq VAR_TEMP_2, 2, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurMid
	goto_if_eq VAR_TEMP_2, 3, PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurRight
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurLeft::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurLeft
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleBulbasaur
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurMid::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurMid
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleBulbasaur
	end

PalletTown_ProfessorOaksLab_EventScript_RivalApproachForBattleBulbasaurRight::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurRight
	waitmovement 0
	goto PalletTown_ProfessorOaksLab_EventScript_RivalBattleBulbasaur
	end

PalletTown_ProfessorOaksLab_EventScript_RivalBattleBulbasaur::
	trainerbattle_earlyrival TRAINER_KANTO_RIVAL_OAKS_LAB_BULBASAUR, RIVAL_BATTLE_TUTORIAL, PalletTown_ProfessorOaksLab_Text_RivalDefeat, PalletTown_ProfessorOaksLab_Text_RivalVictory
	goto PalletTown_ProfessorOaksLab_EventScript_EndRivalBattle
	end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurLeft:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurMid:
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalApproachForBattleBulbasaurRight:
	walk_left
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_EventScript_EndRivalBattle::
	special HealPlayerParty
	msgbox PalletTown_ProfessorOaksLab_Text_RivalGoToughenMyMon
	closemessage
	playbgm MUS_RG_RIVAL_EXIT, 0
	call_if_eq VAR_TEMP_2, 1, PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleLeft
	call_if_eq VAR_TEMP_2, 2, PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleMid
	call_if_eq VAR_TEMP_2, 3, PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleRight
	removeobject LOCALID_OAKS_LAB_RIVAL
	playse SE_EXIT
	fadedefaultbgm
	setvar VAR_KANTO_OAKS_LAB_SCENE, 4
	setflag FLAG_KANTO_BEAT_RIVAL_IN_OAKS_LAB
	releaseall
	end

PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleLeft::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleLeft
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerWatchRivalExitAfterBattle
	waitmovement LOCALID_OAKS_LAB_RIVAL
	return

PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleMid::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleMid
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerWatchRivalExitAfterBattle
	waitmovement LOCALID_OAKS_LAB_RIVAL
	return

PalletTown_ProfessorOaksLab_EventScript_RivalExitAfterBattleRight::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleRight
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerWatchRivalExitAfterBattleRight
	waitmovement LOCALID_OAKS_LAB_RIVAL
	return

PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleLeft:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	delay_8
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleRight:
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	delay_8
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalExitAfterBattleMid:
	walk_right
	walk_down
	walk_down
	walk_down
	walk_left
	walk_down
	walk_down
	delay_8
	step_end

PalletTown_ProfessorOaksLab_Movement_PlayerWatchRivalExitAfterBattle:
	delay_16
	delay_8
	walk_in_place_faster_right
	delay_16
	walk_in_place_faster_down
	step_end

PalletTown_ProfessorOaksLab_Movement_PlayerWatchRivalExitAfterBattleRight:
	delay_16
	delay_8
	walk_in_place_faster_left
	delay_16
	walk_in_place_faster_down
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalWalksToCharmander:
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalWalksToSquirtle:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalWalksToBulbasaur:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterNorth::
	setobjectxyperm LOCALID_OAKS_LAB_RIVAL, 5, 10
	addobject LOCALID_OAKS_LAB_RIVAL
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchRivalEnterNorth
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalEnter
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterEastWest::
	setobjectxyperm LOCALID_OAKS_LAB_RIVAL, 6, 10
	addobject LOCALID_OAKS_LAB_RIVAL
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchRivalEnterEastWest
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalEnter
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalEnterSouth::
	setobjectxyperm LOCALID_OAKS_LAB_RIVAL, 6, 10
	addobject LOCALID_OAKS_LAB_RIVAL
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalEnter
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalSouth::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FacePlayer
	waitmovement 0
	delay 15
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalWest::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FacePlayer
	waitmovement 0
	delay 15
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalEast::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_FacePlayer
	waitmovement 0
	delay 15
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_OAKS_LAB_PROF_OAK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakFacePlayerAndRivalNorth::
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskNorth::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakWalkToDesk
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskSouth::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakWalkToDeskSouth
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchOakWalkToDesk
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_WatchOakWalkToDesk
	waitmovement LOCALID_OAKS_LAB_PROF_OAK
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskEast::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakWalkToDesk
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchOakWalkToDeskEast
	waitmovement LOCALID_OAKS_LAB_PROF_OAK
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneOakWalkToDeskWest::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakWalkToDesk
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_Movement_WatchOakWalkToDeskEast:
	delay_16
	delay_8
	walk_in_place_faster_up
	step_end

PalletTown_ProfessorOaksLab_Movement_WatchOakWalkToDesk:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PalletTown_ProfessorOaksLab_Movement_OakWalkToDesk:
	walk_up
	walk_left
	delay_16
	walk_in_place_faster_down
	step_end

PalletTown_ProfessorOaksLab_Movement_OakWalkToDeskSouth:
	walk_left
	walk_left
	walk_up
	delay_16
	walk_in_place_faster_right
	step_end

PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverNorth::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakBringDexesOver
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverSouth::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakBringDexesOverSouth
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverEast::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakBringDexesOver
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_PlayerFaceOakForDexEast
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_OakBringDexesOverWest::
	applymovement LOCALID_OAKS_LAB_PROF_OAK, PalletTown_ProfessorOaksLab_Movement_OakBringDexesOver
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_Movement_PlayerFaceOakForDexEast:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

PalletTown_ProfessorOaksLab_Movement_OakBringDexesOver:
	walk_right
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_OakBringDexesOverSouth:
	walk_down
	walk_right
	step_end

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerNorth::
	applymovement LOCALID_OAKS_LAB_RIVAL, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerSouth::
	applymovement LOCALID_OAKS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_DexSceneRivalFacePlayerEastWest::
	applymovement LOCALID_OAKS_LAB_RIVAL, Common_Movement_FacePlayer
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_RivalExitNorth::
	applymovement LOCALID_PLAYER, PalletTown_ProfessorOaksLab_Movement_WatchRivalEnterEastWest
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalExit
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_EventScript_RivalExit::
	applymovement LOCALID_OAKS_LAB_RIVAL, PalletTown_ProfessorOaksLab_Movement_RivalExit
	waitmovement 0
	return

PalletTown_ProfessorOaksLab_Movement_WatchRivalEnterEastWest:
	delay_4
	walk_in_place_faster_down
	step_end

PalletTown_ProfessorOaksLab_Movement_WatchRivalEnterNorth:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

PalletTown_ProfessorOaksLab_Movement_PlayerEnter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PalletTown_ProfessorOaksLab_Movement_RivalReact:
	walk_in_place_up
	walk_in_place_up
	step_end

PalletTown_ProfessorOaksLab_Text_RivalGrampsIsntAround:
	.string "{KANTO_RIVAL}: What, it's only {PLAYER}?\n"
	.string "Gramps isn't around.$"

PalletTown_ProfessorOaksLab_Text_RivalFedUpWithWaiting:
	.string "Gramps!\n"
	.string "I'm fed up with waiting!$"

PalletTown_ProfessorOaksLab_Text_RivalNoFairWhatAboutMe:
	.string "{KANTO_RIVAL}: Hey! Gramps! No fair!\n"
	.string "What about me?$"

PalletTown_ProfessorOaksLab_Text_RivalGoChoosePlayer:
	.string "{KANTO_RIVAL}: Heh, I don't need to be\n"
	.string "greedy like you. I'm mature!\p"
	.string "Go ahead and choose, {PLAYER}!$"

PalletTown_ProfessorOaksLab_Text_RivalIllTakeThisOneThen:
	.string "{KANTO_RIVAL}: I'll take this one, then!$"

PalletTown_ProfessorOaksLab_Text_RivalReceivedMonFromOak:
	.string "{KANTO_RIVAL} received the {STR_VAR_1}\n"
	.string "from PROF. OAK!$"

PalletTown_ProfessorOaksLab_Text_RivalMyMonLooksTougher:
	.string "{KANTO_RIVAL}: My POKéMON looks a lot\n"
	.string "tougher than yours.$"

PalletTown_ProfessorOaksLab_Text_RivalLetsCheckOutMons:
	.string "{KANTO_RIVAL}: Wait, {PLAYER}!\n"
	.string "Let's check out our POKéMON!\p"
	.string "Come on, I'll take you on!$"

PalletTown_ProfessorOaksLab_Text_RivalDefeat:
	.string "WHAT?\n"
	.string "Unbelievable!\l"
	.string "I picked the wrong POKéMON!$"

@ Also used for early Route 22 battle

PalletTown_ProfessorOaksLab_Text_RivalGoToughenMyMon:
	.string "{KANTO_RIVAL}: Okay! I'll make my\n"
	.string "POKéMON battle to toughen it up!\p"
	.string "{PLAYER}! Gramps!\n"
	.string "Smell you later!$"

PalletTown_ProfessorOaksLab_Text_RivalGramps:
	.string "{KANTO_RIVAL}: Gramps!$"

PalletTown_ProfessorOaksLab_Text_RivalWhatDidYouCallMeFor:
	.string "{KANTO_RIVAL}: I almost forgot!\n"
	.string "What did you call me for?$"

PalletTown_ProfessorOaksLab_Text_RivalLeaveItToMeGramps:
	.string "{KANTO_RIVAL}: All right, Gramps!\n"
	.string "Leave it all to me!$"

PalletTown_ProfessorOaksLab_Text_RivalTellSisNotToGiveYouMap:
	.string "{PLAYER}, I hate to say it, but you\n"
	.string "won't be necessary for this.\p"
	.string "I know! I'll borrow a TOWN MAP\n"
	.string "from my sis!\p"
	.string "I'll tell her not to lend you one,\n"
	.string "{PLAYER}! Hahaha!\p"
	.string "Don't bother coming around to\n"
	.string "my place after this!$"

PalletTown_ProfessorOaksLab_Text_OakThreeMonsChooseOne:
	.string "OAK: {KANTO_RIVAL}?\n"
	.string "Let me think…\p"
	.string "Oh, that's right, I told you to\n"
	.string "come! Just wait!\p"
	.string "Here, {PLAYER}.\p"
	.string "There are three POKéMON here.\p"
	.string "Haha!\p"
	.string "The POKéMON are held inside\n"
	.string "these POKé BALLS.\p"
	.string "When I was young, I was a serious\n"
	.string "POKéMON TRAINER.\p"
	.string "But now, in my old age, I have\n"
	.string "only these three left.\p"
	.string "They've grown strong enough for a\n"
	.string "TRAINER who has come as far as\l"
	.string "you have, {PLAYER}.\p"
	.string "You can have one.\n"
	.string "Go on, choose!$"

PalletTown_ProfessorOaksLab_Text_OakBePatientRival:
	.string "OAK: Be patient, {KANTO_RIVAL}.\n"
	.string "You can have one, too!$"

PalletTown_ProfessorOaksLab_Text_OakWhichOneWillYouChoose:
	.string "OAK: Now, {PLAYER}.\p"
	.string "Inside those three POKé BALLS are\n"
	.string "POKéMON.\p"
	.string "Which one will you choose for\n"
	.string "yourself?$"

PalletTown_ProfessorOaksLab_Text_OakHeyDontGoAwayYet:
	.string "OAK: Hey!\n"
	.string "Don't go away yet!$"

PalletTown_ProfessorOaksLab_Text_OakChoosingCharmander:
	.string "Ah! CHARMANDER is your choice.\n"
	.string "It's grown into a CHARMELEON now.\p"
	.string "So, {PLAYER}, you're claiming the\n"
	.string "FIRE POKéMON CHARMELEON?$"

PalletTown_ProfessorOaksLab_Text_OakChoosingSquirtle:
	.string "Hm! SQUIRTLE is your choice.\n"
	.string "It's grown into a WARTORTLE now.\p"
	.string "So, {PLAYER}, you've decided on the\n"
	.string "WATER POKéMON WARTORTLE?$"

PalletTown_ProfessorOaksLab_Text_OakChoosingBulbasaur:
	.string "I see! BULBASAUR is your choice.\n"
	.string "It's grown into an IVYSAUR now.\p"
	.string "So, {PLAYER}, you want to go with\n"
	.string "the GRASS POKéMON IVYSAUR?$"

PalletTown_ProfessorOaksLab_Text_OakThisMonIsEnergetic:
	.string "This POKéMON is really quite\n"
	.string "energetic!$"

PalletTown_ProfessorOaksLab_Text_ReceivedMonFromOak:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from PROF. OAK!$"

PalletTown_ProfessorOaksLab_Text_OakCanReachNextTownWithMon:
	.string "OAK: If a wild POKéMON appears,\n"
	.string "your POKéMON can battle it.\p"
	.string "With it at your side, you should be\n"
	.string "able to reach the next town.$"

PalletTown_ProfessorOaksLab_Text_OakBattleMonForItToGrow:
	.string "OAK: {PLAYER}, raise my old\n"
	.string "POKéMON by making it battle.\p"
	.string "It has to battle for it to grow.$"

PalletTown_ProfessorOaksLab_Text_OakHaveSomethingForMe:
	.string "OAK: Oh, {PLAYER}!\n"
	.string "How is my old POKéMON?\p"
	.string "Well, it seems to be growing more\n"
	.string "attached to you.\p"
	.string "You must be talented as a POKéMON\n"
	.string "TRAINER.\p"
	.string "What's that?\n"
	.string "You have something for me?$"

PalletTown_ProfessorOaksLab_Text_DeliveredOaksParcel:
	.string "{PLAYER} delivered OAK'S PARCEL.$"

PalletTown_ProfessorOaksLab_Text_OakCustomBallIOrdered:
	.string "Ah! \n"
	.string "It's the custom POKé BALL!\p"
	.string "I had it on order.\n"
	.string "Thank you!$"

PalletTown_ProfessorOaksLab_Text_OakHaveRequestForYouTwo:
	.string "OAK: Oh, right!\n"
	.string "I have a request for you two.$"

PalletTown_ProfessorOaksLab_Text_OakPokedexOnDesk:
	.string "On the desk there is my invention,\n"
	.string "the POKéDEX!\p"
	.string "It automatically records data on\n"
	.string "POKéMON you've seen or caught.\p"
	.string "It's a high-tech encyclopedia!$"

PalletTown_ProfessorOaksLab_Text_OakNowTheseUnitsCanRecordMoreData:
	.string "… … …  … … …\p"
	.string "… … …  … … …\p"
	.string "…And that's done!\p"
	.string "Now these units can record data on\n"
	.string "a lot more POKéMON.$"

PalletTown_ProfessorOaksLab_Text_PlayersPokedexWasUpgraded:
	.string "{PLAYER}'s POKéDEX was upgraded!$"

PalletTown_ProfessorOaksLab_Text_OakCatchMonsForDataTakeThese:
	.string "OAK: You can't get detailed data\n"
	.string "on POKéMON by just seeing them.\p"
	.string "You must catch them to obtain\n"
	.string "complete data.\p"
	.string "So, here are some tools for\n"
	.string "catching wild POKéMON.$"

PalletTown_ProfessorOaksLab_Text_OakCompleteMonGuideWasMyDream:
	.string "To make a complete guide on all\n"
	.string "the POKéMON in the world…\p"
	.string "That was my dream!\p"
	.string "But, I'm too old.\n"
	.string "I can't get the job done.\p"
	.string "So, I want you two to fulfill my\n"
	.string "dream for me.\p"
	.string "Get moving, you two.\p"
	.string "This is a great undertaking in\n"
	.string "POKéMON history!$"

PalletTown_ProfessorOaksLab_Text_OakMonsAroundWorldWait:
	.string "POKéMON around the world wait for\n"
	.string "you, {PLAYER}!$"

PalletTown_ProfessorOaksLab_Text_ThoseArePokeBalls:
	.string "Those are POKé BALLS.\n"
	.string "They contain POKéMON!$"

PalletTown_ProfessorOaksLab_Text_OaksLastMon:
	.string "That's PROF. OAK's last POKéMON.$"

PalletTown_ProfessorOaksLab_Text_SaveOptionInMenu:
	.string "The SAVE option is on the MENU.\n"
	.string "Use it regularly.$"

PalletTown_ProfessorOaksLab_Text_AllMonTypesHaveStrongAndWeakPoints:
	.string "All POKéMON types have strong and\n"
	.string "weak points against others.$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_OakWelcomeFromHoenn:
	.string "OAK: Ah, you must be {PLAYER}!\n"
	.string "Welcome to KANTO!\p"
	.string "NORMAN phoned to say his child\n"
	.string "was on the way from HOENN.\p"
	.string "He told me about the DEVON research\n"
	.string "that was stolen, and that it was\l"
	.string "traced to a buyer here in KANTO.\p"
	.string "I'll keep my ears open for you.\p"
	.string "But to find your way around KANTO,\n"
	.string "you'll want a partner from here.\p"
	.string "A buyer of stolen research will be\n"
	.string "somewhere big.\p"
	.string "The GYMS will take you to every city in\n"
	.string "KANTO. Keep your eyes open as you go.$"

PalletTown_ProfessorOaksLab_Text_OakWhatWasHisName:
	.string "OAK: Ah, this is my grandson.\n"
	.string "He's a POKéMON TRAINER, too.\p"
	.string "…Erm, what was his name now?$"

PalletTown_ProfessorOaksLab_Text_OakHisNameIsRival:
	.string "OAK: That's right! I remember now!\n"
	.string "His name is {KANTO_RIVAL}!$"

PalletTown_ProfessorOaksLab_Text_OakLetMeSeeYourPokedex:
	.string "OAK: {KANTO_RIVAL}, this one is yours.\p"
	.string "{PLAYER}, you carry a POKéDEX from\n"
	.string "PROF. BIRCH, don't you?\p"
	.string "It knows only HOENN's POKéMON.\n"
	.string "Let me see it for a moment.$"


@ Shown when the rival wins (FireRed's Text_RivalVictory, also used for the early Route 22 battle).
PalletTown_ProfessorOaksLab_Text_RivalVictory::
	.string "{KANTO_RIVAL}: Yeah!\n"
	.string "Am I great or what?$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_DittoNormanPhoned:
	.string "OAK: {PLAYER}, NORMAN phoned from\n"
	.string "HOENN.\p"
	.string "The storms are worse than ever, and now\n"
	.string "the sea is rising, too.\p"
	.string "He thinks AQUA and MAGMA have switched\n"
	.string "on those machines.$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_DittoRoadBuried:
	.string "He wants you home. The road from ROUTE\n"
	.string "118 is still buried, though.$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_DittoWantsYouHome:
	.string "He wants you home.$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_DittoDiglettMan:
	.string "There's a man in DIGLETT'S CAVE who\n"
	.string "studies how they DIG.\p"
	.string "Talk to him at the south end, by\n"
	.string "VERMILION, before you leave.$"

@ Project Ditto: story thread
PalletTown_ProfessorOaksLab_Text_DittoMtSilver:
	.string "OAK: HOENN's CHAMPION as well!\p"
	.string "There's one trainer who might still give\n"
	.string "you trouble.\p"
	.string "He went up MT. SILVER and never came\n"
	.string "down.\p"
	.string "The guard west of VIRIDIAN will let you\n"
	.string "through now.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PalletTown_ProfessorOaksLab, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION PalletTown_ProfessorOaksLab_OnTransition; MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE PalletTown_ProfessorOaksLab_OnWarp; MAP_SCRIPT_ON_FRAME_TABLE PalletTown_ProfessorOaksLab_OnFrame
@ FireRed trigger not placed: (5, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (6, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (7, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 2 -> PalletTown_ProfessorOaksLab_EventScript_LeaveStarterSceneTrigger
@ FireRed trigger not placed: (5, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerLeft
@ FireRed trigger not placed: (6, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerMid
@ FireRed trigger not placed: (7, 8) VAR_MAP_SCENE_PALLET_TOWN_PROFESSOR_OAKS_LAB == 3 -> PalletTown_ProfessorOaksLab_EventScript_RivalBattleTriggerRight

PalletTown_ProfessorOaksLab_EventScript_Aide1::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_Aide1GameClear
	msgbox PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide1GameClear::
	msgbox PalletTown_ProfessorOaksLab_Text_OakIsGoingToHaveRadioShow
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide3::
	lock
	faceplayer
	msgbox PalletTown_ProfessorOaksLab_Text_OakIsAuthorityOnMons
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide2::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_INDIGO_CLEARED, PalletTown_ProfessorOaksLab_EventScript_Aide2GameClear
	msgbox PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Aide2GameClear::
	msgbox PalletTown_ProfessorOaksLab_Text_DaisyWillGroomMons
	release
	end

PalletTown_ProfessorOaksLab_EventScript_Pokedex::
	msgbox PalletTown_ProfessorOaksLab_Text_BlankEncyclopedia, MSGBOX_NPC
	end

PalletTown_ProfessorOaksLab_EventScript_Computer::
	msgbox PalletTown_ProfessorOaksLab_Text_EmailMessage, MSGBOX_SIGN
	end

PalletTown_ProfessorOaksLab_EventScript_LeftSign::
	msgbox PalletTown_ProfessorOaksLab_Text_PressStartToOpenMenu, MSGBOX_SIGN
	end

PalletTown_ProfessorOaksLab_Text_StudyAsOaksAide:
	.string "I study POKéMON as PROF. OAK's\n"
	.string "AIDE.$"

PalletTown_ProfessorOaksLab_Text_OakIsGoingToHaveRadioShow:
	.string "PROF. OAK is going to have his own\n"
	.string "radio show soon.\p"
	.string "The program will be called PROF.\n"
	.string "OAK's POKéMON SEMINAR.$"

PalletTown_ProfessorOaksLab_Text_OakIsAuthorityOnMons:
	.string "PROF. OAK may not look like much,\n"
	.string "but he's the authority on POKéMON.\p"
	.string "Many POKéMON TRAINERS hold him in\n"
	.string "high regard.$"

PalletTown_ProfessorOaksLab_Text_DaisyWillGroomMons:
	.string "Hi, {PLAYER}. I bet you've become\n"
	.string "good friends with your POKéMON.\p"
	.string "By the way, did you know about\n"
	.string "DAISY?\p"
	.string "If you show DAISY your POKéMON,\n"
	.string "she can tell how much it likes you.\p"
	.string "Occasionally, she will even groom\n"
	.string "a POKéMON for you.\p"
	.string "This is a secret, so please don't\n"
	.string "tell anyone.$"

PalletTown_ProfessorOaksLab_Text_BlankEncyclopedia:
	.string "It's like an encyclopedia, but the\n"
	.string "pages are blank.$"

PalletTown_ProfessorOaksLab_Text_EmailMessage:
	.string "There's an e-mail message here.\p"
	.string "…\p"
	.string "Finally!\n"
	.string "The ultimate TRAINERS of the\l"
	.string "POKéMON LEAGUE are ready to\l"
	.string "take on all comers!\p"
	.string "Bring your best POKéMON and see\n"
	.string "how you rate as a TRAINER!\p"
	.string "POKéMON LEAGUE HQ\n"
	.string "INDIGO PLATEAU\p"
	.string "PROF. OAK, please visit us!\n"
	.string "…$"

PalletTown_ProfessorOaksLab_Text_PressStartToOpenMenu:
	.string "Press START to open the MENU!$"
@ END ditto:import_frlg_events
