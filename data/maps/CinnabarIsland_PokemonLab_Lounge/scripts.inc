
@ In-game trade (FireRed CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton), INGAME_TRADE_ELECTRODE; subroutines in data/scripts/ditto_kanto_trades.inc.
CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_ELECTRODE
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_ESPHERE, CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Done
	msgbox DittoKanto_Trade_Text_DoYouHaveWould, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Wrong
	msgbox DittoKanto_Trade_Text_Thanks, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_ESPHERE
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Declined::
	msgbox DittoKanto_Trade_Text_WellIfYouDont, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_ThisIsntMon, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Clifton_Done::
	msgbox DittoKanto_Trade_Text_HasGrownStronger, MSGBOX_DEFAULT
	release
	end

@ In-game trade (FireRed CinnabarIsland_PokemonLab_Lounge_EventScript_Norma), INGAME_TRADE_TANGELA; subroutines in data/scripts/ditto_kanto_trades.inc.
CinnabarIsland_PokemonLab_Lounge_EventScript_Norma::
	lock
	faceplayer
	setvar VAR_0x8008, INGAME_TRADE_TANGELA
	call DittoKanto_Trade_GetInfo
	goto_if_set FLAG_KANTO_STORY_TRADE_TANGENY, CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Done
	msgbox DittoKanto_Trade_Text_DoYouHaveWant, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Declined
	call DittoKanto_Trade_Try
	goto_if_eq VAR_RESULT, DITTO_TRADE_NONE, CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Declined
	goto_if_eq VAR_RESULT, DITTO_TRADE_WRONG, CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Wrong
	msgbox DittoKanto_Trade_Text_YoureAPal, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_TRADE_TANGENY
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Declined::
	msgbox DittoKanto_Trade_Text_ThatsTooBad, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Wrong::
	bufferspeciesname STR_VAR_1, VAR_0x8009
	msgbox DittoKanto_Trade_Text_ThisIsNoMon, MSGBOX_DEFAULT
	release
	end

CinnabarIsland_PokemonLab_Lounge_EventScript_Norma_Done::
	msgbox DittoKanto_Trade_Text_HowIsMyOldMon, MSGBOX_DEFAULT
	release
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CinnabarIsland_PokemonLab_Lounge, translated by tools/ditto/import_frlg_events.py.

CinnabarIsland_PokemonLab_Lounge_MapScripts::
	.byte 0

CinnabarIsland_PokemonLab_Lounge_EventScript_Scientist::
	msgbox CinnabarIsland_PokemonLab_Lounge_Text_FoundFossilInMtMoon, MSGBOX_NPC
	end

CinnabarIsland_PokemonLab_Lounge_Text_FoundFossilInMtMoon:
	.string "I found this most remarkable fossil\n"
	.string "inside MT. MOON.\p"
	.string "I think it's of a rare, prehistoric\n"
	.string "POKéMON.$"
@ END ditto:import_frlg_events
