@ Project Ditto: Elm's lab, hand-scripted from Crystal (johto_scripting.md, area 1).
@ The player arrives from Kanto as an experienced trainer. Elm's first hour is Crystal's, with
@ the starter given at level 40 in its middle form. VAR_JOHTO_A1_PROGRESS (ditto_johto_story.h)
@ says how far the errand has got; the rival is SILVER, fixed, so there is no naming screen.
@ Two departures from Crystal's phone-based beats (the Pokegear is dropped): the news of the
@ theft comes from MR.POKEMON in person, and the aide waits in Violet's Pokemon Center.

ElmsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ElmsLab_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, ElmsLab_OnFrame
	.byte 0

@ Crystal's ElmsLabMoveElmCallback: before the first meeting Elm waits by the door.
ElmsLab_OnTransition:
	goto_if_ne VAR_JOHTO_A1_PROGRESS, 0, ElmsLab_OnTransition_Done
	setobjectxyperm LOCALID_ELMS_LAB_ELM, 3, 4
ElmsLab_OnTransition_Done:
	end

ElmsLab_OnFrame:
	map_script_2 VAR_JOHTO_A1_PROGRESS, 0, ElmsLab_EventScript_MeetElm
	.2byte 0

@ The player may come in on either door tile; the movements below start from x = 4.
ElmsLab_EventScript_MeetElm::
	lockall
	getplayerxy VAR_0x8004, VAR_0x8005
	call_if_eq VAR_0x8004, 5, ElmsLab_EventScript_StepLeftFirst
	applymovement LOCALID_PLAYER, ElmsLab_Movement_WalkUpToElm
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceRight
	waitmovement 0
@ Project Ditto: NEW LINE for Sasha's review (Elm greets a returning trainer)
	msgbox ElmsLab_Text_Greeting, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, ElmsLab_EventScript_ElmAccepted
ElmsLab_EventScript_ElmRefused::
	msgbox ElmsLab_Text_Refused, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ElmsLab_EventScript_ElmRefused
ElmsLab_EventScript_ElmAccepted::
	msgbox ElmsLab_Text_Accepted, MSGBOX_DEFAULT
	msgbox ElmsLab_Text_ResearchAmbitions, MSGBOX_DEFAULT
	playse SE_PC_LOGIN
	waitse
	delay 30
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	msgbox ElmsLab_Text_GotAnEmail, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceRight
	waitmovement 0
	msgbox ElmsLab_Text_Mission, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmStepBack
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmBackToDesk
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
@ Project Ditto: NEW LINE for Sasha's review (Crystal's "first partner" line changed: the player is no beginner)
	msgbox ElmsLab_Text_ChooseAPokemon, MSGBOX_DEFAULT
	setvar VAR_JOHTO_A1_PROGRESS, 1
	releaseall
	end

ElmsLab_EventScript_StepLeftFirst::
	applymovement LOCALID_PLAYER, ElmsLab_Movement_StepLeft
	waitmovement 0
	return

ElmsLab_EventScript_CantLeave::
	lockall
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	msgbox ElmsLab_Text_WhereGoing, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

