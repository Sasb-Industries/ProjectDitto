
@ ---- Area 2 hand scripts (Project Ditto). Object numbers are Crystal's object order, which the importer keeps.
.set KurtsHouse_Obj_Kurt1, 1

@ Crystal's Kurt1. Before the Slowpoke Well he tells the player to wait, then runs off to the Well (the guard at
@ its door leaves); after it he gives a LURE BALL once and then makes a BALL from each APRICORN on the spot.
@ Project Ditto placeholder: Celebi chain (area 9) -- Kurt's GS BALL lines (Kurt2, EVENT_CAN_GIVE_GS_BALL_TO_KURT) are not ported here.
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
	applymovement KurtsHouse_Obj_Kurt1, KurtsHouse_Movement_KurtExit
	waitmovement 0
	return

KurtsHouse_Kurt1_RunAround::
	applymovement OBJ_EVENT_ID_PLAYER, KurtsHouse_Movement_PlayerFaceDown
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

KurtsHouse_Text_KurtsHouseKurtMakingBallsMustWaitText:
	.string "Hm? Who are you?\p"
	.string "{PLAYER}, eh? You want me to make some\n"
	.string "BALLS?\p"
	.string "Sorry, but that'll have to wait.\p"
	.string "Do you know TEAM ROCKET? Ah, don't\n"
	.string "worry. I'll tell you anyhow.\p"
	.string "TEAM ROCKET's an evil gang that uses\n"
	.string "POKéMON for their dirty work.\p"
	.string "They're supposed to have disbanded\n"
	.string "three years ago.\p"
	.string "Anyway, they're at the WELL, cutting\n"
	.string "off SLOWPOKETAILS for sale!\p"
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

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for KurtsHouse, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, KurtsHouseKurtCallback

KurtsHouse_MapScripts::
	.byte 0

KurtsHouse_Slowpoke::
	lock
	faceplayer
	playmoncry SPECIES_SLOWPOKE, CRY_MODE_NORMAL
	msgbox KurtsHouse_SlowpokeText, MSGBOX_DEFAULT
	waitmoncry
	release
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal Kurt2)
KurtsHouse_Kurt2::
	msgbox KurtsHouse_KurtImCheckingItNowText_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (cutscene: turnobject; Crystal KurtsGranddaughter2)
KurtsHouse_KurtsGranddaughter2::
	msgbox KurtsHouse_KurtsGranddaughterHelpText_Placeholder, MSGBOX_NPC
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

KurtsHouse_KurtImCheckingItNowText_Placeholder:
	.string "I'm checking it now.$"

KurtsHouse_KurtsGranddaughterHelpText_Placeholder:
	.string "I get to help Grandpa now!$"

KurtsHouse_OakPhotoText:
	.string "…A young PROF. OAK?$"

KurtsHouse_CelebiStatueText:
	.string "It's a statue of the forest's\n"
	.string "protector.$"
@ END ditto:import_crystal_events
