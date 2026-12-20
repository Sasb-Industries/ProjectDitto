@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonMansion_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD PokemonMansion_2F_OnLoad

PokemonMansion_2F_MapScripts::
	.byte 0

PokemonMansion_2F_EventScript_Arnie::
	trainerbattle_single TRAINER_KANTO_BURGLAR_ARNIE, PokemonMansion_1F_Text_ArnieIntro, PokemonMansion_1F_Text_ArnieDefeat
	msgbox PokemonMansion_1F_Text_ArniePostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_2F_EventScript_ItemCalcium::
	finditem ITEM_CALCIUM
	end

PokemonMansion_2F_EventScript_ItemZinc::
	finditem ITEM_ZINC
	end

PokemonMansion_2F_EventScript_ItemHPUp::
	finditem ITEM_HP_UP
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed PokemonMansion_2F_EventScript_Statue)
PokemonMansion_2F_EventScript_Statue::
	msgbox PokemonMansion_2F_PokemonMansion_Text_PressSecretSwitch_Placeholder, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly10th::
	msgbox PokemonMansion_1F_Text_ChristenedDiscoveredMonMew, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly5th::
	msgbox PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle, MSGBOX_SIGN
	end

PokemonMansion_2F_PokemonMansion_Text_PressSecretSwitch_Placeholder:
	.string "A secret switch!$"
@ END ditto:import_frlg_events
