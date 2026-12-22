@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ThreeIsland_BerryForest, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION ThreeIsland_BerryForest_OnTransition

ThreeIsland_BerryForest_MapScripts::
	.byte 0

@ Project Ditto placeholder: needs hand script (static encounter: setwildbattle; FireRed ThreeIsland_BerryForest_EventScript_Lostelle)
ThreeIsland_BerryForest_EventScript_Lostelle::
	msgbox ThreeIsland_BerryForest_Text_HelpScaryPokemon_Placeholder, MSGBOX_NPC
	end

ThreeIsland_BerryForest_EventScript_ItemMaxEther::
	finditem ITEM_MAX_ETHER
	end

ThreeIsland_BerryForest_EventScript_ItemFullHeal::
	finditem ITEM_FULL_HEAL
	end

ThreeIsland_BerryForest_EventScript_ItemMaxElixir::
	finditem ITEM_MAX_ELIXIR
	end

ThreeIsland_BerryForest_EventScript_BewareSign::
	msgbox ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_EventScript_WelcomeSign::
	msgbox ThreeIsland_BerryForest_Text_WelcomeToBerryForest, MSGBOX_SIGN
	end

ThreeIsland_BerryForest_Text_HelpScaryPokemon_Placeholder:
	.string "LOSTELLE: Whimper… Sniff…\n"
	.string "Oh! Please, help!$"

ThreeIsland_BerryForest_Text_BewareWildBerryLovingMons:
	.string "Beware of wild, BERRY-loving\n"
	.string "POKéMON!$"

ThreeIsland_BerryForest_Text_WelcomeToBerryForest:
	.string "Welcome to the BERRY FOREST\p"
	.string "Be friendly and share BERRIES with\n"
	.string "others and POKéMON.$"
@ END ditto:import_frlg_events
