@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_ResearchRoom, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_ResearchRoom_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (move tutor: special ChooseMonForMoveTutor; FireRed CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor)
CinnabarIsland_PokemonLab_ResearchRoom_EventScript_MetronomeTutor::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_MetronomeTeach_Placeholder, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_AmberPipe::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_EventScript_Computer::
	msgbox CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail, MSGBOX_SIGN
	end

CinnabarIsland_PokemonLab_ResearchRoom_Text_MetronomeTeach_Placeholder:
	.string "Tch-tch-tch!\n"
	.string "I'll teach you a nifty move.$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_EeveeCanEvolveIntroThreeMons:
	.string "EEVEE can evolve into one of three\n"
	.string "kinds of POKéMON.$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_AnAmberPipe:
	.string "An amber pipe!$"

CinnabarIsland_PokemonLab_ResearchRoom_Text_LegendaryBirdEmail:
	.string "There's an e-mail message.\p"
	.string "… … …\p"
	.string "There are three legendary bird\n"
	.string "POKéMON.\p"
	.string "They are ARTICUNO, ZAPDOS, and\n"
	.string "MOLTRES.\p"
	.string "Their whereabouts are unknown.\p"
	.string "We plan to explore the cavern\n"
	.string "close to CERULEAN.\p"
	.string "From: POKéMON RESEARCH TEAM…$"
@ END ditto:import_frlg_events
