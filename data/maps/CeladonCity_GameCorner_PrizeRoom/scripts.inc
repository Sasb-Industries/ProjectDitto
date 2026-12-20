@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeladonCity_GameCorner_PrizeRoom, translated by tools/ditto/import_frlg_events.py.

CeladonCity_GameCorner_PrizeRoom_MapScripts::
	.byte 0

CeladonCity_GameCorner_PrizeRoom_EventScript_BaldingMan::
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_FancyThatPorygon, MSGBOX_NPC
	end

CeladonCity_GameCorner_PrizeRoom_EventScript_OldMan::
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_RakedItInToday, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkMons)
CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkMons::
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Game Corner coins: showcoinsbox; FireRed CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkTMs)
CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkTMs::
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (Game Corner coins: showcoinsbox; FireRed CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkItems)
CeladonCity_GameCorner_PrizeRoom_EventScript_PrizeClerkItems::
	msgbox CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes_Placeholder, MSGBOX_NPC
	end

CeladonCity_GameCorner_PrizeRoom_Text_FancyThatPorygon:
	.string "I sure do fancy that PORYGON!\n"
	.string "But, it's hard to win at slots!$"

CeladonCity_GameCorner_PrizeRoom_Text_RakedItInToday:
	.string "Gahaha! I raked it in today!\n"
	.string "If only every day were like this…$"

CeladonCity_GameCorner_PrizeRoom_Text_WeExchangeCoinsForPrizes_Placeholder:
	.string "We exchange your COINS for prizes.$"
@ END ditto:import_frlg_events
