@ Project Ditto: FireRed's Route 5 Day-Care man (Sasha, 2026-12-21). He takes ONE Pokemon, kept
@ apart from the shared Day-Care (special *Route5* in src/daycare.c), with FireRed's fee.
Route5_PokemonDayCare_EventScript_DaycareMan::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, IsThereMonInRoute5Daycare
	goto_if_eq VAR_RESULT, TRUE, Route5_PokemonDayCare_EventScript_CheckOnMon
	msgbox Route5_PokemonDayCare_Text_WantMeToRaiseMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route5_PokemonDayCare_EventScript_TryGiveMon
	msgbox Route5_PokemonDayCare_Text_ComeAgain, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_TryGiveMon::
	specialvar VAR_RESULT, CountPartyNonEggMons
	goto_if_eq VAR_RESULT, 1, Route5_PokemonDayCare_EventScript_OnlyOneMonInParty
	msgbox Route5_PokemonDayCare_Text_WhichMonShouldIRaise, MSGBOX_DEFAULT
	fadescreen FADE_TO_BLACK
	hidemoneybox
	special ChooseSendDaycareMon
	showmoneybox 0, 0
	goto_if_ge VAR_0x8004, PARTY_SIZE, Route5_PokemonDayCare_EventScript_ComeAgain
	specialvar VAR_RESULT, CountPartyAliveNonEggMons_IgnoreVar0x8004Slot
	goto_if_eq VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_OnlyOneAliveMonInParty
	specialvar VAR_RESULT, IsSelectedMonHoldingMail
	goto_if_eq VAR_RESULT, TRUE, Route5_PokemonDayCare_EventScript_HoldsMail
	specialvar VAR_0x8005, GetSelectedMonNicknameAndSpecies
	msgbox Route5_PokemonDayCare_Text_LookAfterMonForAWhile, MSGBOX_DEFAULT
	waitse
	playmoncry VAR_0x8005, CRY_MODE_NORMAL
	msgbox Route5_PokemonDayCare_Text_ComeSeeMeInAWhile, MSGBOX_DEFAULT
	waitmoncry
	special PutMonInRoute5Daycare
	incrementgamestat GAME_STAT_USED_DAYCARE
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_HoldsMail::
	msgbox Route5_PokemonDayCare_Text_HoldsMail, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_ComeAgain::
	msgbox Route5_PokemonDayCare_Text_ComeAnytimeYouLike, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_OnlyOneMonInParty::
	msgbox Route5_PokemonDayCare_Text_OnlyHaveOneMonWithYou, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_OnlyOneAliveMonInParty::
	msgbox Route5_PokemonDayCare_Text_WhatWillYouBattleWith, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_CheckOnMon::
	specialvar VAR_RESULT, GetNumLevelsGainedForRoute5DaycareMon
	call_if_ne VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_MonHasGrownByXLevels
	call_if_eq VAR_RESULT, 0, Route5_PokemonDayCare_EventScript_NotEnoughTime
	special GetCostToWithdrawRoute5DaycareMon
	msgbox Route5_PokemonDayCare_Text_OweMeXForMonsReturn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, Route5_PokemonDayCare_EventScript_TryRetrieveMon
	goto Route5_PokemonDayCare_EventScript_ComeAgain

Route5_PokemonDayCare_EventScript_MonHasGrownByXLevels::
	msgbox Route5_PokemonDayCare_Text_MonHasGrownByXLevels, MSGBOX_DEFAULT
	return

Route5_PokemonDayCare_EventScript_NotEnoughTime::
	msgbox Route5_PokemonDayCare_Text_MonNeedsToSpendMoreTime, MSGBOX_DEFAULT
	return

