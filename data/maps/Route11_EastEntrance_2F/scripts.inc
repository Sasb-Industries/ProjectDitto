@ Project Ditto: Oak's aide with the ITEMFINDER, as FireRed (30 species caught; the National
@ POKéDEX count). A player who already owns an ITEMFINDER gets a QUICK CLAW instead.
Route11_EastEntrance_2F_EventScript_Aide::
	lock
	faceplayer
	call Route11_EastEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_set FLAG_KANTO_GOT_ITEMFINDER, Route11_EastEntrance_2F_EventScript_AlreadyGotItemfinder
	msgbox Route11_EastEntrance_2F_Text_GiveItemfinderIfCaught30, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route11_EastEntrance_2F_EventScript_DeclineCheckMons
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, ScriptGetPokedexInfo
	buffernumberstring STR_VAR_3, VAR_0x8006
	call Route11_EastEntrance_2F_EventScript_GetAideRequestInfo
	goto_if_lt VAR_0x8006, 30, Route11_EastEntrance_2F_EventScript_HaventCaughtEnough
	msgbox Route11_EastEntrance_2F_Text_GreatHereYouGo
	checkitem ITEM_ITEMFINDER
	goto_if_eq VAR_RESULT, TRUE, Route11_EastEntrance_2F_EventScript_GiveSubstitute
	checkitemspace ITEM_ITEMFINDER
	goto_if_eq VAR_RESULT, FALSE, Route11_EastEntrance_2F_EventScript_NoRoomForItem
	giveitem ITEM_ITEMFINDER
	setflag FLAG_KANTO_GOT_ITEMFINDER
	msgbox Route11_EastEntrance_2F_Text_ExplainItemfinder
	release
	end

Route11_EastEntrance_2F_EventScript_GiveSubstitute::
	bufferitemname STR_VAR_2, ITEM_QUICK_CLAW
	checkitemspace ITEM_QUICK_CLAW
	goto_if_eq VAR_RESULT, FALSE, Route11_EastEntrance_2F_EventScript_NoRoomForItem
	msgbox Route11_EastEntrance_2F_Text_YouAlreadyHaveOne
	giveitem ITEM_QUICK_CLAW
	setflag FLAG_KANTO_GOT_ITEMFINDER
	release
	end

Route11_EastEntrance_2F_EventScript_AlreadyGotItemfinder::
	msgbox Route11_EastEntrance_2F_Text_ExplainItemfinder
	release
	end

Route11_EastEntrance_2F_EventScript_GetAideRequestInfo::
	buffernumberstring STR_VAR_1, 30
	bufferitemname STR_VAR_2, ITEM_ITEMFINDER
	return

Route11_EastEntrance_2F_EventScript_HaventCaughtEnough::
	msgbox Route11_EastEntrance_2F_Text_HaventCaughtEnoughMonsForItem
	release
	end

Route11_EastEntrance_2F_EventScript_NoRoomForItem::
	msgbox Route11_EastEntrance_2F_Text_DontHaveAnyRoomForItem
	release
	end

Route11_EastEntrance_2F_EventScript_DeclineCheckMons::
	msgbox Route11_EastEntrance_2F_Text_GetEnoughMonsComeBackForItem
	release
	end

Route11_EastEntrance_2F_Text_GiveItemfinderIfCaught30:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.\p"
	.string "If your POKéDEX has complete data\n"
	.string "on {STR_VAR_1} species, I'm supposed to\l"
	.string "give you a reward.\p"
	.string "PROF. OAK entrusted me with the\n"
	.string "{STR_VAR_2} for you.\p"
	.string "So, {PLAYER}, let me ask you.\p"
	.string "Have you gathered data on at least\n"
	.string "{STR_VAR_1} kinds of POKéMON?$"

Route11_EastEntrance_2F_Text_GreatHereYouGo:
	.string "Great! You have caught or owned\n"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "Congratulations!\n"
	.string "Here you go!$"

