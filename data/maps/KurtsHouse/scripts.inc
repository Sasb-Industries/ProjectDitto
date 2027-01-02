
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order, which the importer keeps.
.set KurtsHouse_Obj_Kurt1, 1

@ Crystal's Kurt1. Before the Slowpoke Well he tells the player to wait, then runs off to the Well (the guard at
@ its door leaves); after it he gives a LURE BALL once and then makes a BALL from each APRICORN on the spot.
@ The GS BALL steps (area 9) are further down.
KurtsHouse_Kurt1::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, KurtsHouse_Kurt1_WellCleared
	msgbox KurtsHouse_Text_KurtsHouseKurtMakingBallsMustWaitText, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	setflag FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET
	call_if_eq VAR_FACING, DIR_NORTH, KurtsHouse_Kurt1_RunAround
	call_if_ne VAR_FACING, DIR_NORTH, KurtsHouse_Kurt1_RunStraight
	playse SE_EXIT
	removeobject KurtsHouse_Obj_Kurt1
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	waitse
	fadeinbgm 0
	release
	end

KurtsHouse_Kurt1_RunStraight::
	applymovement OBJ_EVENT_ID_PLAYER, KurtsHouse_Movement_PlayerFaceDown
	playse SE_M_FLY
	applymovement KurtsHouse_Obj_Kurt1, KurtsHouse_Movement_KurtExit
	waitmovement 0
	return

KurtsHouse_Kurt1_RunAround::
	applymovement OBJ_EVENT_ID_PLAYER, KurtsHouse_Movement_PlayerFaceDown
	playse SE_M_FLY
	applymovement KurtsHouse_Obj_Kurt1, KurtsHouse_Movement_KurtGoAroundAndExit
	waitmovement 0
	return

KurtsHouse_Kurt1_WellCleared::
	goto_if_set FLAG_JOHTO_A2_KURT_GAVE_LURE_BALL, KurtsHouse_Kurt1_Balls
	msgbox KurtsHouse_Text_KurtsHouseKurtHonoredToMakeBallsText, MSGBOX_DEFAULT
	checkitemspace ITEM_LURE_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	giveitem ITEM_LURE_BALL
	setflag FLAG_JOHTO_A2_KURT_GAVE_LURE_BALL
	goto KurtsHouse_Kurt1_Balls
	end

KurtsHouse_Kurt1_NoRoom::
	msgbox KurtsHouse_Text_KurtNoRoom, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Balls::
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 1, KurtsHouse_Kurt1_GsBall
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 2, KurtsHouse_Kurt1_Checked
	msgbox KurtsHouse_Text_KurtsHouseKurtBallsFromApricornsText, MSGBOX_DEFAULT
	goto KurtsHouse_Kurt1_Offer_Red
	end

