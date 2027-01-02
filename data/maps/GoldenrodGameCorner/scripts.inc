@ Hand-written (Project Ditto, Johto area 3): Goldenrod Game Corner.
@ - Slot machines are Emerald's (the same machine layout table as Mauville's, picked per spot; one in six
@   Goldenrod machines is the "lucky" one in Crystal, here that is machine slot 7's table entry).
@ - The coin vendor is Celadon's (50 coins for 1000, 500 for 10000).
@ - Prizes: three TMs (Thunder, Blizzard, Fire Blast, 5500 coins each) and three Pokémon (Abra 100, Cubone
@   800, Wobbuffet 1500), each asked one at a time with a yes/no. Pokémon come at the stage's top wild
@   level, as the area brief says gifts do.
@ - Card flip stays a marked placeholder; the pharmacist, the Pokéfan M and cooltrainer M talkers whose
@   Crystal text the importer could not convert, the second Pokéfan M and the Game Corner move tutor
@   are still stubs.
GoldenrodGameCorner_SlotsMachineScript::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_NoCoinCase
	random 6
	goto_if_eq VAR_RESULT, 0, GoldenrodGameCorner_LuckySlotsMachineScript
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

GoldenrodGameCorner_LuckySlotsMachineScript::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_NoCoinCase
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

GoldenrodGameCorner_NoCoinCase::
	msgbox GoldenrodGameCorner_Text_NoCoinCase, MSGBOX_DEFAULT
	releaseall
	end

@ Celadon's clerk, with her welcome to the "ROCKET GAME CORNER" left out.
GoldenrodGameCorner_CoinVendorScript::
	lock
	faceplayer
	showmoneybox 0, 0
	showcoinsbox 0, 5
	message GoldenrodGameCorner_Text_WelcomeCoins
	waitmessage
	multichoice 13, 0, MULTI_KANTO_GAME_CORNER_COINS, FALSE
	copyvar VAR_0x8009, VAR_RESULT
	switch VAR_RESULT
	case 0, CeladonCity_GameCorner_EventScript_BuyCoins
	case 1, CeladonCity_GameCorner_EventScript_BuyCoins
	case 2, CeladonCity_GameCorner_EventScript_ClerkDeclineBuy
	case 127, CeladonCity_GameCorner_EventScript_ClerkDeclineBuy
	end

GoldenrodGameCorner_TMVendorScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PrizeIntro, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoCoinCase
	showcoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeWhich, MSGBOX_DEFAULT
	setvar VAR_0x8004, ITEM_TM25
	call GoldenrodGameCorner_Prize_OfferTM
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, ITEM_TM14
	call GoldenrodGameCorner_Prize_OfferTM
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, ITEM_TM38
	call GoldenrodGameCorner_Prize_OfferTM
GoldenrodGameCorner_Prize_Done::
	hidecoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeQuit, MSGBOX_DEFAULT
	release
	end

GoldenrodGameCorner_Prize_NoCoinCase::
	msgbox GoldenrodGameCorner_Text_PrizeNoCoinCase, MSGBOX_DEFAULT
	release
	end

@ Offers the TM in VAR_0x8004 for 5500 coins. VAR_RESULT is TRUE once one was bought, FALSE if declined.
GoldenrodGameCorner_Prize_OfferTM::
	copyvar VAR_0x8005, VAR_0x8004
	bufferitemname STR_VAR_1, VAR_0x8005
	msgbox GoldenrodGameCorner_Text_PrizeOfferTM, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodGameCorner_Prize_OfferDeclined
	checkcoins VAR_RESULT
	goto_if_lt VAR_RESULT, 5500, GoldenrodGameCorner_Prize_NotEnough
	checkitemspace VAR_0x8005
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoRoom
	giveitem VAR_0x8005
	removecoins 5500
	playse SE_SHOP
	msgbox GoldenrodGameCorner_Text_PrizeHereYouGo, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_Prize_OfferDeclined::
	setvar VAR_RESULT, FALSE
	return

