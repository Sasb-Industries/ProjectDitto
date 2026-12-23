@ Project Ditto: the egg incubator (src/ditto_incubator.c). One incubator, reached from every
@ Pokemon Center: upstairs, or on Johto's ground floor, where there is no upstairs.

DittoIncubator_EventScript::
	lockall
	playse SE_PC_ON
	specialvar VAR_RESULT, DittoIncubatorAnyReady
	call_if_eq VAR_RESULT, TRUE, DittoIncubator_EventScript_SayReady
@ Project Ditto: NEW LINE for Sasha's review
	message DittoIncubator_Text_WhatToDo
	waitmessage
	multichoice 0, 0, MULTI_DITTO_INCUBATOR, FALSE
	switch VAR_RESULT
	case 0, DittoIncubator_EventScript_PutIn
	case 1, DittoIncubator_EventScript_Check
DittoIncubator_EventScript_Exit::
	closemessage
	releaseall
	end

DittoIncubator_EventScript_SayReady::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_Ready
	return

DittoIncubator_EventScript_PutIn::
	specialvar VAR_RESULT, DittoIncubatorEggCount
	goto_if_eq VAR_RESULT, DITTO_INCUBATOR_SIZE, DittoIncubator_EventScript_Full
	specialvar VAR_RESULT, DittoPartyHasEgg
	goto_if_eq VAR_RESULT, FALSE, DittoIncubator_EventScript_NoEgg
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_WhichEgg
	special ChoosePartyMon
	waitstate
	goto_if_ge VAR_0x8004, PARTY_SIZE, DittoIncubator_EventScript_Exit
	specialvar VAR_RESULT, DittoIncubatorPutIn
	goto_if_eq VAR_RESULT, FALSE, DittoIncubator_EventScript_OnlyEggs
	playse SE_SUCCESS
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_PutIn
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_Full::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_Full
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_NoEgg::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_NoEgg
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_OnlyEggs::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_OnlyEggs
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_Check::
	specialvar VAR_RESULT, DittoIncubatorEggCount
	switch VAR_RESULT
	case 1, DittoIncubator_EventScript_List1
	case 2, DittoIncubator_EventScript_List2
	case 3, DittoIncubator_EventScript_List3
	case 4, DittoIncubator_EventScript_List4
	case 5, DittoIncubator_EventScript_List5
	case 6, DittoIncubator_EventScript_List6
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_Empty
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_List1::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_1, FALSE
	goto_if_ge VAR_RESULT, 1, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_List2::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_2, FALSE
	goto_if_ge VAR_RESULT, 2, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_List3::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_3, FALSE
	goto_if_ge VAR_RESULT, 3, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_List4::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_4, FALSE
	goto_if_ge VAR_RESULT, 4, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_List5::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_5, FALSE
	goto_if_ge VAR_RESULT, 5, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_List6::
	multichoice 0, 0, MULTI_DITTO_INCUBATOR_6, FALSE
	goto_if_ge VAR_RESULT, 6, DittoIncubator_EventScript_Exit
	goto DittoIncubator_EventScript_Look

DittoIncubator_EventScript_Look::
	copyvar VAR_0x8005, VAR_RESULT
	special DittoIncubatorLook
	msgbox gStringVar4
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_TakeOut, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, DittoIncubator_EventScript_Exit
	specialvar VAR_RESULT, DittoIncubatorTakeOut
	goto_if_eq VAR_RESULT, 0, DittoIncubator_EventScript_NoRoom
	goto_if_eq VAR_RESULT, 2, DittoIncubator_EventScript_Hatch
	playse SE_SUCCESS
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_TookOut
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_NoRoom::
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_NoRoom
	goto DittoIncubator_EventScript_Exit

DittoIncubator_EventScript_Hatch::
	incrementgamestat GAME_STAT_HATCHED_EGGS
	msgbox Text_EggHatchHuh, MSGBOX_DEFAULT
	special EggHatch
	waitstate
	releaseall
	end

@ Called after a script hands over an egg: says so if the incubator took it.
DittoIncubator_EventScript_TellIfSent::
	specialvar VAR_0x8004, DittoEggWentToIncubator
	goto_if_eq VAR_0x8004, FALSE, Common_EventScript_NopReturn
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_SentThere
	return

@ Called after a gift egg: says where it went if it did not reach the party.
DittoIncubator_EventScript_TellWhereSent::
	call DittoIncubator_EventScript_TellIfSent
	specialvar VAR_0x8004, DittoEggWentToPC
	goto_if_eq VAR_0x8004, FALSE, Common_EventScript_NopReturn
	bufferboxname STR_VAR_1, VAR_PC_BOX_TO_SEND_MON
@ Project Ditto: NEW LINE for Sasha's review
	msgbox DittoIncubator_Text_SentToPC
	return

DittoIncubator_Text_SentToPC:
	.string "There was no other room, so the EGG\n"
	.string "was sent to {STR_VAR_1} in the PC.$"

DittoIncubator_Text_WhatToDo:
	.string "It's an EGG incubator.$"

DittoIncubator_Text_Ready:
	.string "An EGG is ready to hatch!$"

DittoIncubator_Text_WhichEgg:
	.string "Which EGG will you put in?$"

DittoIncubator_Text_PutIn:
	.string "You put the EGG in the incubator.$"

DittoIncubator_Text_Full:
	.string "The incubator is full.$"

DittoIncubator_Text_NoEgg:
	.string "You have no EGG with you.$"

DittoIncubator_Text_OnlyEggs:
	.string "Only EGGS can go in the incubator.$"

DittoIncubator_Text_Empty:
	.string "There are no EGGS in the incubator.$"

DittoIncubator_Text_TakeOut:
	.string "Take out this EGG?$"

DittoIncubator_Text_TookOut:
	.string "{PLAYER} took the EGG.$"

DittoIncubator_Text_NoRoom:
	.string "There's no room in your party.$"

DittoIncubator_Text_SentThere:
	.string "Your party is full, so the EGG went\n"
	.string "to the POKéMON CENTER's incubator.$"
