@ Project Ditto: Pewter Museum 1F, hand-scripted from FireRed (kanto_scripting.md, area 1): the ¥50
@ entrance fee (paid once per visit to Pewter, VAR_KANTO_PEWTER_MUSEUM_SCENE), the Old Amber, the
@ guides. The Seismic Toss tutor stays a stub (move tutors are not part of this pass).

PewterCity_Museum_1F_EventScript_Scientist1::
	lock
	faceplayer
	goto_if_eq VAR_FACING, DIR_WEST, PewterCity_Museum_1F_EventScript_Scientist1BehindCounter
	goto_if_eq VAR_FACING, DIR_SOUTH, PewterCity_Museum_1F_EventScript_Scientist1BehindCounter
	goto_if_eq VAR_FACING, DIR_NORTH, PewterCity_Museum_1F_EventScript_Scientist1BehindCounter
	msgbox PewterCity_Museum_1F_Text_PleaseEnjoyYourself
	release
	end

PewterCity_Museum_1F_EventScript_Scientist1BehindCounter::
	msgbox PewterCity_Museum_1F_Text_DoYouKnowWhatAmberIs, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Museum_1F_EventScript_AmberHasGeneticMatter
	goto_if_eq VAR_RESULT, NO, PewterCity_Museum_1F_EventScript_ExplainAmber
	end

PewterCity_Museum_1F_EventScript_AmberHasGeneticMatter::
	msgbox PewterCity_Museum_1F_Text_AmberContainsGeneticMatter
	applymovement LOCALID_MUSEUM_SCIENTIST1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PewterCity_Museum_1F_EventScript_ExplainAmber::
	msgbox PewterCity_Museum_1F_Text_AmberIsFossilizedSap
	applymovement LOCALID_MUSEUM_SCIENTIST1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PewterCity_Museum_1F_EventScript_EntranceTriggerLeft::
	lockall
	setvar VAR_TEMP_1, 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto PewterCity_Museum_1F_EventScript_EntranceTrigger
	end

PewterCity_Museum_1F_EventScript_EntranceTriggerMid::
	lockall
	setvar VAR_TEMP_1, 1
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto PewterCity_Museum_1F_EventScript_EntranceTrigger
	end

PewterCity_Museum_1F_EventScript_EntranceTriggerRight::
	lockall
	setvar VAR_TEMP_1, 2
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto PewterCity_Museum_1F_EventScript_EntranceTrigger
	end

PewterCity_Museum_1F_EventScript_EntranceTrigger::
	showmoneybox 0, 0
	msgbox PewterCity_Museum_1F_Text_Its50YForChildsTicket, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PewterCity_Museum_1F_EventScript_TryPayForTicket
	msgbox PewterCity_Museum_1F_Text_ComeAgain
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, PewterCity_Museum_1F_Movement_ForcePlayerExit
	waitmovement 0
	releaseall
	end

PewterCity_Museum_1F_EventScript_TryPayForTicket::
	checkmoney 50
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Museum_1F_EventScript_NotEnoughMoney
	closemessage
	call_if_eq VAR_TEMP_1, 0, PewterCity_Museum_1F_EventScript_PlayerApproachCounterLeft
	call_if_eq VAR_TEMP_1, 1, PewterCity_Museum_1F_EventScript_PlayerApproachCounterMid
	call_if_eq VAR_TEMP_1, 2, PewterCity_Museum_1F_EventScript_PlayerApproachCounterRight
	playse SE_SHOP
	removemoney 50
	updatemoneybox
	waitse
	msgbox PewterCity_Museum_1F_Text_Right50YThankYou
	setvar VAR_KANTO_PEWTER_MUSEUM_SCENE, 1
	hidemoneybox
	releaseall
	end

PewterCity_Museum_1F_EventScript_PlayerApproachCounterLeft::
	applymovement LOCALID_PLAYER, PewterCity_Museum_1F_Movement_ApproachCounterLeft
	waitmovement 0
	return

PewterCity_Museum_1F_EventScript_PlayerApproachCounterMid::
	applymovement LOCALID_PLAYER, PewterCity_Museum_1F_Movement_ApproachCounterMid
	waitmovement 0
	return

