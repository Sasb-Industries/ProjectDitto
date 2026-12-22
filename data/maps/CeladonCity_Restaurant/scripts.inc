@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ The busted gambler gives his COIN CASE. A player from Hoenn may already have one (from
@ Mauville); then he gives an AMULET COIN instead (a substitution, kanto_scripting.md).
CeladonCity_Restaurant_EventScript_CoinCaseMan::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_GOT_COIN_CASE, CeladonCity_Restaurant_EventScript_AlreadyGotCoinCase
	msgbox CeladonCity_Restaurant_Text_TakeThisImBusted, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, TRUE, CeladonCity_Restaurant_EventScript_GiveAmuletCoin
	checkitemspace ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Restaurant_EventScript_NoRoomForCoinCase
	giveitem ITEM_COIN_CASE
	setflag FLAG_KANTO_GOT_COIN_CASE
	release
	end

CeladonCity_Restaurant_EventScript_GiveAmuletCoin::
	checkitemspace ITEM_AMULET_COIN
	goto_if_eq VAR_RESULT, FALSE, CeladonCity_Restaurant_EventScript_NoRoomForCoinCase
	giveitem ITEM_AMULET_COIN
	setflag FLAG_KANTO_GOT_COIN_CASE
	release
	end

CeladonCity_Restaurant_EventScript_NoRoomForCoinCase::
	msgbox CeladonCity_Restaurant_Text_MakeRoomForThis, MSGBOX_DEFAULT
	release
	end

CeladonCity_Restaurant_EventScript_AlreadyGotCoinCase::
	msgbox CeladonCity_Restaurant_Text_ThoughtIdWinItBack, MSGBOX_DEFAULT
	release
	end

CeladonCity_Restaurant_Text_TakeThisImBusted:
	.string "Go ahead! Laugh!\n"
	.string "I'm flat-out busted!\p"
	.string "No more slots for me!\n"
	.string "I'm going straight!\p"
	.string "Here!\n"
	.string "I won't be needing this anymore!$"

CeladonCity_Restaurant_Text_ThoughtIdWinItBack:
	.string "I always thought I was going to\n"
	.string "win it back…$"

CeladonCity_Restaurant_Text_MakeRoomForThis:
	.string "Make room for this!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_Restaurant, translated by tools/ditto/import_frlg_events.py.

CeladonCity_Restaurant_MapScripts::
	.byte 0

CeladonCity_Restaurant_EventScript_Chef::
	msgbox CeladonCity_Restaurant_Text_TakingBreakRightNow, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_Woman::
	msgbox CeladonCity_Restaurant_Text_OftenGoToDrugstore, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_FatMan::
	msgbox CeladonCity_Restaurant_Text_ManLostItAllAtSlots, MSGBOX_NPC
	end

CeladonCity_Restaurant_EventScript_WorkerM::
	msgbox CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner, MSGBOX_NPC
	end

CeladonCity_Restaurant_Text_TakingBreakRightNow:
	.string "Hi!\p"
	.string "Sorry, but we're taking a break\n"
	.string "right now.$"

CeladonCity_Restaurant_Text_OftenGoToDrugstore:
	.string "My POKéMON are weak, so I often\n"
	.string "have to go to the DRUGSTORE.$"

CeladonCity_Restaurant_Text_ManLostItAllAtSlots:
	.string "Munch…\p"
	.string "The man at that table lost it all\n"
	.string "at the slots.$"

CeladonCity_Restaurant_Text_PsstBasementUnderGameCorner:
	.string "Psst! There's a basement under the\n"
	.string "GAME CORNER, I hear.$"
@ END ditto:import_frlg_events