Route11_EastEntrance_2F_Text_ExplainItemfinder:
	.string "There are items on the ground that\n"
	.string "may be hidden from view.\p"
	.string "Use the ITEMFINDER to detect any\n"
	.string "hidden items close to you.\p"
	.string "The machine is a bit limited.\n"
	.string "It can't pinpoint item locations.\p"
	.string "What it does is show the direction\n"
	.string "where the item is.\p"
	.string "Use it to get your bearings, then\n"
	.string "search the suspect area by hand.$"

Route11_EastEntrance_2F_Text_YouAlreadyHaveOne:
	.string "Oh, you already have an ITEMFINDER?\p"
	.string "Then please take this instead.\n"
	.string "PROF. OAK would insist!$"

Route11_EastEntrance_2F_Text_HaventCaughtEnoughMonsForItem:
	.string "Let's see…\n"
	.string "Uh-oh! You have caught only\l"
	.string "{STR_VAR_3} kinds of POKéMON!\p"
	.string "You need {STR_VAR_1} kinds\n"
	.string "if you want the {STR_VAR_2}.$"

Route11_EastEntrance_2F_Text_GetEnoughMonsComeBackForItem:
	.string "…Oh. I see.\p"
	.string "When you get {STR_VAR_1} kinds of POKéMON,\n"
	.string "come back for the {STR_VAR_2}.$"

Route11_EastEntrance_2F_Text_DontHaveAnyRoomForItem:
	.string "Oh! I see you don't have any\n"
	.string "room for the {STR_VAR_2}.$"


@ In-game trade (FireRed Route11_EastEntrance_2F_EventScript_Turner), INGAME_TRADE_NIDORINOA; subroutines in data/scripts/ditto_kanto_trades.inc.
Route11_EastEntrance_2F_EventScript_Turner::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_NIDORINOA
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_NINA, Route11_EastEntrance_2F_EventScript_Turner_Done
	msgbox DittoKanto_Trade_Text_LookingFor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route11_EastEntrance_2F_EventScript_Turner_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, Route11_EastEntrance_2F_EventScript_Turner_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, Route11_EastEntrance_2F_EventScript_Turner_Wrong
	msgbox DittoKanto_Trade_Text_HeyThanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_NINA
	release
	end

Route11_EastEntrance_2F_EventScript_Turner_Declined::
	msgbox DittoKanto_Trade_Text_AwwOhWell, MSGBOX_DEFAULT
	release
	end

Route11_EastEntrance_2F_EventScript_Turner_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_WhatThatsNoMon, MSGBOX_DEFAULT
	release
	end

Route11_EastEntrance_2F_EventScript_Turner_Done::
	msgbox DittoKanto_Trade_Text_IsntMyOldMonGreat, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route11_EastEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route11_EastEntrance_2F_MapScripts::
	.byte 0

Route11_EastEntrance_2F_EventScript_LeftBinoculars::
	lockall
	goto_if_set FLAG_KANTO_WOKE_UP_ROUTE_12_SNORLAX, Route11_EastEntrance_2F_EventScript_LeftBinocularsSnorlaxGone
	msgbox Route11_EastEntrance_2F_Text_BigMonAsleepOnRoad
	releaseall
	end

Route11_EastEntrance_2F_EventScript_LeftBinocularsSnorlaxGone::
	msgbox Route11_EastEntrance_2F_Text_WhatABreathtakingView
	releaseall
	end

Route11_EastEntrance_2F_EventScript_RightBinoculars::
	msgbox Route11_EastEntrance_2F_Text_RockTunnelGoodRouteToLavender, MSGBOX_SIGN
	end

Route11_EastEntrance_2F_Text_BigMonAsleepOnRoad:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "A big POKéMON is asleep on a road!$"

Route11_EastEntrance_2F_Text_WhatABreathtakingView:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "What a breathtaking view!$"

Route11_EastEntrance_2F_Text_RockTunnelGoodRouteToLavender:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "To get to LAVENDER TOWN from\n"
	.string "CERULEAN CITY…\p"
	.string "ROCK TUNNEL appears to be a good\n"
	.string "route to take.$"
@ END ditto:import_frlg_events