PewterCity_Museum_1F_EventScript_PlayerApproachCounterRight::
	applymovement LOCALID_PLAYER, PewterCity_Museum_1F_Movement_ApproachCounterRight
	waitmovement 0
	return

PewterCity_Museum_1F_EventScript_NotEnoughMoney::
	msgbox PewterCity_Museum_1F_Text_DontHaveEnoughMoney
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, PewterCity_Museum_1F_Movement_ForcePlayerExit
	waitmovement 0
	releaseall
	end

PewterCity_Museum_1F_Movement_ForcePlayerExit::
	walk_down
	step_end

PewterCity_Museum_1F_Movement_ApproachCounterLeft::
	walk_right
	walk_right
	delay_8
	walk_in_place_right
	step_end

PewterCity_Museum_1F_Movement_ApproachCounterMid::
	walk_right
	delay_8
	walk_in_place_right
	step_end

PewterCity_Museum_1F_Movement_ApproachCounterRight::
	delay_8
	walk_in_place_right
	step_end

@ Project Ditto: after INDIGO he hands over the Mt. Moon fossil the player left behind, once
@ (decided 2026-12-21). FLAG_KANTO_GOT_DOME_FOSSIL is set only when the DOME one was taken.
PewterCity_Museum_1F_EventScript_Scientist2::
	lock
	faceplayer
	goto_if_unset FLAG_DITTO_INDIGO_CLEARED, PewterCity_Museum_1F_EventScript_Scientist2Plain
	goto_if_unset FLAG_KANTO_GOT_FOSSIL_FROM_MT_MOON, PewterCity_Museum_1F_EventScript_Scientist2Plain
	goto_if_set FLAG_DITTO_SECOND_FOSSIL, PewterCity_Museum_1F_EventScript_Scientist2Plain
	msgbox PewterCity_Museum_1F_Text_SecondFossilOffer
	goto_if_set FLAG_KANTO_GOT_DOME_FOSSIL, PewterCity_Museum_1F_EventScript_GiveHelixLater
	checkitemspace ITEM_DOME_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Museum_1F_EventScript_NoRoomForFossil
	setflag FLAG_DITTO_SECOND_FOSSIL
	giveitem ITEM_DOME_FOSSIL
	release
	end

PewterCity_Museum_1F_EventScript_GiveHelixLater::
	checkitemspace ITEM_HELIX_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Museum_1F_EventScript_NoRoomForFossil
	setflag FLAG_DITTO_SECOND_FOSSIL
	giveitem ITEM_HELIX_FOSSIL
	release
	end

PewterCity_Museum_1F_EventScript_NoRoomForFossil::
	msgbox PewterCity_Museum_1F_Text_DontHaveSpaceForThis
	release
	end

PewterCity_Museum_1F_EventScript_Scientist2Plain::
	msgbox PewterCity_Museum_1F_Text_WeHaveTwoFossilsOnExhibit
	release
	end

@ Project Ditto: NEW LINE for Sasha's review
PewterCity_Museum_1F_Text_SecondFossilOffer:
	.string "You reached the INDIGO LEAGUE!\p"
	.string "We dug up the other fossil from\n"
	.string "MT. MOON. Please, take it.$"

PewterCity_Museum_1F_EventScript_OldMan::
	msgbox PewterCity_Museum_1F_Text_ShouldBeGratefulForLongLife, MSGBOX_NPC
	end

PewterCity_Museum_1F_EventScript_OldAmberScientist::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_OLD_AMBER, PewterCity_Museum_1F_EventScript_AlreadyGotOldAmber
	msgbox PewterCity_Museum_1F_Text_WantYouToGetAmberExamined
	checkitemspace ITEM_OLD_AMBER
	goto_if_eq VAR_RESULT, FALSE, PewterCity_Museum_1F_EventScript_NoRoomForOldAmber
	setflag FLAG_KANTO_GOT_OLD_AMBER
	removeobject LOCALID_OLD_AMBER
	giveitem ITEM_OLD_AMBER
	release
	end

PewterCity_Museum_1F_EventScript_NoRoomForOldAmber::
	msgbox PewterCity_Museum_1F_Text_DontHaveSpaceForThis
	release
	end