@ ---- the three starter balls (Cyndaquil's, Totodile's, Chikorita's) ----
ElmsLab_CyndaquilPokeBallScript::
	lockall
	goto_if_ne VAR_JOHTO_STARTER, 0, ElmsLab_EventScript_LookAtPokeBall
	setvar VAR_0x8004, SPECIES_CYNDAQUIL
	setvar VAR_0x8005, SPECIES_QUILAVA
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	showmonpic SPECIES_QUILAVA, 10, 3
	playmoncry SPECIES_QUILAVA, CRY_MODE_NORMAL
	waitmoncry
	msgbox ElmsLab_Text_TakeCyndaquil, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, ElmsLab_EventScript_DidntChoose
	removeobject LOCALID_ELMS_LAB_BALL_CYNDAQUIL
	setflag FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB
	goto ElmsLab_EventScript_TakeStarter

ElmsLab_TotodilePokeBallScript::
	lockall
	goto_if_ne VAR_JOHTO_STARTER, 0, ElmsLab_EventScript_LookAtPokeBall
	setvar VAR_0x8004, SPECIES_TOTODILE
	setvar VAR_0x8005, SPECIES_CROCONAW
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	showmonpic SPECIES_CROCONAW, 10, 3
	playmoncry SPECIES_CROCONAW, CRY_MODE_NORMAL
	waitmoncry
	msgbox ElmsLab_Text_TakeTotodile, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, ElmsLab_EventScript_DidntChoose
	removeobject LOCALID_ELMS_LAB_BALL_TOTODILE
	setflag FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB
	goto ElmsLab_EventScript_TakeStarter

ElmsLab_ChikoritaPokeBallScript::
	lockall
	goto_if_ne VAR_JOHTO_STARTER, 0, ElmsLab_EventScript_LookAtPokeBall
	setvar VAR_0x8004, SPECIES_CHIKORITA
	setvar VAR_0x8005, SPECIES_BAYLEEF
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	showmonpic SPECIES_BAYLEEF, 10, 3
	playmoncry SPECIES_BAYLEEF, CRY_MODE_NORMAL
	waitmoncry
	msgbox ElmsLab_Text_TakeChikorita, MSGBOX_YESNO
	hidemonpic
	goto_if_eq VAR_RESULT, NO, ElmsLab_EventScript_DidntChoose
	removeobject LOCALID_ELMS_LAB_BALL_CHIKORITA
	setflag FLAG_JOHTO_HIDE_CHIKORITA_POKEBALL_IN_ELMS_LAB
	goto ElmsLab_EventScript_TakeStarter

ElmsLab_EventScript_DidntChoose::
	msgbox ElmsLab_Text_DidntChoose, MSGBOX_DEFAULT
	releaseall
	end

ElmsLab_EventScript_LookAtPokeBall::
	msgbox ElmsLab_Text_PokeBall, MSGBOX_DEFAULT
	releaseall
	end

@ VAR_0x8004 = the base species of the ball, VAR_0x8005 = the middle form that is given (level 40).
ElmsLab_EventScript_TakeStarter::
	msgbox ElmsLab_Text_ChoseStarter, MSGBOX_DEFAULT
	bufferspeciesname STR_VAR_1, VAR_0x8005
	playfanfare MUS_OBTAIN_ITEM
	message ElmsLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
	givemon VAR_0x8005, 40, ITEM_SITRUS_BERRY
	goto_if_ne VAR_RESULT, MON_GIVEN_TO_PARTY, ElmsLab_EventScript_StarterSentToPC
	goto ElmsLab_EventScript_StarterTaken
	end

ElmsLab_EventScript_StarterSentToPC::
	msgbox ElmsLab_Text_StarterSentToPC, MSGBOX_DEFAULT
	goto ElmsLab_EventScript_StarterTaken
	end

ElmsLab_EventScript_StarterTaken::
	copyvar VAR_JOHTO_STARTER, VAR_0x8004
	setflag FLAG_JOHTO_STORY_GOT_STARTER
	@ Crystal's EVENT_GOT_A_POKEMON_FROM_ELM; the rival waits in Cherrygrove from now on
	setvar VAR_JOHTO_A1_PROGRESS, 2
	@ Crystal moves nobody if CYNDAQUIL was taken from the west, at (5, 3): the player is already there
	call_if_eq VAR_0x8004, SPECIES_CYNDAQUIL, ElmsLab_EventScript_MaybeStepAfterCyndaquil
	call_if_eq VAR_0x8004, SPECIES_TOTODILE, ElmsLab_EventScript_StepAfterTotodile
	call_if_eq VAR_0x8004, SPECIES_CHIKORITA, ElmsLab_EventScript_StepAfterChikorita
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
	waitmovement 0
@ Project Ditto: NEW LINE for Sasha's review (Crystal's directions line without the phone number)
	msgbox ElmsLab_Text_Directions1, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceLeft
	waitmovement 0
	msgbox ElmsLab_Text_Directions2, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_FaceDown
	waitmovement 0
	msgbox ElmsLab_Text_Directions3, MSGBOX_DEFAULT
	releaseall
	end

ElmsLab_EventScript_MaybeStepAfterCyndaquil::
	call_if_ne VAR_FACING, DIR_EAST, ElmsLab_EventScript_StepAfterCyndaquil
	return

ElmsLab_EventScript_StepAfterCyndaquil::
	applymovement LOCALID_PLAYER, ElmsLab_Movement_AfterCyndaquil
	waitmovement 0
	return

ElmsLab_EventScript_StepAfterTotodile::
	applymovement LOCALID_PLAYER, ElmsLab_Movement_AfterTotodile
	waitmovement 0
	return

ElmsLab_EventScript_StepAfterChikorita::
	applymovement LOCALID_PLAYER, ElmsLab_Movement_AfterChikorita
	waitmovement 0
	return

@ ---- Elm ----
ElmsLab_ProfElmScript::
	lock
	faceplayer
@ Project Ditto (area 8): after Clair, Elm gives the last of the three, by the first starter's
@ rule (the middle form, level 40). SILVER took the one strong against the player's.
	goto_if_unset FLAG_BADGE_JOHTO_8_GET, ElmsLab_EventScript_ElmNoThird
	goto_if_set FLAG_JOHTO_A8_GOT_THIRD_STARTER, ElmsLab_EventScript_ElmNoThird
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, ElmsLab_EventScript_ThirdTotodile
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, ElmsLab_EventScript_ThirdChikorita
	goto_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, ElmsLab_EventScript_ThirdCyndaquil
ElmsLab_EventScript_ElmNoThird::
	goto_if_set FLAG_JOHTO_LEFTOVER_GOT_EVERSTONE, ElmsLab_EventScript_ElmNoTogepi
	goto_if_unset FLAG_JOHTO_A1_GOT_TOGEPI_EGG, ElmsLab_EventScript_ElmNoTogepi
	setvar VAR_0x8004, 0
ElmsLab_EventScript_FindTogepi::
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_TOGEPI, ElmsLab_EventScript_ShowTogepi
	goto_if_eq VAR_RESULT, SPECIES_TOGETIC, ElmsLab_EventScript_ShowTogepi
	addvar VAR_0x8004, 1
	goto_if_lt VAR_0x8004, PARTY_SIZE, ElmsLab_EventScript_FindTogepi