GoldenrodGameCorner_Prize_NotEnough::
	msgbox GoldenrodGameCorner_Text_PrizeNeedMore, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_Prize_NoRoom::
	msgbox GoldenrodGameCorner_Text_PrizeNoRoom, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

GoldenrodGameCorner_PrizeMonVendorScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PrizeIntro, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_Prize_NoCoinCase
	showcoinsbox 0, 0
	msgbox GoldenrodGameCorner_Text_PrizeWhich, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_ABRA
	setvar VAR_0x8006, 100
	call GoldenrodGameCorner_Prize_OfferMon
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, SPECIES_CUBONE
	setvar VAR_0x8006, 800
	call GoldenrodGameCorner_Prize_OfferMon
	goto_if_eq VAR_RESULT, TRUE, GoldenrodGameCorner_Prize_Done
	setvar VAR_0x8004, SPECIES_WOBBUFFET
	setvar VAR_0x8006, 1500
	call GoldenrodGameCorner_Prize_OfferMon
	goto GoldenrodGameCorner_Prize_Done

@ Offers the Pokémon in VAR_0x8004 for VAR_0x8006 coins (Lv 60: gift levels are multiples of 5).
GoldenrodGameCorner_Prize_OfferMon::
	bufferspeciesname STR_VAR_1, VAR_0x8004
	buffernumberstring STR_VAR_2, VAR_0x8006
	msgbox GoldenrodGameCorner_Text_PrizeOfferMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GoldenrodGameCorner_Prize_OfferDeclined
	checkcoins VAR_RESULT
	goto_if_lt VAR_RESULT, VAR_0x8006, GoldenrodGameCorner_Prize_NotEnough
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, PARTY_SIZE, GoldenrodGameCorner_Prize_NoRoom
	copyvar VAR_0x8005, VAR_0x8004
	givemon VAR_0x8005, 60
	removecoins VAR_0x8006
	playse SE_SHOP
	msgbox GoldenrodGameCorner_Text_PrizeHereYouGo, MSGBOX_DEFAULT
	setvar VAR_RESULT, TRUE
	return

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGameCorner_Text_WelcomeCoins:
	.string "Welcome to GOLDENROD GAME CORNER!\p"
	.string "Do you need some game COINS?\n"
	.string "Would you like to buy some?$"

GoldenrodGameCorner_Text_NoCoinCase:
	.string "You don't have a COIN CASE.$"

@ Project Ditto: NEW LINE for Sasha's review (Crystal shows a menu of prizes with the price on each line; this asks one at a time)
GoldenrodGameCorner_Text_PrizeOfferTM:
	.string "{STR_VAR_1}\n"
	.string "for 5500 coins?$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGameCorner_Text_PrizeOfferMon:
	.string "{STR_VAR_1}\n"
	.string "for {STR_VAR_2} coins?$"

GoldenrodGameCorner_Text_PrizeIntro:
	.string "Welcome!\p"
	.string "We exchange your game coins for\n"
	.string "fabulous prizes!$"

GoldenrodGameCorner_Text_PrizeWhich:
	.string "Which prize would you like?$"

GoldenrodGameCorner_Text_PrizeHereYouGo:
	.string "Here you go!$"

GoldenrodGameCorner_Text_PrizeNeedMore:
	.string "Sorry! You need more coins.$"

GoldenrodGameCorner_Text_PrizeNoRoom:
	.string "Sorry. You can't carry any more.$"

GoldenrodGameCorner_Text_PrizeQuit:
	.string "OK. Please save your coins and come\n"
	.string "again!$"

GoldenrodGameCorner_Text_PrizeNoCoinCase:
	.string "Oh? You don't have a COIN CASE.$"

@ Project Ditto (leftovers): the talkers, and Crystal's MoveTutorCallback: the tutor sits inside unless he is
@ outside on the city map (GoldenrodCity_EventScript_MoveTutorPresence), and only after Indigo.
GoldenrodGameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodGameCorner_OnTransition
	.byte 0