PewterCity_Museum_1F_EventScript_AlreadyGotOldAmber::
	msgbox PewterCity_Museum_1F_Text_GetOldAmberChecked
	release
	end

PewterCity_Museum_1F_EventScript_OldAmber::
	msgbox PewterCity_Museum_1F_Text_BeautifulPieceOfAmber, MSGBOX_NPC
	end

@ FireRed shows a picture of the fossil (special OpenMuseumFossilPic, not in Emerald); text only here.
PewterCity_Museum_1F_EventScript_AerodactylFossil::
	lockall
	msgbox PewterCity_Museum_1F_Text_AerodactylFossil
	releaseall
	end

PewterCity_Museum_1F_EventScript_KabutopsFossil::
	lockall
	msgbox PewterCity_Museum_1F_Text_KabutopsFossil
	releaseall
	end

PewterCity_Museum_1F_Text_Its50YForChildsTicket:
	.string "Yes, yes.\n"
	.string "It's ¥50 for a child's ticket.\p"
	.string "Would you like to come in?$"

PewterCity_Museum_1F_Text_ComeAgain:
	.string "Come again!$"

PewterCity_Museum_1F_Text_Right50YThankYou:
	.string "Right, ¥50!\n"
	.string "Thank you!$"

PewterCity_Museum_1F_Text_DontHaveEnoughMoney:
	.string "You don't have enough money.$"

PewterCity_Museum_1F_Text_PleaseEnjoyYourself:
	.string "Please enjoy yourself.$"

PewterCity_Museum_1F_Text_DoYouKnowWhatAmberIs:
	.string "You can't sneak in the back way!\n"
	.string "Nice try, kid, but no.\p"
	.string "Oh, whatever!\n"
	.string "Do you know what AMBER is?$"

PewterCity_Museum_1F_Text_AmberContainsGeneticMatter:
	.string "AMBER contains the genetic matter\n"
	.string "of ancient POKéMON.\p"
	.string "There's a LAB somewhere trying to\n"
	.string "resurrect POKéMON from AMBER.$"

PewterCity_Museum_1F_Text_AmberIsFossilizedSap:
	.string "AMBER is actually sap, that gooey\n"
	.string "stuff that oozes from trees.\p"
	.string "The ancient sap fossilized over\n"
	.string "time to become rock-hard AMBER.$"

@ Unused

PewterCity_Museum_1F_Text_ShouldBeGratefulForLongLife:
	.string "I should be grateful for my long\n"
	.string "life.\p"
	.string "Never did I think I would get to\n"
	.string "see the bones of a dragon!$"

PewterCity_Museum_1F_Text_WantYouToGetAmberExamined:
	.string "Ssh! Listen, I need to share a\n"
	.string "secret with someone.\p"
	.string "I think that this chunk of AMBER\n"
	.string "contains POKéMON DNA!\p"
	.string "It would be a shattering scientific\n"
	.string "breakthrough if POKéMON could be\l"
	.string "resurrected from it.\p"
	.string "But, my colleagues just ignore\n"
	.string "what I have to say.\p"
	.string "So, I have a favor to ask!\p"
	.string "I want you to get this examined at\n"
	.string "a POKéMON LAB somewhere.$"


PewterCity_Museum_1F_Text_GetOldAmberChecked:
	.string "Ssh!\n"
	.string "Get the OLD AMBER checked!$"

PewterCity_Museum_1F_Text_DontHaveSpaceForThis:
	.string "You don't have space for this.$"

PewterCity_Museum_1F_Text_WeHaveTwoFossilsOnExhibit:
	.string "We have two fossils of rare,\n"
	.string "prehistoric POKéMON on exhibit.$"

PewterCity_Museum_1F_Text_BeautifulPieceOfAmber:
	.string "There is a beautiful piece of\n"
	.string "AMBER in a clear gold color.$"

PewterCity_Museum_1F_Text_AerodactylFossil:
	.string "AERODACTYL Fossil\n"
	.string "A primitive and rare POKéMON.$"

PewterCity_Museum_1F_Text_KabutopsFossil:
	.string "KABUTOPS Fossil\n"
	.string "A primitive and rare POKéMON.$"