ElmsLab_EventScript_ElmNoTogepi::
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 6, ElmsLab_EventScript_ElmAfterEgg
	goto_if_eq VAR_JOHTO_A1_PROGRESS, 5, ElmsLab_EventScript_ElmAfterTheft
	goto_if_eq VAR_JOHTO_A1_PROGRESS, 4, ElmsLab_EventScript_ElmAfterTheft
	goto_if_eq VAR_JOHTO_A1_PROGRESS, 3, ElmsLab_EventScript_ElmDescribesMrPokemon
	goto_if_eq VAR_JOHTO_A1_PROGRESS, 2, ElmsLab_EventScript_ElmDescribesMrPokemon
	msgbox ElmsLab_Text_LetYourMonBattle, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_ThirdTotodile::
	setvar VAR_0x8005, SPECIES_CROCONAW
	goto ElmsLab_EventScript_GiveThird

ElmsLab_EventScript_ThirdChikorita::
	setvar VAR_0x8005, SPECIES_BAYLEEF
	goto ElmsLab_EventScript_GiveThird

ElmsLab_EventScript_ThirdCyndaquil::
	setvar VAR_0x8005, SPECIES_QUILAVA

ElmsLab_EventScript_GiveThird::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox ElmsLab_Text_ThirdStarterOffer, MSGBOX_DEFAULT
	bufferspeciesname STR_VAR_1, VAR_0x8005
	givemon VAR_0x8005, 40, ITEM_SITRUS_BERRY
	goto_if_eq VAR_RESULT, MON_CANT_GIVE, ElmsLab_EventScript_ThirdNoRoom
	setflag FLAG_JOHTO_A8_GOT_THIRD_STARTER
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CHIKORITA, ElmsLab_EventScript_TakeTotodileBall
	call_if_eq VAR_JOHTO_STARTER, SPECIES_CYNDAQUIL, ElmsLab_EventScript_TakeChikoritaBall
	call_if_eq VAR_JOHTO_STARTER, SPECIES_TOTODILE, ElmsLab_EventScript_TakeCyndaquilBall
	playfanfare MUS_OBTAIN_ITEM
	message ElmsLab_Text_ReceivedStarter
	waitmessage
	waitfanfare
@ Project Ditto: NEW LINE for Sasha's review
	msgbox ElmsLab_Text_ThirdStarterAfter, MSGBOX_DEFAULT
@ Project Ditto: NEW LINE for Sasha's review (where to find SILVER for his EGG)
	call_if_unset FLAG_JOHTO_STORY_GOT_RIVAL_EGG, ElmsLab_EventScript_HintSilver
	release
	end

ElmsLab_EventScript_HintSilver::
	msgbox ElmsLab_Text_HintSilver, MSGBOX_DEFAULT
	return

ElmsLab_EventScript_TakeTotodileBall::
	removeobject LOCALID_ELMS_LAB_BALL_TOTODILE
	setflag FLAG_JOHTO_HIDE_TOTODILE_POKEBALL_IN_ELMS_LAB
	return

ElmsLab_EventScript_TakeChikoritaBall::
	removeobject LOCALID_ELMS_LAB_BALL_CHIKORITA
	setflag FLAG_JOHTO_HIDE_CHIKORITA_POKEBALL_IN_ELMS_LAB
	return

ElmsLab_EventScript_TakeCyndaquilBall::
	removeobject LOCALID_ELMS_LAB_BALL_CYNDAQUIL
	setflag FLAG_JOHTO_HIDE_CYNDAQUIL_POKEBALL_IN_ELMS_LAB
	return

ElmsLab_EventScript_ThirdNoRoom::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox ElmsLab_Text_ThirdStarterNoRoom, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_ElmDescribesMrPokemon::
	msgbox ElmsLab_Text_DescribesMrPokemon, MSGBOX_DEFAULT
	release
	end

@ Crystal's ElmAfterTheftScript: the egg is handed in, Elm is amazed, and the road opens.
ElmsLab_EventScript_ElmAfterTheft::
	msgbox ElmsLab_Text_AfterTheft1, MSGBOX_DEFAULT
	checkitem ITEM_MYSTERY_EGG
	goto_if_eq VAR_RESULT, FALSE, ElmsLab_EventScript_NoEggYet
	msgbox ElmsLab_Text_AfterTheft2, MSGBOX_DEFAULT
	removeitem ITEM_MYSTERY_EGG
	call_if_eq VAR_FACING, DIR_EAST, ElmsLab_EventScript_ElmStartsRight
	call_if_ne VAR_FACING, DIR_EAST, ElmsLab_EventScript_ElmStartsUp
	msgbox ElmsLab_Text_AfterTheft3, MSGBOX_DEFAULT
	call_if_eq VAR_FACING, DIR_EAST, ElmsLab_EventScript_ElmReturnsLeft
	call_if_ne VAR_FACING, DIR_EAST, ElmsLab_EventScript_ElmReturnsDown
	msgbox ElmsLab_Text_AfterTheft4, MSGBOX_DEFAULT