KurtsHouse_Kurt1_Offer_Red::
	checkitem ITEM_RED_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Blue
	bufferitemname STR_VAR_1, ITEM_RED_APRICORN
	bufferitemname STR_VAR_2, ITEM_LEVEL_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_Blue
	checkitemspace ITEM_LEVEL_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_RED_APRICORN
	giveitem ITEM_LEVEL_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_Blue::
	checkitem ITEM_BLUE_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Yellow
	bufferitemname STR_VAR_1, ITEM_BLUE_APRICORN
	bufferitemname STR_VAR_2, ITEM_LURE_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_Yellow
	checkitemspace ITEM_LURE_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_BLUE_APRICORN
	giveitem ITEM_LURE_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_Yellow::
	checkitem ITEM_YELLOW_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Green
	bufferitemname STR_VAR_1, ITEM_YELLOW_APRICORN
	bufferitemname STR_VAR_2, ITEM_MOON_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_Green
	checkitemspace ITEM_MOON_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_YELLOW_APRICORN
	giveitem ITEM_MOON_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_Green::
	checkitem ITEM_GREEN_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_White
	bufferitemname STR_VAR_1, ITEM_GREEN_APRICORN
	bufferitemname STR_VAR_2, ITEM_FRIEND_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_White
	checkitemspace ITEM_FRIEND_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_GREEN_APRICORN
	giveitem ITEM_FRIEND_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_White::
	checkitem ITEM_WHITE_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Black
	bufferitemname STR_VAR_1, ITEM_WHITE_APRICORN
	bufferitemname STR_VAR_2, ITEM_FAST_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_Black
	checkitemspace ITEM_FAST_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_WHITE_APRICORN
	giveitem ITEM_FAST_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_Black::
	checkitem ITEM_BLACK_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Pink
	bufferitemname STR_VAR_1, ITEM_BLACK_APRICORN
	bufferitemname STR_VAR_2, ITEM_HEAVY_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_Offer_Pink
	checkitemspace ITEM_HEAVY_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_BLACK_APRICORN
	giveitem ITEM_HEAVY_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_Offer_Pink::
	checkitem ITEM_PINK_APRICORN
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoMore
	bufferitemname STR_VAR_1, ITEM_PINK_APRICORN
	bufferitemname STR_VAR_2, ITEM_LOVE_BALL
	setvar VAR_0x8004, 1
	msgbox KurtsHouse_Text_KurtTurnItIntoBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, KurtsHouse_Kurt1_NoMore
	checkitemspace ITEM_LOVE_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_NoRoom
	removeitem ITEM_PINK_APRICORN
	giveitem ITEM_LOVE_BALL
	msgbox KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Kurt1_NoMore::
	goto_if_eq VAR_0x8004, 1, KurtsHouse_Kurt1_Letdown
	release
	end

KurtsHouse_Kurt1_Letdown::
	msgbox KurtsHouse_Text_KurtsHouseKurtThatsALetdownText, MSGBOX_DEFAULT
	release
	end

@ Crystal's KurtsGranddaughter1.
KurtsHouse_KurtsGranddaughter1::
	lock
	faceplayer
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 3, KurtsHouse_Granddaughter1_Lonely
	goto_if_eq VAR_JOHTO_CELEBI_CHAIN, 4, KurtsHouse_Granddaughter1_Lonely
	goto_if_set FLAG_JOHTO_A2_SLOWPOKE_WELL_CLEARED, KurtsHouse_Granddaughter1_SlowpokeBack
	goto_if_set FLAG_JOHTO_HIDE_AZALEA_TOWN_SLOWPOKETAIL_ROCKET, KurtsHouse_Granddaughter1_Lonely
	msgbox KurtsHouse_Text_KurtsGranddaughterSlowpokeGoneText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Granddaughter1_SlowpokeBack::
	msgbox KurtsHouse_Text_KurtsGranddaughterSlowpokeBackText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Granddaughter1_Lonely::
	msgbox KurtsHouse_Text_KurtsGranddaughterLonelyText, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Movement_PlayerFaceDown:
	face_down
	step_end

KurtsHouse_Movement_KurtExit:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

KurtsHouse_Movement_KurtGoAroundAndExit:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ Project Ditto: NEW LINE for Sasha's review
KurtsHouse_Text_KurtTurnItIntoBall:
	.string "KURT: You have a {STR_VAR_1}!\n"
	.string "Shall I turn it into a {STR_VAR_2}?$"

@ Project Ditto: NEW LINE for Sasha's review
KurtsHouse_Text_KurtNoRoom:
	.string "KURT: Your BAG is full.\n"
	.string "Make some room and come back.$"

