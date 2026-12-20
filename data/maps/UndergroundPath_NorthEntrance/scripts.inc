@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for UndergroundPath_NorthEntrance, translated by tools/ditto/import_frlg_events.py.

UndergroundPath_NorthEntrance_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed UndergroundPath_NorthEntrance_EventScript_Saige)
UndergroundPath_NorthEntrance_EventScript_Saige::
	msgbox UndergroundPath_NorthEntrance_Trade_Text_DoYouHaveMonWantToTradeForMon_Placeholder, MSGBOX_NPC
	end

UndergroundPath_NorthEntrance_Trade_Text_DoYouHaveMonWantToTradeForMon_Placeholder:
	.string "Hi!\n"
	.string "Do you have a …?$"
@ END ditto:import_frlg_events