Route5_PokemonDayCare_EventScript_TryRetrieveMon::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, Route5_PokemonDayCare_EventScript_NoRoomInParty
	specialvar VAR_RESULT, IsEnoughForCostInVar0x8005
	goto_if_eq VAR_RESULT, FALSE, Route5_PokemonDayCare_EventScript_NotEnoughMoney
	specialvar VAR_RESULT, TakePokemonFromRoute5Daycare
	special SubtractMoneyFromVar0x8005
	updatemoneybox
	copyvar VAR_0x8008, VAR_RESULT
	@ the money box used STR_VAR_1: buffer the returned Pokemon's name (it is last) again
	getpartysize
	subvar VAR_RESULT, 1
	bufferpartymonnick STR_VAR_1, VAR_RESULT
	msgbox Route5_PokemonDayCare_Text_ThankYouHeresMon, MSGBOX_DEFAULT
	waitse
	playmoncry VAR_0x8008, CRY_MODE_NORMAL
	msgbox Route5_PokemonDayCare_Text_PlayerGotMonBack, MSGBOX_DEFAULT
	waitmoncry
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_NotEnoughMoney::
	msgbox Route5_PokemonDayCare_Text_DontHaveEnoughMoney, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_NoRoomInParty::
	msgbox Route5_PokemonDayCare_Text_YouveGotNoRoomForIt, MSGBOX_DEFAULT
	goto Route5_PokemonDayCare_EventScript_CloseMoneyBox

Route5_PokemonDayCare_EventScript_CloseMoneyBox::
	hidemoneybox
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (a Pokemon holding MAIL is refused)
Route5_PokemonDayCare_Text_HoldsMail:
	.string "I can't look after a POKéMON\n"
	.string "that's holding MAIL.$"

Route5_PokemonDayCare_Text_WantMeToRaiseMon:
	.string "I run the DAY-CARE service.\p"
	.string "Would you like me to raise one of\n"
	.string "your POKéMON?$"

Route5_PokemonDayCare_Text_ComeAgain:
	.string "Come again.$"

Route5_PokemonDayCare_Text_WhichMonShouldIRaise:
	.string "Which POKéMON should I raise?$"

Route5_PokemonDayCare_Text_ComeAnytimeYouLike:
	.string "Fine.\n"
	.string "Come anytime you like.$"

Route5_PokemonDayCare_Text_LookAfterMonForAWhile:
	.string "Fine, I'll look after your\n"
	.string "{STR_VAR_1} for a while.$"

Route5_PokemonDayCare_Text_ComeSeeMeInAWhile:
	.string "Come see me in a while.$"

Route5_PokemonDayCare_Text_MonNeedsToSpendMoreTime:
	.string "You're back already?\p"
	.string "Your {STR_VAR_1} needs to spend\n"
	.string "some more time with me.$"

Route5_PokemonDayCare_Text_OweMeXForMonsReturn:
	.string "You owe me ¥{STR_VAR_2} for the return\n"
	.string "of this POKéMON.$"

Route5_PokemonDayCare_Text_ThankYouHeresMon:
	.string "Thank you!\n"
	.string "Here's your POKéMON.$"

Route5_PokemonDayCare_Text_PlayerGotMonBack:
	.string "{PLAYER} got {STR_VAR_1} back\n"
	.string "from the DAY-CARE MAN.$"

Route5_PokemonDayCare_Text_OnlyHaveOneMonWithYou:
	.string "Oh? You only have one POKéMON\n"
	.string "with you.$"

Route5_PokemonDayCare_Text_WhatWillYouBattleWith:
	.string "If you leave me that POKéMON,\n"
	.string "what will you battle with?$"

Route5_PokemonDayCare_Text_MonHasGrownByXLevels:
	.string "Your {STR_VAR_1} has grown a lot.\n"
	.string "Yes, quite a lot, I'd say.\p"
	.string "Let me see…\n"
	.string "By level, it's grown by {STR_VAR_2}.\p"
	.string "Aren't I great?$"

Route5_PokemonDayCare_Text_YouveGotNoRoomForIt:
	.string "You can't take this POKéMON back\n"
	.string "if you've got no room for it.$"

Route5_PokemonDayCare_Text_DontHaveEnoughMoney:
	.string "You don't have enough money.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route5_PokemonDayCare, translated by tools/ditto/import_frlg_events.py.

Route5_PokemonDayCare_MapScripts::
	.byte 0
@ END ditto:import_frlg_events