@ Project Ditto: NEW LINE for Sasha's review
KurtsHouse_Text_KurtsHouseKurtMakingBallsMustWaitText:
	.string "Hm? Who are you?\p"
	.string "{PLAYER}, eh? You want me to make some\n"
	.string "BALLS?\p"
	.string "Sorry, but that'll have to wait.\p"
	.string "Do you know TEAM ROCKET? By your face,\n"
	.string "you've met them.\p"
	.string "Then you know: an evil gang that uses\n"
	.string "POKéMON for their dirty work.\p"
	.string "I heard somebody ran them out of SILPH\n"
	.string "CO. in KANTO. Now they're down here!\p"
	.string "They're at the WELL, cutting off\n"
	.string "SLOWPOKETAILS for sale!\p"
	.string "So I'm going to go give them a lesson in\n"
	.string "pain!\p"
	.string "Hang on, SLOWPOKE! Old KURT is on his\n"
	.string "way!$"

KurtsHouse_Text_KurtsHouseKurtHonoredToMakeBallsText:
	.string "KURT: Hi, {PLAYER}!\p"
	.string "You handled yourself like a real hero at\n"
	.string "the WELL.\p"
	.string "I like your style!\p"
	.string "I would be honored to make BALLS for a\n"
	.string "trainer like you.\p"
	.string "This is all I have now, but take it.$"

KurtsHouse_Text_KurtsHouseKurtBallsFromApricornsText:
	.string "KURT: I make BALLS from APRICORNS.\p"
	.string "Collect them from trees and bring 'em to\n"
	.string "me.\p"
	.string "I'll make BALLS out of them.$"

KurtsHouse_Text_KurtsHouseKurtThatsALetdownText:
	.string "KURT: Oh… That's a letdown.$"

KurtsHouse_Text_KurtsHouseKurtTurnedOutGreatText:
	.string "KURT: That turned out great.\p"
	.string "Try catching POKéMON with it.$"

KurtsHouse_Text_KurtsGranddaughterSlowpokeGoneText:
	.string "The SLOWPOKE are gone… Were they taken\n"
	.string "away by bad people?$"

KurtsHouse_Text_KurtsGranddaughterLonelyText:
	.string "Grandpa's gone… I'm so lonely…$"

KurtsHouse_Text_KurtsGranddaughterSlowpokeBackText:
	.string "The SLOWPOKE my dad gave me came back!\n"
	.string "Its TAIL is growing back too!$"


@ Crystal's KurtsHouseRadio: the radio is dropped, so it is a line of text.
KurtsHouse_Radio::
	msgbox KurtsHouse_Text_Radio, MSGBOX_SIGN
	end

@ Project Ditto: NEW LINE for Sasha's review
KurtsHouse_Text_Radio:
	.string "A radio is playing soft music.$"