@ Project Ditto: NEW LINE for Sasha's review (Crystal's POKeDEX line reworded: the player already owns one)
	msgbox ElmsLab_Text_AfterTheft5, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A1_GAVE_EGG_TO_ELM
	@ Crystal's ElmsLab.asm sets EVENT_ROUTE_30_BATTLE (hides the battle) and clears the Joey hide flag here
	@ (not when the starter is taken, as the brief says). The same flag lifts the Route 30 blocker.
	clearflag FLAG_JOHTO_HIDE_ROUTE_30_YOUNGSTER_JOEY
	setflag FLAG_JOHTO_HIDE_ROUTE_30_BATTLE
	msgbox ElmsLab_Text_AfterTheft6, MSGBOX_DEFAULT
	setvar VAR_JOHTO_A1_PROGRESS, 6
	release
	end

ElmsLab_EventScript_ElmStartsRight::
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmStartRight
	waitmovement 0
	return

ElmsLab_EventScript_ElmStartsUp::
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmStartUp
	waitmovement 0
	return

ElmsLab_EventScript_ElmReturnsLeft::
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmReturnLeft
	waitmovement 0
	return

ElmsLab_EventScript_ElmReturnsDown::
	applymovement LOCALID_ELMS_LAB_ELM, ElmsLab_Movement_ElmReturnDown
	waitmovement 0
	return

ElmsLab_EventScript_NoEggYet::
	release
	end

@ After the egg: the Violet clue, the Togepi egg's progress, then idle talk.
ElmsLab_EventScript_ElmAfterEgg::
	goto_if_set FLAG_JOHTO_A1_GOT_TOGEPI_EGG, ElmsLab_EventScript_ElmWaitingEggHatch
	goto_if_set FLAG_BADGE_JOHTO_1_GET, ElmsLab_EventScript_ElmAideHasEgg
	msgbox ElmsLab_Text_StudyingEgg, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_ElmAideHasEgg::
	msgbox ElmsLab_Text_AideHasEgg, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_ElmWaitingEggHatch::
	msgbox ElmsLab_Text_WaitingEggHatch, MSGBOX_DEFAULT
	release
	end

@ ---- the aide ----
ElmsLab_ElmsAideScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GOT_TOGEPI_EGG, ElmsLab_EventScript_AideAfterTheft
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 6, ElmsLab_EventScript_AideExplainBalls
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 4, ElmsLab_EventScript_AideTheft
	msgbox ElmsLab_Text_AideAlwaysBusy, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_AideTheft::
	msgbox ElmsLab_Text_AideTheft, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_AideExplainBalls::
	msgbox ElmsLab_Text_AideExplainBalls, MSGBOX_DEFAULT
	release
	end

ElmsLab_EventScript_AideAfterTheft::
	msgbox ElmsLab_Text_AideAfterTheft, MSGBOX_DEFAULT
	release
	end

@ Leaving after the starter: the aide hurries over with two FULL RESTOREs (Crystal gives a POTION).
ElmsLab_EventScript_AidePotionLeft::
	lockall
	setvar VAR_0x8004, 0
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksRight1
	goto ElmsLab_EventScript_AideGivesPotion
	end

ElmsLab_EventScript_AidePotionRight::
	lockall
	setvar VAR_0x8004, 1
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksRight2
	goto ElmsLab_EventScript_AideGivesPotion
	end

ElmsLab_EventScript_AideGivesPotion::
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox ElmsLab_Text_AideGivePotion, MSGBOX_DEFAULT
	giveitem ITEM_FULL_RESTORE, 2
	goto_if_eq VAR_RESULT, FALSE, ElmsLab_EventScript_AideBagFull
	msgbox ElmsLab_Text_AideAlwaysBusy, MSGBOX_DEFAULT
	setvar VAR_JOHTO_A1_PROGRESS, 3
	call_if_eq VAR_0x8004, 0, ElmsLab_EventScript_AideWalksBack1
	call_if_eq VAR_0x8004, 1, ElmsLab_EventScript_AideWalksBack2
	releaseall
	end

@ The aide goes back to work either way (Crystal); the trigger offers the gift again later.
ElmsLab_EventScript_AideBagFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	call_if_eq VAR_0x8004, 0, ElmsLab_EventScript_AideWalksBack1
	call_if_eq VAR_0x8004, 1, ElmsLab_EventScript_AideWalksBack2
	releaseall
	end

@ ten ULTRA BALLs (Crystal: five POKe BALLs), after the egg is in Elm's hands (AideScript_WalkBalls1/2)
ElmsLab_EventScript_AideBallsLeft::
	lockall
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksRight1
	setvar VAR_0x8004, 0
	goto ElmsLab_EventScript_AideGivesBalls
	end

ElmsLab_EventScript_AideBallsRight::
	lockall
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksRight2
	setvar VAR_0x8004, 1
	goto ElmsLab_EventScript_AideGivesBalls
	end

ElmsLab_EventScript_AideGivesBalls::
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
	waitmovement 0
	msgbox ElmsLab_Text_AideGiveBalls, MSGBOX_DEFAULT
	giveitem ITEM_ULTRA_BALL, 10
	goto_if_eq VAR_RESULT, FALSE, ElmsLab_EventScript_AideBagFull
	msgbox ElmsLab_Text_AideExplainBalls, MSGBOX_DEFAULT
	setvar VAR_JOHTO_A1_PROGRESS, 7
	call_if_eq VAR_0x8004, 0, ElmsLab_EventScript_AideWalksBack1
	call_if_eq VAR_0x8004, 1, ElmsLab_EventScript_AideWalksBack2
	releaseall
	end

