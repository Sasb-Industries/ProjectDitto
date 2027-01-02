@ Hand-written (Project Ditto, Johto area 7): the Underground.
@   - entering the map resets the switch room's shutters (Crystal's NEWMAP callback);
@   - the basement door stays shut until the BASEMENT KEY from the fake director is used (the flag, not only
@     the item, since New Mauville's BASEMENT KEY is the same item);
@   - the merchants and haircut brothers keep Crystal's days.
GoldenrodUnderground_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodUnderground_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, GoldenrodUnderground_OnLoad
	.byte 0

GoldenrodUnderground_OnTransition::
	call GoldenrodUnderground_EventScript_ResetSwitches
	setflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRAMPS
	setflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	setflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	setflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRANNY
	getweekday
	switch VAR_RESULT
	case WEEKDAY_SUNDAY, GoldenrodUnderground_EventScript_Sunday
	case WEEKDAY_MONDAY, GoldenrodUnderground_EventScript_Monday
	case WEEKDAY_TUESDAY, GoldenrodUnderground_EventScript_OlderDay
	case WEEKDAY_WEDNESDAY, GoldenrodUnderground_EventScript_YoungerDay
	case WEEKDAY_THURSDAY, GoldenrodUnderground_EventScript_OlderDay
	case WEEKDAY_FRIDAY, GoldenrodUnderground_EventScript_YoungerDay
	case WEEKDAY_SATURDAY, GoldenrodUnderground_EventScript_Saturday
	end

GoldenrodUnderground_EventScript_Sunday::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUnderground_EventScript_Monday::
	gettimeofday
	goto_if_ne VAR_RESULT, TIME_MORNING, GoldenrodUnderground_EventScript_TransitionDone
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRAMPS
GoldenrodUnderground_EventScript_TransitionDone::
	end

GoldenrodUnderground_EventScript_OlderDay::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	end

GoldenrodUnderground_EventScript_YoungerDay::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_YOUNGER_HAIRCUT_BROTHER
	end

GoldenrodUnderground_EventScript_Saturday::
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_OLDER_HAIRCUT_BROTHER
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_UNDERGROUND_GRANNY
	end

GoldenrodUnderground_EventScript_ResetSwitches::
	setvar VAR_JOHTO_A7_SWITCH_POSITION, 0
	clearflag FLAG_JOHTO_A7_SWITCH_1
	clearflag FLAG_JOHTO_A7_SWITCH_2
	clearflag FLAG_JOHTO_A7_SWITCH_3
	clearflag FLAG_JOHTO_A7_EMERGENCY_SWITCH
	clearflag FLAG_JOHTO_A7_SHUTTER_4
	clearflag FLAG_JOHTO_A7_SHUTTER_5
	clearflag FLAG_JOHTO_A7_SHUTTER_6
	clearflag FLAG_JOHTO_A7_SHUTTER_7
	clearflag FLAG_JOHTO_A7_SHUTTER_8
	clearflag FLAG_JOHTO_A7_SHUTTER_9
	clearflag FLAG_JOHTO_A7_SHUTTER_10
	clearflag FLAG_JOHTO_A7_SHUTTER_11
	clearflag FLAG_JOHTO_A7_SHUTTER_12
	clearflag FLAG_JOHTO_A7_SHUTTER_13
	clearflag FLAG_JOHTO_A7_SHUTTER_14
	return

GoldenrodUnderground_OnLoad::
	call_if_unset FLAG_JOHTO_A7_USED_BASEMENT_KEY, GoldenrodUnderground_EventScript_LockDoor
	end

GoldenrodUnderground_EventScript_LockDoor::
	setmetatile 18, 6, METATILE_Johto_Tunnel_DOOR_SHUT, TRUE
	return

GoldenrodUnderground_BasementDoorScript::
	lockall
	goto_if_set FLAG_JOHTO_A7_USED_BASEMENT_KEY, GoldenrodUnderground_EventScript_DoorOpen
	goto_if_unset FLAG_JOHTO_A7_BEAT_FAKE_DIRECTOR, GoldenrodUnderground_EventScript_DoorLocked
	checkitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_DoorLocked
	playse SE_USE_ITEM
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundBasementKeyOpenedDoorText, MSGBOX_DEFAULT
	setflag FLAG_JOHTO_A7_USED_BASEMENT_KEY
	setmetatile 18, 6, METATILE_Johto_Tunnel_DOOR_OPEN, FALSE
	special DrawWholeMapView
	releaseall
	end

GoldenrodUnderground_EventScript_DoorLocked::
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundTheDoorsLockedText, MSGBOX_DEFAULT
	releaseall
	end

GoldenrodUnderground_EventScript_DoorOpen::
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundTheDoorIsOpenText, MSGBOX_DEFAULT
	releaseall
	end

@ Crystal's Bitter Shop: Saturdays and Sundays (the granny is only there then).
GoldenrodUnderground_BitterMerchantScript::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart GoldenrodUnderground_BitterStock
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
GoldenrodUnderground_BitterStock:
	.2byte ITEM_ENERGY_POWDER
	.2byte ITEM_ENERGY_ROOT
	.2byte ITEM_HEAL_POWDER
	.2byte ITEM_REVIVAL_HERB
	.2byte ITEM_NONE

@ Crystal's Bargain Shop: Monday mornings. Crystal's five items at its prices, one of each; the shop shuts
@ for the day after the player leaves it having bought something.
GoldenrodUnderground_BargainMerchantScript::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_BARGAIN_SHOP_CLOSED, GoldenrodUnderground_EventScript_Closed
	msgbox GoldenrodUnderground_Text_BargainIntro, MSGBOX_DEFAULT
	showmoneybox 0, 0
	setvar VAR_0x8008, 0
	msgbox GoldenrodUnderground_Text_BargainNugget, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, GoldenrodUnderground_EventScript_BuyNugget
	msgbox GoldenrodUnderground_Text_BargainPearl, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, GoldenrodUnderground_EventScript_BuyPearl
	msgbox GoldenrodUnderground_Text_BargainBigPearl, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, GoldenrodUnderground_EventScript_BuyBigPearl
	msgbox GoldenrodUnderground_Text_BargainStardust, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, GoldenrodUnderground_EventScript_BuyStardust
	msgbox GoldenrodUnderground_Text_BargainStarPiece, MSGBOX_YESNO
	call_if_eq VAR_RESULT, YES, GoldenrodUnderground_EventScript_BuyStarPiece
	hidemoneybox
	call_if_ne VAR_0x8008, 0, GoldenrodUnderground_EventScript_ShutBargain
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_ShutBargain::
	setflag FLAG_DITTO_BARGAIN_SHOP_CLOSED
	return

GoldenrodUnderground_EventScript_Closed::
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundWeAreNotOpenTodayText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_BuyNugget::
	checkmoney 4500
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_NoMoney
	giveitem ITEM_NUGGET
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_Return
	removemoney 4500
	goto GoldenrodUnderground_EventScript_Bought

GoldenrodUnderground_EventScript_BuyPearl::
	checkmoney 650
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_NoMoney
	giveitem ITEM_PEARL
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_Return
	removemoney 650
	goto GoldenrodUnderground_EventScript_Bought

GoldenrodUnderground_EventScript_BuyBigPearl::
	checkmoney 3500
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_NoMoney
	giveitem ITEM_BIG_PEARL
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_Return
	removemoney 3500
	goto GoldenrodUnderground_EventScript_Bought

GoldenrodUnderground_EventScript_BuyStardust::
	checkmoney 900
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_NoMoney
	giveitem ITEM_STARDUST
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_Return
	removemoney 900
	goto GoldenrodUnderground_EventScript_Bought

GoldenrodUnderground_EventScript_BuyStarPiece::
	checkmoney 4600
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_NoMoney
	giveitem ITEM_STAR_PIECE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_Return
	removemoney 4600
GoldenrodUnderground_EventScript_Bought::
	updatemoneybox
	setvar VAR_0x8008, 1
	return

GoldenrodUnderground_EventScript_NoMoney::
	msgbox GoldenrodUnderground_Text_NotEnoughMoney, MSGBOX_DEFAULT
GoldenrodUnderground_EventScript_Return::
	return

@ The haircut brothers (Crystal's OlderHaircutBrotherScript and YoungerHaircutBrotherScript). They are only
@ on the map on their days; one haircut a day.
GoldenrodUnderground_OlderHaircutBrotherScript::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_GOT_HAIRCUT_TODAY, GoldenrodUnderground_EventScript_OlderAlready
	showmoneybox 0, 0
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherOfferHaircutText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUnderground_EventScript_OlderRefused
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_OlderPoor
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherAskWhichMonText, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, GoldenrodUnderground_EventScript_OlderRefused
	setvar VAR_0x8005, 0
	special DittoHaircut
	goto_if_eq VAR_RESULT, 0, GoldenrodUnderground_EventScript_OlderRefused
	setflag FLAG_DITTO_GOT_HAIRCUT_TODAY
	removemoney 500
	updatemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherWatchItBecomeBeautifulText, MSGBOX_DEFAULT
	call GoldenrodUnderground_EventScript_Cut
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherAllDoneText, MSGBOX_DEFAULT
	goto GoldenrodUnderground_EventScript_Happier

GoldenrodUnderground_EventScript_OlderRefused::
	hidemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherThatsAShameText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_OlderPoor::
	hidemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherYoullNeedMoreMoneyText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_OlderAlready::
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherOneHaircutADayText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_YoungerHaircutBrotherScript::
	lock
	faceplayer
	goto_if_set FLAG_DITTO_GOT_HAIRCUT_TODAY, GoldenrodUnderground_EventScript_YoungerAlready
	showmoneybox 0, 0
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherOfferHaircutText, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodUnderground_EventScript_YoungerRefused
	checkmoney 300
	goto_if_eq VAR_RESULT, FALSE, GoldenrodUnderground_EventScript_YoungerPoor
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherAskWhichMonText, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_eq VAR_0x8004, PARTY_NOTHING_CHOSEN, GoldenrodUnderground_EventScript_YoungerRefused
	setvar VAR_0x8005, 1
	special DittoHaircut
	goto_if_eq VAR_RESULT, 0, GoldenrodUnderground_EventScript_YoungerRefused
	setflag FLAG_DITTO_GOT_HAIRCUT_TODAY
	removemoney 300
	updatemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherIllMakeItLookCoolText, MSGBOX_DEFAULT
	call GoldenrodUnderground_EventScript_Cut
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherAllDoneText, MSGBOX_DEFAULT
GoldenrodUnderground_EventScript_Happier::
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
	call_if_eq VAR_RESULT, 2, GoldenrodUnderground_EventScript_SlightlyHappier
	call_if_eq VAR_RESULT, 3, GoldenrodUnderground_EventScript_Happy
	call_if_eq VAR_RESULT, 4, GoldenrodUnderground_EventScript_Delighted
	waitmoncry
	hidemoneybox
	release
	end

GoldenrodUnderground_EventScript_YoungerAlready::
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherOneHaircutADayText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_SlightlyHappier::
	msgbox GoldenrodUnderground_Text_SlightlyHappier, MSGBOX_DEFAULT
	return

GoldenrodUnderground_EventScript_Happy::
	msgbox GoldenrodUnderground_Text_Happy, MSGBOX_DEFAULT
	return

GoldenrodUnderground_EventScript_Delighted::
	msgbox GoldenrodUnderground_Text_Delighted, MSGBOX_DEFAULT
	return

GoldenrodUnderground_EventScript_Cut::
	closemessage
	fadescreen FADE_TO_WHITE
	playfanfare MUS_HEAL
	waitfanfare
	fadescreen FADE_FROM_WHITE
	return

GoldenrodUnderground_EventScript_YoungerRefused::
	hidemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherHowDisappointingText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_EventScript_YoungerPoor::
	hidemoneybox
	msgbox GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherShortOnFundsText, MSGBOX_DEFAULT
	release
	end

GoldenrodUnderground_Text_SlightlyHappier:
	.string "{STR_VAR_1} looks a little happier.$"

GoldenrodUnderground_Text_Happy:
	.string "{STR_VAR_1} looks happy.$"

GoldenrodUnderground_Text_Delighted:
	.string "{STR_VAR_1} looks delighted!$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodUnderground_Text_BargainIntro:
	.string "Hiya! Care to see some bargains?\n"
	.string "I rarely stock more than one of each.$"

GoldenrodUnderground_Text_BargainNugget:
	.string "A NUGGET for ¥4500. Want it?$"

GoldenrodUnderground_Text_BargainPearl:
	.string "A PEARL for ¥650. Want it?$"

GoldenrodUnderground_Text_BargainBigPearl:
	.string "A BIG PEARL for ¥3500. Want it?$"

GoldenrodUnderground_Text_BargainStardust:
	.string "STARDUST for ¥900. Want it?$"

GoldenrodUnderground_Text_BargainStarPiece:
	.string "A STAR PIECE for ¥4600. Want it?$"

GoldenrodUnderground_Text_NotEnoughMoney:
	.string "You don't have enough money.$"

GoldenrodUnderground_Text_GoldenrodUndergroundBasementKeyOpenedDoorText:
	.string "The BASEMENT KEY opened the door.$"

GoldenrodUnderground_Text_GoldenrodUndergroundTheDoorsLockedText:
	.string "The door's locked…$"

GoldenrodUnderground_Text_GoldenrodUndergroundTheDoorIsOpenText:
	.string "The door is open.$"

GoldenrodUnderground_Text_GoldenrodUndergroundWeAreNotOpenTodayText:
	.string "We're not open today.$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherOfferHaircutText:
	.string "Welcome!\p"
	.string "I run the POKéMON SALON!\p"
	.string "I'm the older and better of the two\n"
	.string "HAIRCUT BROTHERS.\p"
	.string "I can make your POKéMON beautiful for\n"
	.string "just ¥500.\p"
	.string "Would you like me to do that?$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherAskWhichMonText:
	.string "Which POKéMON should I work on?$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherWatchItBecomeBeautifulText:
	.string "OK! Watch it become beautiful!$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherAllDoneText:
	.string "There! All done!$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherThatsAShameText:
	.string "Is that right? That's a shame!$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherYoullNeedMoreMoneyText:
	.string "You'll need more money than that.$"

GoldenrodUnderground_Text_GoldenrodUndergroundOlderHaircutBrotherOneHaircutADayText:
	.string "I do only one haircut a day. I'm done for\n"
	.string "today.$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherOfferHaircutText:
	.string "Welcome to the POKéMON SALON!\p"
	.string "I'm the younger and less expensive of\n"
	.string "the two HAIRCUT BROTHERS.\p"
	.string "I'll spiff up your POKéMON for just\n"
	.string "¥300.\p"
	.string "So? How about it?$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherAskWhichMonText:
	.string "OK, which POKéMON should I do?$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherIllMakeItLookCoolText:
	.string "OK! I'll make it look cool!$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherAllDoneText:
	.string "There we go! All done!$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherHowDisappointingText:
	.string "No? How disappointing!$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherShortOnFundsText:
	.string "You're a little short on funds.$"

GoldenrodUnderground_Text_GoldenrodUndergroundYoungerHaircutBrotherOneHaircutADayText:
	.string "I can do only one haircut a day.\p"
	.string "Sorry, but I'm all done for today.$"

@ Project Ditto: hand-written so the line fits this game.
GoldenrodUnderground_TrainerPokemaniacDonald::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_DONALD, GoldenrodUnderground_PokemaniacDonaldSeenText, GoldenrodUnderground_PokemaniacDonaldBeatenText
	msgbox GoldenrodUnderground_Text_DonaldTip, MSGBOX_AUTOCLOSE
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodUnderground_Text_DonaldTip:
	.string "Are you making a POKéDEX? Here's a hot\n"
	.string "tip.\p"
	.string "The HIKER on ROUTE 33, ANTHONY, is a\n"
	.string "good guy.\p"
	.string "He's seen all sorts of rare POKéMON.$"

GoldenrodUnderground_PokemaniacDonaldSeenText:
	.string "I think you have some rare POKéMON with\n"
	.string "you.\p"
	.string "Let me see them!$"

GoldenrodUnderground_PokemaniacDonaldBeatenText:
	.string "Gaah! I lost! That makes me mad!$"

GoldenrodUnderground_TrainerSupernerdTeru::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_TERU, GoldenrodUnderground_SupernerdTeruSeenText, GoldenrodUnderground_SupernerdTeruBeatenText
	msgbox GoldenrodUnderground_SupernerdTeruAfterBattleText, MSGBOX_AUTOCLOSE
	end

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodUnderground_SupernerdTeruSeenText:
	.string "I've studied type matchups for years.\p"
	.string "Let me find a hole in your team!$"

GoldenrodUnderground_SupernerdTeruBeatenText:
	.string "Ow, ow, ow!$"

GoldenrodUnderground_SupernerdTeruAfterBattleText:
	.string "I know my POKéMON type alignments.\p"
	.string "But I only use one type of POKéMON.$"

@ Project Ditto: most players bring a COIN CASE from HOENN or KANTO; for them the ball holds a RARE CANDY.
GoldenrodUnderground_CoinCase::
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, TRUE, GoldenrodUnderground_CoinCase_Owned
	finditem ITEM_COIN_CASE
	end

GoldenrodUnderground_CoinCase_Owned::
	finditem ITEM_RARE_CANDY
	end

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodUnderground, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, GoldenrodUndergroundResetSwitchesCallback
@ Crystal map callback not ported: MAPCALLBACK_TILES, GoldenrodUndergroundCheckBasementKeyCallback
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodUndergroundCheckDayOfWeekCallback

GoldenrodUnderground_TrainerSupernerdEric::
	trainerbattle_single TRAINER_JOHTO_SUPER_NERD_ERIC, GoldenrodUnderground_SupernerdEricSeenText, GoldenrodUnderground_SupernerdEricBeatenText
	msgbox GoldenrodUnderground_SupernerdEricAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_TrainerPokemaniacIssac::
	trainerbattle_single TRAINER_JOHTO_POKEMANIAC_ISSAC, GoldenrodUnderground_PokemaniacIssacSeenText, GoldenrodUnderground_PokemaniacIssacBeatenText
	msgbox GoldenrodUnderground_PokemaniacIssacAfterBattleText, MSGBOX_AUTOCLOSE
	end

GoldenrodUnderground_NoEntrySign::
	msgbox GoldenrodUnderground_NoEntryText, MSGBOX_SIGN
	end

GoldenrodUnderground_SupernerdEricSeenText:
	.string "I got booted out of the GAME CORNER.\p"
	.string "I was trying to cheat using my POKéMON…$"

GoldenrodUnderground_SupernerdEricBeatenText:
	.string "…Grumble…$"

GoldenrodUnderground_SupernerdEricAfterBattleText:
	.string "I guess I have to do things fair and\n"
	.string "square…$"

GoldenrodUnderground_PokemaniacIssacSeenText:
	.string "My POKéMON just got a haircut!\p"
	.string "I'll show you how strong it is!$"

GoldenrodUnderground_PokemaniacIssacBeatenText:
	.string "Aiyeeee!$"

GoldenrodUnderground_PokemaniacIssacAfterBattleText:
	.string "Your POKéMON will like you more if you\n"
	.string "give them haircuts.$"

GoldenrodUnderground_NoEntryText:
	.string "NO ENTRY BEYOND THIS POINT$"
@ END ditto:import_crystal_events
