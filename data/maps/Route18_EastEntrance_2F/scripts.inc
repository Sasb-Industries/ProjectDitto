@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route18_EastEntrance_2F, translated by tools/ditto/import_frlg_events.py.

Route18_EastEntrance_2F_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed Route18_EastEntrance_2F_EventScript_Haden)
Route18_EastEntrance_2F_EventScript_Haden::
	msgbox Route18_EastEntrance_2F_Trade_Text_LookingForMonWannaTradeForMon_Placeholder, MSGBOX_NPC
	end

Route18_EastEntrance_2F_EventScript_LeftBinoculars::
	msgbox Route18_EastEntrance_2F_Text_PalletTownInWest, MSGBOX_SIGN
	end

Route18_EastEntrance_2F_EventScript_RightBinoculars::
	msgbox Route18_EastEntrance_2F_Text_PeopleSwimming, MSGBOX_SIGN
	end

Route18_EastEntrance_2F_Trade_Text_LookingForMonWannaTradeForMon_Placeholder:
	.string "I'm looking for the POKéMON\n"
	.string "…!$"

Route18_EastEntrance_2F_Text_PalletTownInWest:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "PALLET TOWN is in the west.$"

Route18_EastEntrance_2F_Text_PeopleSwimming:
	.string "Let's see what the binoculars have\n"
	.string "to show…\p"
	.string "There are people swimming.$"
@ END ditto:import_frlg_events
