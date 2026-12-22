@ Project Ditto: FireRed's move maniac: a BIG MUSHROOM or two TINY MUSHROOMS buys one
@ relearned move (Emerald's move relearner).
TwoIsland_House_EventScript_MoveManiac::
	lock
	faceplayer
	clearflag FLAG_TEMP_2
	clearflag FLAG_TEMP_3
	clearflag FLAG_TEMP_4
	goto_if_set FLAG_TEMP_1, TwoIsland_House_EventScript_CheckMushrooms
	msgbox TwoIsland_House_Text_TeachMonMoveForMushroom, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
TwoIsland_House_EventScript_CheckMushrooms::
	checkitem ITEM_BIG_MUSHROOM
	call_if_eq VAR_RESULT, TRUE, TwoIsland_House_EventScript_HasBig
	checkitem ITEM_TINY_MUSHROOM, 2
	call_if_eq VAR_RESULT, TRUE, TwoIsland_House_EventScript_HasTiny
	goto_if_set FLAG_TEMP_2, TwoIsland_House_EventScript_Ask
	goto_if_set FLAG_TEMP_3, TwoIsland_House_EventScript_Ask
	goto TwoIsland_House_EventScript_End

TwoIsland_House_EventScript_HasBig::
	setflag FLAG_TEMP_2
	return

TwoIsland_House_EventScript_HasTiny::
	setflag FLAG_TEMP_3
	return

TwoIsland_House_EventScript_Ask::
	msgbox TwoIsland_House_Text_WantMeToTeachMove, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TwoIsland_House_EventScript_End
TwoIsland_House_EventScript_ChooseMon::
	msgbox TwoIsland_House_Text_TutorWhichMon, MSGBOX_DEFAULT
	special ChooseMonForMoveRelearner
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, TwoIsland_House_EventScript_End
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, TwoIsland_House_EventScript_Egg
	goto_if_eq VAR_0x8005, 0, TwoIsland_House_EventScript_NoMove
	msgbox TwoIsland_House_Text_TeachWhichMove, MSGBOX_DEFAULT
	special TeachMoveRelearnerMove
	goto_if_eq VAR_0x8004, 0, TwoIsland_House_EventScript_ChooseMon
	goto_if_unset FLAG_TEMP_3, TwoIsland_House_EventScript_GiveBig
	goto_if_unset FLAG_TEMP_2, TwoIsland_House_EventScript_GiveTiny
	message TwoIsland_House_Text_IllNeedMushroomOrTwo
	waitmessage
	multichoice 0, 0, MULTI_DITTO_MUSHROOMS, TRUE
	goto_if_eq VAR_RESULT, 0, TwoIsland_House_EventScript_GiveTiny
TwoIsland_House_EventScript_GiveBig::
	removeitem ITEM_BIG_MUSHROOM
	msgbox TwoIsland_House_Text_HandedOverOneBigMushroom, MSGBOX_DEFAULT
	goto TwoIsland_House_EventScript_End

TwoIsland_House_EventScript_GiveTiny::
	removeitem ITEM_TINY_MUSHROOM, 2
	msgbox TwoIsland_House_Text_HandedOverTwoTinyMushrooms, MSGBOX_DEFAULT
	goto TwoIsland_House_EventScript_End

TwoIsland_House_EventScript_NoMove::
	msgbox TwoIsland_House_Text_NoMoveICanTeachThatMon, MSGBOX_DEFAULT
	goto TwoIsland_House_EventScript_ChooseMon

TwoIsland_House_EventScript_Egg::
	msgbox TwoIsland_House_Text_CantTeachAnEgg, MSGBOX_DEFAULT
	goto TwoIsland_House_EventScript_ChooseMon

TwoIsland_House_EventScript_End::
	msgbox TwoIsland_House_Text_NeedMushroomOrTwoToLearnMove, MSGBOX_DEFAULT
	release
	end

TwoIsland_House_Text_TeachMonMoveForMushroom:
    .string "I'm the POKéMON MOVE MANIAC.\p"
    .string "I know every single move that\n"
    .string "POKéMON learn growing up.\p"
    .string "I'm also a mushroom maniac.\p"
    .string "Bring me two TINYMUSHROOMS,\n"
    .string "or one BIG MUSHROOM.\p"
    .string "If you do that for me, I'll teach\n"
    .string "a move to one POKéMON.$"

TwoIsland_House_Text_WantMeToTeachMove:
    .string "Sniff, sniff…\n"
    .string "Hm! You smell of MUSHROOMS!\p"
    .string "Do you want me to teach a move\n"
    .string "to a POKéMON of yours?$"

TwoIsland_House_Text_TutorWhichMon:
    .string "Which POKéMON needs tutoring?$"

TwoIsland_House_Text_TeachWhichMove:
    .string "Which move should I teach?$"

TwoIsland_House_Text_NoMoveICanTeachThatMon:
    .string "Sorry…\p"
    .string "It doesn't appear as if I have a\n"
    .string "move I can teach that POKéMON.$"

TwoIsland_House_Text_IllNeedMushroomOrTwo:
    .string "Then, I'll need a MUSHROOM or two.\n"
    .string "What are you going to give me?$"

TwoIsland_House_Text_HandedOverTwoTinyMushrooms:
    .string "{PLAYER} handed over two\n"
    .string "TINYMUSHROOMS in exchange.$"

TwoIsland_House_Text_HandedOverOneBigMushroom:
    .string "{PLAYER} handed over one\n"
    .string "BIG MUSHROOM in exchange.$"

TwoIsland_House_Text_NeedMushroomOrTwoToLearnMove:
    .string "If your POKéMON need to learn a\n"
    .string "move, I need a MUSHROOM or two.$"

TwoIsland_House_Text_CantTeachAnEgg:
    .string "Hunh? There isn't a single move\n"
    .string "that I can teach an EGG.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for TwoIsland_House, translated by tools/ditto/import_frlg_events.py.

TwoIsland_House_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