@ ---- Area 9: the GS BALL (Crystal's Kurt1 .CanGiveGSBallToKurt, Kurt2 and KurtsHouseKurtCallback).
@ KURT takes the BALL, works at his bench until the day changes, then finds it shaking and runs to AZALEA.
@ He goes on making APRICORN BALLS all the while. The bench twins and KURT stay hidden outside the check.
.set KurtsHouse_Obj_Granddaughter1, 2
.set KurtsHouse_Obj_Kurt2, 4

KurtsHouse_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, KurtsHouse_OnTransition
	.byte 0

KurtsHouse_OnTransition:
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 2, KurtsHouse_ShowCheck
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 3, KurtsHouse_ShowGone
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 4, KurtsHouse_ShowGone
	call_if_eq VAR_JOHTO_CELEBI_CHAIN, 5, KurtsHouse_ShowHome
	end

KurtsHouse_ShowCheck:
	goto_if_unset FLAG_DITTO_KURT_CHECKING_GS_BALL, KurtsHouse_ShowHome
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_1
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_2
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_2
	return

KurtsHouse_ShowGone:
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_1
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_2
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_2
	return

KurtsHouse_ShowHome:
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	clearflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_1
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_2
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_GRANDDAUGHTER_2
	return

@ Reached from Kurt1's ball menu while the chain is at 1 or 2.
KurtsHouse_Kurt1_GsBall::
	checkitem ITEM_GS_BALL
	goto_if_eq VAR_RESULT, FALSE, KurtsHouse_Kurt1_Offer_Red
	msgbox KurtsHouse_Text_KurtWhatIsThat, MSGBOX_DEFAULT
	removeitem ITEM_GS_BALL
	setflag FLAG_DITTO_KURT_CHECKING_GS_BALL
	setvar VAR_JOHTO_CELEBI_CHAIN, 2
	release
	end

KurtsHouse_Kurt1_Checked::
	goto_if_set FLAG_DITTO_KURT_CHECKING_GS_BALL, KurtsHouse_Kurt1_StillChecking
	msgbox KurtsHouse_Text_KurtShook, MSGBOX_DEFAULT
	closemessage
	fadeoutbgm 0
	applymovement KurtsHouse_Obj_Kurt1, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	call_if_eq VAR_FACING, DIR_NORTH, KurtsHouse_Kurt1_RunAround
	call_if_ne VAR_FACING, DIR_NORTH, KurtsHouse_Kurt1_RunStraight
	playse SE_EXIT
	removeobject KurtsHouse_Obj_Kurt1
	setflag FLAG_JOHTO_HIDE_KURTS_HOUSE_KURT_1
	clearflag FLAG_JOHTO_HIDE_AZALEA_TOWN_KURT
	setvar VAR_JOHTO_CELEBI_CHAIN, 3
	waitse
	fadeinbgm 0
	release
	end

KurtsHouse_Kurt1_StillChecking::
	msgbox KurtsHouse_Text_KurtChecking, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	goto KurtsHouse_Kurt1_Offer_Red
	end

KurtsHouse_Kurt2::
	lock
	faceplayer
	msgbox KurtsHouse_Text_KurtChecking, MSGBOX_DEFAULT
	applymovement KurtsHouse_Obj_Kurt2, Common_Movement_FaceUp
	waitmovement 0
	msgbox KurtsHouse_Text_KurtAhHa, MSGBOX_DEFAULT
	setvar VAR_0x8004, 0
	goto KurtsHouse_Kurt1_Offer_Red
	end

KurtsHouse_KurtsGranddaughter2::
	lock
	faceplayer
	msgbox KurtsHouse_Text_GranddaughterGsBall, MSGBOX_DEFAULT
	release
	end

KurtsHouse_Text_KurtWhatIsThat:
	.string "Wh-what is that?\p"
	.string "I've never seen one before.\p"
	.string "It looks a lot like a POKé BALL, but it\n"
	.string "appears to be something else.\p"
	.string "Let me check it for you.$"

KurtsHouse_Text_KurtChecking:
	.string "I'm checking it now.$"

KurtsHouse_Text_KurtAhHa:
	.string "Ah-ha! I see! So…$"

KurtsHouse_Text_KurtShook:
	.string "{PLAYER}!\p"
	.string "This BALL started to shake while I was\n"
	.string "checking it.\p"
	.string "There must be something to this!$"

KurtsHouse_Text_GranddaughterGsBall:
	.string "Grandpa's checking a BALL right now.\p"
	.string "So I'm waiting till he's done.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for KurtsHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, KurtsHouseKurtCallback

KurtsHouse_Slowpoke::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox KurtsHouse_SlowpokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

KurtsHouse_OakPhoto::
	msgbox KurtsHouse_OakPhotoText, MSGBOX_SIGN
	end

KurtsHouse_Bookshelf::
	goto DittoJohto_EventScript_DifficultBookshelf

KurtsHouse_CelebiStatue::
	msgbox KurtsHouse_CelebiStatueText, MSGBOX_SIGN
	end

KurtsHouse_SlowpokeText:
	.string "SLOWPOKE: … Yawn?$"

KurtsHouse_OakPhotoText:
	.string "…A young PROF. OAK?$"

KurtsHouse_CelebiStatueText:
	.string "It's a statue of the forest's\n"
	.string "protector.$"
@ END ditto:import_crystal_events