GoldenrodGameCorner_OnTransition:
	setflag FLAG_JOHTO_HIDE_GOLDENROD_GAME_CORNER_MOVE_TUTOR
	goto_if_unset FLAG_DITTO_INDIGO_CLEARED, GoldenrodGameCorner_OnTransition_Done
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, GoldenrodGameCorner_OnTransition_Inside
	getweekday
	goto_if_eq VAR_RESULT, WEEKDAY_WEDNESDAY, GoldenrodGameCorner_OnTransition_Done
	goto_if_eq VAR_RESULT, WEEKDAY_SATURDAY, GoldenrodGameCorner_OnTransition_Done
GoldenrodGameCorner_OnTransition_Inside:
	clearflag FLAG_JOHTO_HIDE_GOLDENROD_GAME_CORNER_MOVE_TUTOR
GoldenrodGameCorner_OnTransition_Done:
	end

GoldenrodGameCorner_PharmacistScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_Pharmacist, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	release
	end

GoldenrodGameCorner_PokefanM1Script::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PokefanM1, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_EAST
	release
	end

GoldenrodGameCorner_CooltrainerMScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_CooltrainerM, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_WEST
	release
	end

GoldenrodGameCorner_PokefanFScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_PokefanF, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_EAST
	release
	end

GoldenrodGameCorner_GentlemanScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_Gentleman, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_EAST
	release
	end

GoldenrodGameCorner_MoveTutorInsideScript::
	lock
	faceplayer
	msgbox GoldenrodGameCorner_Text_Tutor, MSGBOX_DEFAULT
	closemessage
	turnobject VAR_LAST_TALKED, DIR_EAST
	release
	end

GoldenrodGameCorner_PokefanM2Script::
	msgbox GoldenrodGameCorner_Text_PokefanM2, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review (CARD FLIP is not built)
GoldenrodGameCorner_CardFlipMachineScript::
	msgbox GoldenrodGameCorner_Text_CardFlip, MSGBOX_SIGN
	end

GoldenrodGameCorner_Text_CardFlip:
	.string "This CARD FLIP machine is out of\n"
	.string "order.$"

GoldenrodGameCorner_Text_Pharmacist:
	.string "I always play this slot machine. It pays\n"
	.string "out more than others, I think.$"

GoldenrodGameCorner_Text_PokefanM1:
	.string "I just love this new slot machine.\p"
	.string "It's more of a challenge than the ones\n"
	.string "in CELADON.$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGameCorner_Text_CooltrainerM:
	.string "Life is a gamble. Once they fix CARD\n"
	.string "FLIP, I'm going to flip till I drop!$"

@ Project Ditto: NEW LINE for Sasha's review
GoldenrodGameCorner_Text_PokefanF:
	.string "Card flip…\p"
	.string "Different from the other machines.\p"
	.string "I prefer it over the slots because it's\n"
	.string "easier to figure the odds.\p"
	.string "But the payout is much lower. And it's\n"
	.string "broken again.$"

GoldenrodGameCorner_Text_Gentleman:
	.string "I taught BLIZZARD to my POKéMON.\p"
	.string "It was hard to get enough coins for it,\n"
	.string "but it was worth it.$"

GoldenrodGameCorner_Text_PokefanM2:
	.string "I couldn't win at the slots, and I blew\n"
	.string "it on card flipping…\p"
	.string "I got so furious, I tossed out my COIN\n"
	.string "CASE in the UNDERGROUND.$"

GoldenrodGameCorner_Text_Tutor:
	.string "Wahahah! The coins keep rolling in!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodGameCorner, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, GoldenrodGameCornerMoveTutorCallback

GoldenrodGameCorner_CooltrainerFScript::
	msgbox GoldenrodGameCorner_CooltrainerFText, MSGBOX_NPC
	end

GoldenrodGameCorner_LeftTheirDrinkScript::
	msgbox GoldenrodGameCorner_LeftTheirDrinkText, MSGBOX_SIGN
	end

GoldenrodGameCorner_CooltrainerFText:
	.string "I won't quit until I win!$"

GoldenrodGameCorner_LeftTheirDrinkText:
	.string "Someone left their drink.\p"
	.string "It smells sweet.$"
@ END ditto:import_crystal_events
