@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCity_House3, translated by tools/ditto/import_frlg_events.py.

CeruleanCity_House3_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed CeruleanCity_House3_EventScript_Dontae)
CeruleanCity_House3_EventScript_Dontae::
	msgbox CeruleanCity_House3_Trade_Text_DoYouHaveMonWouldYouTradeForMon_Placeholder, MSGBOX_NPC
	end

CeruleanCity_House3_EventScript_OldWoman::
	msgbox CeruleanCity_House3_Text_PleaseTradeWithMyHusband, MSGBOX_NPC
	end

CeruleanCity_House3_Trade_Text_DoYouHaveMonWouldYouTradeForMon_Placeholder:
	.string "Hello, there! Do you happen to\n"
	.string "have a …?$"

CeruleanCity_House3_Text_PleaseTradeWithMyHusband:
	.string "My husband likes trading POKéMON.\p"
	.string "You're collecting POKéMON for your\n"
	.string "POKéDEX, aren't you?\p"
	.string "Would you please trade with him?$"
@ END ditto:import_frlg_events
