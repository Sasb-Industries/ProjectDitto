@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_ExperimentRoom, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_ExperimentRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (in-game trade: special CreateInGameTradePokemon; FireRed CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett)
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_Garett::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Trade_Text_LookingForMonWannaTradeForMon_Placeholder, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift POKéMON: givemon; FireRed CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientist)
CinnabarIsland_PokemonLab_ExperimentRoom_EventScript_FossilScientist::
	msgbox CinnabarIsland_PokemonLab_ExperimentRoom_Text_HaveYouAFossilForMe_Placeholder, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ExperimentRoom_Trade_Text_LookingForMonWannaTradeForMon_Placeholder:
	.string "I'm looking for the POKéMON\n"
	.string "…!$"

CinnabarIsland_PokemonLab_ExperimentRoom_Text_HaveYouAFossilForMe_Placeholder:
	.string "Hiya!$"
@ END ditto:import_frlg_events
