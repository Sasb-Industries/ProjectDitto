@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_Lounge, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_Lounge_MapScripts::
	.byte 0

CinnabarIsland_PokemonLab_Lounge_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_Lounge_Text_FoundFossilInMtMoon, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton)
CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton::
	msgbox CinnabarIsland_PokemonLab_Lounge_Trade_Text_DoYouHaveMonWouldYouTradeForMon_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed CinnabarIsland_PokemonLab_Lounge_EventScript_Norma)
CinnabarIsland_PokemonLab_Lounge_EventScript_Norma::
	msgbox CinnabarIsland_PokemonLab_Lounge_Trade_Text_DoYouHaveMonWantToTradeForMon_Placeholder, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_Lounge_Text_FoundFossilInMtMoon:
	.string "I found this most remarkable fossil\n"
	.string "inside MT. MOON.\p"
	.string "I think it's of a rare, prehistoric\n"
	.string "POKéMON.$"

CinnabarIsland_PokemonLab_Lounge_Trade_Text_DoYouHaveMonWouldYouTradeForMon_Placeholder:
	.string "Hello, there! Do you happen to\n"
	.string "have a …?$"

CinnabarIsland_PokemonLab_Lounge_Trade_Text_DoYouHaveMonWantToTradeForMon_Placeholder:
	.string "Hi!\n"
	.string "Do you have a …?$"
@ END ditto:import_frlg_events