@ FireRed's one-time SeismicToss tutor (Emerald's tutor system; texts in data/scripts/ditto_kanto_tutors.inc).
PewterCity_Museum_1F_EventScript_SeismicTossTutor::
	lock
	faceplayer
	setvar VAR_0x8005, TUTOR_MOVE_SEISMIC_TOSS
	specialvar VAR_RESULT, DittoTutorLessonsLeft
	goto_if_eq VAR_RESULT, 0, PewterCity_Museum_1F_EventScript_SeismicTossTutor_Taught
	msgbox DittoKanto_Tutor_Text_SeismicTossTeach, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PewterCity_Museum_1F_EventScript_SeismicTossTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SEISMIC_TOSS
	call MoveTutor_EventScript_ConfirmLesson
	goto_if_eq VAR_RESULT, NO, PewterCity_Museum_1F_EventScript_SeismicTossTutor_Declined
	msgbox DittoKanto_Tutor_Text_SeismicTossWhichMon, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SEISMIC_TOSS
	call MoveTutor_EventScript_OpenPartyMenu
	goto_if_eq VAR_RESULT, 0, PewterCity_Museum_1F_EventScript_SeismicTossTutor_Declined
	setvar VAR_0x8005, TUTOR_MOVE_SEISMIC_TOSS
	special DittoTutorCountLesson
PewterCity_Museum_1F_EventScript_SeismicTossTutor_Taught::
	msgbox DittoKanto_Tutor_Text_SeismicTossTaught, MSGBOX_DEFAULT
	setvar VAR_0x8005, TUTOR_MOVE_SEISMIC_TOSS
	call MoveTutor_EventScript_SayIfSpent
	release
	end

PewterCity_Museum_1F_EventScript_SeismicTossTutor_Declined::
	msgbox DittoKanto_Tutor_Text_SeismicTossDeclined, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PewterCity_Museum_1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (12, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerLeft
@ FireRed trigger not placed: (13, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerMid
@ FireRed trigger not placed: (14, 5) VAR_MAP_SCENE_PEWTER_CITY_MUSEUM_1F == 0 -> PewterCity_Museum_1F_EventScript_EntranceTriggerRight

PewterCity_Museum_1F_MapScripts::
	.byte 0

PewterCity_Museum_1F_EventScript_PokemonJournalBrock::
	lockall
	msgbox PewterCity_Museum_1F_PokemonJournal_Text_SpecialFeatureBrock
	releaseall
	end

PewterCity_Museum_1F_PokemonJournal_Text_SpecialFeatureBrock:
	.string "POKéMON JOURNAL\p"
	.string "Special Feature: PEWTER GYM\n"
	.string "LEADER BROCK!\p"
	.string "BROCK rarely laughs, but is said to\n"
	.string "be unable to stop if he starts.$"

PewterCity_Museum_1F_Text_RunningSpaceExhibitThisMonth:
	.string "This month, we're running a space\n"
	.string "exhibit.$"

PewterCity_Museum_1F_Text_WhatsSpecialAboutMoonStone:
	.string "MOON STONE, huh?\p"
	.string "What's so special about it?\n"
	.string "Looks like an ordinary rock to me.$"

PewterCity_Museum_1F_Text_BoughtColorTVForMoonLanding:
	.string "July 20, 1969!\p"
	.string "Humankind first set foot on the\n"
	.string "moon that day.\p"
	.string "I bought a color TV just so I\n"
	.string "could watch that news.$"

PewterCity_Museum_1F_Text_AskedDaddyToCatchPikachu:
	.string "I want a PIKACHU!\n"
	.string "It's so cute!\p"
	.string "I asked my daddy to catch me one!$"

PewterCity_Museum_1F_Text_PikachuSoonIPromise:
	.string "Yeah, a PIKACHU soon, I promise!$"

PewterCity_Museum_1F_Text_MeteoriteThatFellOnMtMoon:
	.string "A meteorite that fell on MT. MOON.\n"
	.string "It is thought to be a MOON STONE.$"

PewterCity_Museum_1F_Text_SpaceShuttle:
	.string "Space Shuttle$"
@ END ditto:import_frlg_events