ElmsLab_EventScript_AideWalksBack1::
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksLeft1
	waitmovement 0
	return

ElmsLab_EventScript_AideWalksBack2::
	applymovement LOCALID_ELMS_LAB_AIDE, ElmsLab_Movement_AideWalksLeft2
	waitmovement 0
	return

@ ---- the officer: he comes in once MR.POKEMON's news has reached the lab ----
ElmsLab_EventScript_MeetCopLeft::
	lockall
	applymovement LOCALID_PLAYER, ElmsLab_Movement_CopStepLeft
	waitmovement 0
	goto ElmsLab_EventScript_MeetCop
	end

ElmsLab_EventScript_MeetCopRight::
	lockall
	goto ElmsLab_EventScript_MeetCop
	end

ElmsLab_EventScript_MeetCop::
	applymovement LOCALID_PLAYER, ElmsLab_Movement_CopWalkUp
	waitmovement 0
	goto ElmsLab_CopScript
	end

ElmsLab_CopScript::
	lockall
	applymovement LOCALID_ELMS_LAB_COP, Common_Movement_FaceLeft
	waitmovement 0
	msgbox ElmsLab_Text_Officer1, MSGBOX_DEFAULT
@ Project Ditto: NEW LINE for Sasha's review (Crystal opens the naming screen here; the rival is always SILVER)
	msgbox ElmsLab_Text_OfficerName, MSGBOX_DEFAULT
	msgbox ElmsLab_Text_Officer2, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_COP, ElmsLab_Movement_OfficerLeaves
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_ELMS_LAB_COP
	setflag FLAG_JOHTO_HIDE_COP_IN_ELMS_LAB
	setvar VAR_JOHTO_A1_PROGRESS, 5
	releaseall
	end

@ ---- the healing machine, the window ----
ElmsLab_HealingMachine::
	lockall
	goto_if_unset FLAG_JOHTO_STORY_GOT_STARTER, ElmsLab_EventScript_HealingMachineNo
	msgbox ElmsLab_Text_Healing2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, ElmsLab_EventScript_HealingMachineDone
	call Common_EventScript_OutOfCenterPartyHeal
ElmsLab_EventScript_HealingMachineDone::
	releaseall
	end

ElmsLab_EventScript_HealingMachineNo::
	msgbox ElmsLab_Text_Healing1, MSGBOX_DEFAULT
	releaseall
	end

ElmsLab_Window::
	lockall
	goto_if_set FLAG_JOHTO_VISITED_VIOLET_CITY, ElmsLab_EventScript_WindowNormal
	goto_if_ge VAR_JOHTO_A1_PROGRESS, 4, ElmsLab_EventScript_WindowBreakIn
ElmsLab_EventScript_WindowNormal::
	msgbox ElmsLab_Text_Window1, MSGBOX_DEFAULT
	releaseall
	end

ElmsLab_EventScript_WindowBreakIn::
	msgbox ElmsLab_Text_Window2, MSGBOX_DEFAULT
	releaseall
	end

@ ---- movements ----
ElmsLab_Movement_WalkUpToElm:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	face_left
	step_end

ElmsLab_Movement_ElmStepBack:
	walk_up
	step_end

ElmsLab_Movement_ElmBackToDesk:
	walk_right
	walk_right
	walk_up
	face_down
	step_end

ElmsLab_Movement_ElmStartUp:
	lock_facing_direction
	walk_fast_up
	unlock_facing_direction
	step_end

ElmsLab_Movement_ElmReturnDown:
	lock_facing_direction
	walk_fast_down
	unlock_facing_direction
	step_end

ElmsLab_Movement_ElmStartRight:
	lock_facing_direction
	walk_fast_right
	unlock_facing_direction
	step_end

ElmsLab_Movement_ElmReturnLeft:
	lock_facing_direction
	walk_fast_left
	unlock_facing_direction
	step_end

ElmsLab_Movement_StepLeft:
	walk_left
	step_end

ElmsLab_Movement_CopStepLeft:
	walk_left
	step_end

ElmsLab_Movement_CopWalkUp:
	walk_up
	walk_up
	face_right
	step_end

ElmsLab_Movement_OfficerLeaves:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

ElmsLab_Movement_AideWalksRight1:
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_Movement_AideWalksRight2:
	walk_right
	walk_right
	walk_right
	face_up
	step_end

ElmsLab_Movement_AideWalksLeft1:
	walk_left
	walk_left
	face_down
	step_end

ElmsLab_Movement_AideWalksLeft2:
	walk_left
	walk_left
	walk_left
	face_down
	step_end

ElmsLab_Movement_AfterCyndaquil:
	walk_left
	walk_up
	face_up
	step_end

ElmsLab_Movement_AfterTotodile:
	walk_left
	walk_left
	walk_up
	face_up
	step_end

ElmsLab_Movement_AfterChikorita:
	walk_left
	walk_left
	walk_left
	walk_up
	face_up
	step_end

