@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for Route2_House, translated by tools/ditto/import_frlg_events.py.

Route2_House_MapScripts::
	.byte 0

Route2_House_EventScript_Scientist::
	msgbox Route2_House_Text_FaintedMonsCanUseFieldMoves, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed Route2_House_EventScript_Reyley)
Route2_House_EventScript_Reyley::
	msgbox Route2_House_Trade_Text_LookingForMonWannaTradeForMon_Placeholder, MSGBOX_NPC
	end

Route2_House_Text_FaintedMonsCanUseFieldMoves:
	.string "A fainted POKéMON just has no\n"
	.string "energy left to battle.\p"
	.string "It can still use moves like CUT\n"
	.string "outside of battle.$"

Route2_House_Trade_Text_LookingForMonWannaTradeForMon_Placeholder:
	.string "I'm looking for the POKéMON\n"
	.string "…!$"
@ END ditto:import_frlg_events
