@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route11_EastEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route11_EastEntrance_2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed Route11_EastEntrance_2F_EventScript_Turner)
Route11_EastEntrance_2F_EventScript_Turner::
	msgbox Route11_EastEntrance_2F_Trade_Text_LookingForMonWannaTradeForMon_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (text with buffered strings; FireRed Route11_EastEntrance_2F_EventScript_Aide)
Route11_EastEntrance_2F_EventScript_Aide::
	msgbox Route11_EastEntrance_2F_Text_GiveItemfinderIfCaught30_Placeholder, MSGBOX_NPC
	end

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

Route11_EastEntrance_2F_Trade_Text_LookingForMonWannaTradeForMon_Placeholder:
	.string "I'm looking for the POKéMON\n"
	.string "…!$"

Route11_EastEntrance_2F_Text_GiveItemfinderIfCaught30_Placeholder:
	.string "Hi! Remember me?\n"
	.string "I'm one of PROF. OAK's AIDES.$"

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