@ ---- new text (everything above marked NEW LINE) ----
@ Project Ditto: story thread
ElmsLab_Text_Greeting:
	.string "ELM: {PLAYER}! So you're the trainer\n"
	.string "who came all the way from KANTO!\p"
	.string "PROF. OAK told me about you.\p"
	.string "If TEAM ROCKET is in JOHTO, they're\n"
	.string "keeping quiet about it.\p"
	.string "I'm conducting new POKéMON research.\n"
	.string "May I ask a favor of you?$"

ElmsLab_Text_ChooseAPokemon:
	.string "I want you to take one of the\n"
	.string "POKéMON contained in these BALLS.\p"
	.string "They are well trained already, and\n"
	.string "they will help you on your way.\p"
	.string "Go on. Pick one!$"

ElmsLab_Text_Directions1:
	.string "MR.POKéMON lives a little bit beyond\n"
	.string "CHERRYGROVE, the next city over.\p"
	.string "It's almost a direct route there, so\n"
	.string "you can't miss it.$"

ElmsLab_Text_ReceivedStarter:
	.string "{PLAYER} received {STR_VAR_1}!$"

ElmsLab_Text_StarterSentToPC:
	.string "{STR_VAR_1} was sent to the POKéMON\n"
	.string "STORAGE SYSTEM.$"

ElmsLab_Text_OfficerName:
	.string "{PLAYER} told him what the boy had\n"
	.string "said: his name was SILVER.$"

@ Project Ditto: story thread
ElmsLab_Text_AfterTheft5:
	.string "ELM: What?!?\p"
	.string "PROF.OAK came all this way to see you?\p"
	.string "{PLAYER}, you must have really made an\n"
	.string "impression on him!\p"
	.string "He is superb at seeing the potential of\n"
	.string "people as trainers.\p"
	.string "All those BADGES already…\p"
	.string "You may have what it takes to become\n"
	.string "the CHAMPION here too.\p"
	.string "You should take the POKéMON GYM\n"
	.string "challenge.\p"
	.string "The closest GYM would be the one in\n"
	.string "VIOLET CITY.$"

ElmsLab_Text_AfterTheft6:
	.string "…{PLAYER}. The road to the championship\n"
	.string "will be a long one.\p"
	.string "Before you leave, make sure that you\n"
	.string "stop by your house.$"

ElmsLab_Text_Refused:
	.string "But… Please, I need your help!$"

ElmsLab_Text_Accepted:
	.string "Thanks, {PLAYER}!\p"
	.string "You're a great help!$"

ElmsLab_Text_ResearchAmbitions:
	.string "When I announce my findings, I'm sure\n"
	.string "we'll delve a bit deeper into the many\l"
	.string "mysteries of POKéMON.\p"
	.string "You can count on it!$"

ElmsLab_Text_GotAnEmail:
	.string "Oh, hey! I got an e-mail!\p"
	.string "……………… Hm… Uh-huh…\p"
	.string "Okay…$"

ElmsLab_Text_Mission:
	.string "Hey, listen.\p"
	.string "I have an acquaintance called MR.\n"
	.string "POKéMON.\p"
	.string "He keeps finding weird things and\n"
	.string "raving about his discoveries.\p"
	.string "Anyway, I just got an e-mail from him\n"
	.string "saying that this time it's real.\p"
	.string "It is intriguing, but we're busy with our\n"
	.string "POKéMON research…\p"
	.string "Wait!\p"
	.string "I know!\p"
	.string "{PLAYER}, can you go in our place?$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_LetYourMonBattle:
	.string "ELM: Go ahead, choose one of the BALLS.\p"
	.string "Any of them would be glad to travel\n"
	.string "with you.$"

ElmsLab_Text_WhereGoing:
	.string "ELM: Wait! Where are you going?$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_TakeCyndaquil:
	.string "ELM: This CYNDAQUIL has grown into a\n"
	.string "QUILAVA.\p"
	.string "You'll take the fire POKéMON?$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_TakeTotodile:
	.string "ELM: This TOTODILE has grown into a\n"
	.string "CROCONAW.\p"
	.string "Do you want the water POKéMON?$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_TakeChikorita:
	.string "ELM: This CHIKORITA has grown into a\n"
	.string "BAYLEEF.\p"
	.string "So, you like the grass POKéMON?$"

ElmsLab_Text_DidntChoose:
	.string "ELM: Think it over carefully.\p"
	.string "Your partner is important.$"

ElmsLab_Text_ChoseStarter:
	.string "ELM: I think that's a great POKéMON too!$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_Directions2:
	.string "That's my healing machine over there.\p"
	.string "Feel free to use it anytime.$"

ElmsLab_Text_Directions3:
	.string "{PLAYER}, I'm counting on you!$"

ElmsLab_Text_DescribesMrPokemon:
	.string "MR.POKéMON goes everywhere and finds\n"
	.string "rarities.\p"
	.string "Too bad they're just rare and not very\n"
	.string "useful…$"

ElmsLab_Text_PokeBall:
	.string "It contains a POKéMON caught by\n"
	.string "PROF.ELM.$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_Healing1:
	.string "A machine for healing POKéMON.\p"
	.string "I'd better ask PROF.ELM before using\n"
	.string "it.$"

