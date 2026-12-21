@ Project Ditto: the Poké Mart clerk's free sample, hand-scripted from FireRed.
Route1_EventScript_MartClerk::
	lock
	faceplayer
	goto_if_set FLAG_KANTO_STORY_GOT_ROUTE1_POTION, Route1_EventScript_AlreadyGotPotion
	msgbox Route1_Text_WorkAtPokeMartTakeSample
	giveitem ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_KANTO_STORY_GOT_ROUTE1_POTION
	release
	end

Route1_EventScript_AlreadyGotPotion::
	msgbox Route1_Text_ComeSeeUsIfYouNeedPokeBalls
	release
	end

Route1_Text_WorkAtPokeMartTakeSample:
	.string "Hi!\n"
	.string "I work at a POKéMON MART.\p"
	.string "It's part of a convenient chain\n"
	.string "selling all sorts of items.\p"
	.string "Please, visit us in VIRIDIAN CITY.\p"
	.string "I know, I'll give you a sample.\n"
	.string "Here you go!$"

Route1_Text_ComeSeeUsIfYouNeedPokeBalls:
	.string "Please come see us if you need\n"
	.string "POKé BALLS for catching POKéMON.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route1, translated by tools/ditto/import_frlg_events.py.

Route1_MapScripts::
	.byte 0

Route1_EventScript_Boy::
	msgbox Route1_Text_CanJumpFromLedges, MSGBOX_NPC
	end

Route1_EventScript_RouteSign::
	msgbox Route1_Text_RouteSign, MSGBOX_SIGN
	end

Route1_Text_CanJumpFromLedges:
	.string "See those ledges along the road?\p"
	.string "It's a bit scary, but you can jump\n"
	.string "from them.\p"
	.string "You can get back to PALLET TOWN\n"
	.string "quicker that way.$"

Route1_Text_RouteSign:
	.string "ROUTE 1\n"
	.string "PALLET TOWN - VIRIDIAN CITY$"
@ END ditto:import_frlg_events