ElmsLab_Text_Healing2:
	.string "Would you like to heal your POKéMON?$"

ElmsLab_Text_AfterTheft1:
	.string "ELM: {PLAYER}, this is terrible…\p"
	.string "Oh, yes, what was MR.POKéMON's big\n"
	.string "discovery?$"

ElmsLab_Text_AfterTheft2:
	.string "{PLAYER} handed the MYSTERY EGG to\n"
	.string "PROF.ELM.$"

ElmsLab_Text_AfterTheft3:
	.string "ELM: This?$"

ElmsLab_Text_AfterTheft4:
	.string "But… Is it a POKéMON EGG?\p"
	.string "If it is, it is a great discovery!$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_StudyingEgg:
	.string "ELM: Drop by again once you've earned\n"
	.string "a GYM BADGE here.\p"
	.string "I'll know more about that EGG by then.$"

ElmsLab_Text_AideHasEgg:
	.string "ELM: {PLAYER}? Didn't you meet my\n"
	.string "assistant?\p"
	.string "He should have met you with the EGG at\n"
	.string "VIOLET CITY's POKéMON CENTER.\p"
	.string "You must have just missed him. Try to\n"
	.string "catch him there.$"

ElmsLab_Text_WaitingEggHatch:
	.string "ELM: Hey, has that EGG changed any?$"

ElmsLab_Text_ThoughtEggHatched:
	.string "{PLAYER}? I thought the EGG hatched.\p"
	.string "Where is the POKéMON?$"

ElmsLab_Text_ShowTogepi1:
	.string "ELM: {PLAYER}, you look great!$"

ElmsLab_Text_ShowTogepi2:
	.string "What? That POKéMON!?!$"

ElmsLab_Text_ShowTogepi3:
	.string "The EGG hatched! So, POKéMON are born\n"
	.string "from EGGS…\p"
	.string "No, perhaps not all POKéMON are.\p"
	.string "Wow, there's still a lot of research to\n"
	.string "be done.$"

ElmsLab_Text_Everstone1:
	.string "Thanks, {PLAYER}! You're helping unravel\n"
	.string "POKéMON mysteries for us!\p"
	.string "I want you to have this as a token of\n"
	.string "our appreciation.$"

@ Project Ditto: NEW LINE for Sasha's review
ElmsLab_Text_Everstone2:
	.string "That's an EVERSTONE. A POKéMON holding\n"
	.string "it won't evolve.\p"
	.string "And if a parent holds it at the DAY\n"
	.string "CARE, the young take on its nature.$"

ElmsLab_Text_CallYou:
	.string "ELM: {PLAYER}, I'll call you if anything\n"
	.string "comes up.$"

ElmsLab_Text_AideAfterTheft:
	.string "…sigh… That stolen POKéMON.\p"
	.string "I wonder how it's doing.\p"
	.string "They say a POKéMON raised by a bad\n"
	.string "person turns bad itself.$"

ElmsLab_Text_AideGivePotion:
	.string "{PLAYER}, I want you to have these for\n"
	.string "your errand.$"

ElmsLab_Text_AideAlwaysBusy:
	.string "There are only two of us, so we're\n"
	.string "always busy.$"

ElmsLab_Text_AideTheft:
	.string "There was a loud noise outside…\p"
	.string "When we went to look, someone stole a\n"
	.string "POKéMON.\p"
	.string "It's unbelievable that anyone would do\n"
	.string "that!\p"
	.string "…sigh… That stolen POKéMON.\p"
	.string "I wonder how it's doing.\p"
	.string "They say a POKéMON raised by a bad\n"
	.string "person turns bad itself.$"

ElmsLab_Text_AideGiveBalls:
	.string "{PLAYER}!\p"
	.string "Use these on your POKéDEX quest!$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal explains catching)
ElmsLab_Text_AideExplainBalls:
	.string "Some of JOHTO's POKéMON only come out\n"
	.string "at night.\p"
	.string "Your POKéDEX won't be full unless you\n"
	.string "go looking after dark.$"

ElmsLab_Text_Officer1:
	.string "I heard a POKéMON was stolen here…\p"
	.string "I was just getting some information\n"
	.string "from PROF.ELM.\p"
	.string "Apparently, it was a young male with\n"
	.string "long, red hair…\p"
	.string "What?\p"
	.string "You battled a trainer like that?\p"
	.string "Did you happen to get his name?$"

ElmsLab_Text_Officer2:
	.string "OK! So SILVER was his name.\p"
	.string "Thanks for helping my investigation!$"

ElmsLab_Text_Window1:
	.string "The window's open.\p"
	.string "A pleasant breeze is blowing in.$"

ElmsLab_Text_Window2:
	.string "He broke in through here!$"

ElmsLab_Text_ThirdStarterOffer:
	.string "ELM: {PLAYER}! I heard you beat\n"
	.string "CLAIR. All eight BADGES of JOHTO!\p"
	.string "The last of my three POKéMON has been\n"
	.string "waiting for a trainer like you.\p"
	.string "Please take it with you.$"

ElmsLab_Text_ThirdStarterAfter:
	.string "ELM: Take good care of it!$"

ElmsLab_Text_HintSilver:
	.string "ELM: Oh! That red-haired boy trains\n"
	.string "in the DRAGON'S DEN these days.\l"
	.string "He was asking about EGGS.$"

ElmsLab_Text_ThirdStarterNoRoom:
	.string "ELM: You have no room for it.\n"
	.string "Make some and talk to me again.$"

@ Project Ditto (leftovers): Crystal's Togepi showing (no phone, so it is found in the party) and EVERSTONE.
ElmsLab_EventScript_ShowTogepi::
	msgbox ElmsLab_Text_ShowTogepi1, MSGBOX_DEFAULT
	applymovement LOCALID_ELMS_LAB_ELM, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox ElmsLab_Text_ShowTogepi2, MSGBOX_DEFAULT
	msgbox ElmsLab_Text_ShowTogepi3, MSGBOX_DEFAULT
	msgbox ElmsLab_Text_Everstone1, MSGBOX_DEFAULT
	checkitemspace ITEM_EVERSTONE
	goto_if_eq VAR_RESULT, FALSE, ElmsLab_EventScript_EverstoneNoRoom
	giveitem ITEM_EVERSTONE
	msgbox ElmsLab_Text_Everstone2, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_LEFTOVER_GOT_EVERSTONE
	release
	end

ElmsLab_EventScript_EverstoneNoRoom::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	release
	end

ElmsLab_TravelTip1::
	msgbox ElmsLab_Text_TravelTip1, MSGBOX_SIGN
	end

ElmsLab_TravelTip2::
	msgbox ElmsLab_Text_TravelTip2, MSGBOX_SIGN
	end

ElmsLab_TravelTip3::
	msgbox ElmsLab_Text_TravelTip3, MSGBOX_SIGN
	end

ElmsLab_TravelTip4::
	msgbox ElmsLab_Text_TravelTip4, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review (Crystal's four travel tips teach START, SAVE and buttons)
ElmsLab_Text_TravelTip1:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 1:\p"
	.string "A fruit tree that has been picked bears\n"
	.string "again the next day.$"

ElmsLab_Text_TravelTip2:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 2:\p"
	.string "KURT of AZALEA TOWN can make special\n"
	.string "BALLS out of APRICORNS.$"

ElmsLab_Text_TravelTip3:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 3:\p"
	.string "Some POKéMON only fall out of trees\n"
	.string "when HEADBUTT shakes them.$"

ElmsLab_Text_TravelTip4:
	.string "{PLAYER} opened a book.\p"
	.string "Travel Tip 4:\p"
	.string "In JOHTO, morning, day and night each\n"
	.string "bring out different POKéMON.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for ElmsLab, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): ElmsLabMeetElmScene, SCENE_ELMSLAB_MEET_ELM
@ Crystal scene script not ported (story state): ElmsLabNoop1Scene, SCENE_ELMSLAB_CANT_LEAVE
@ Crystal scene script not ported (story state): ElmsLabNoop2Scene, SCENE_ELMSLAB_NOOP
@ Crystal scene script not ported (story state): ElmsLabNoop3Scene, SCENE_ELMSLAB_MEET_OFFICER
@ Crystal scene script not ported (story state): ElmsLabNoop4Scene, SCENE_ELMSLAB_UNUSED
@ Crystal scene script not ported (story state): ElmsLabNoop5Scene, SCENE_ELMSLAB_AIDE_GIVES_POTION
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, ElmsLabMoveElmCallback
@ Crystal trigger not placed: (4, 6) SCENE_ELMSLAB_CANT_LEAVE -> LabTryToLeaveScript
@ Crystal trigger not placed: (5, 6) SCENE_ELMSLAB_CANT_LEAVE -> LabTryToLeaveScript
@ Crystal trigger not placed: (4, 5) SCENE_ELMSLAB_MEET_OFFICER -> MeetCopScript
@ Crystal trigger not placed: (5, 5) SCENE_ELMSLAB_MEET_OFFICER -> MeetCopScript2
@ Crystal trigger not placed: (4, 8) SCENE_ELMSLAB_AIDE_GIVES_POTION -> AideScript_WalkPotion1
@ Crystal trigger not placed: (5, 8) SCENE_ELMSLAB_AIDE_GIVES_POTION -> AideScript_WalkPotion2
@ Crystal trigger not placed: (4, 8) SCENE_ELMSLAB_AIDE_GIVES_POKE_BALLS -> AideScript_WalkBalls1
@ Crystal trigger not placed: (5, 8) SCENE_ELMSLAB_AIDE_GIVES_POKE_BALLS -> AideScript_WalkBalls2

ElmsLab_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

ElmsLab_Trashcan::
	msgbox ElmsLab_TrashcanText, MSGBOX_SIGN
	end

ElmsLab_PC::
	msgbox ElmsLab_PCText, MSGBOX_SIGN
	end

ElmsLab_TrashcanText:
	.string "The wrapper from the snack PROF.ELM\n"
	.string "ate is in there…$"

ElmsLab_PCText:
	.string "OBSERVATIONS ON POKéMON EVOLUTION\n"
	.string "…It says on the screen…$"
@ END ditto:import_crystal_events
