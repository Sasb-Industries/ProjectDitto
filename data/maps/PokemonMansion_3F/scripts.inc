@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonMansion_3F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD PokemonMansion_3F_OnLoad

PokemonMansion_3F_MapScripts::
	.byte 0

PokemonMansion_3F_EventScript_Simon::
	trainerbattle_single TRAINER_KANTO_BURGLAR_SIMON, PokemonMansion_1F_Text_SimonIntro, PokemonMansion_1F_Text_SimonDefeat
	msgbox PokemonMansion_1F_Text_SimonPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_3F_EventScript_Braydon::
	trainerbattle_single TRAINER_KANTO_SCIENTIST_BRAYDON, PokemonMansion_1F_Text_BraydonIntro, PokemonMansion_1F_Text_BraydonDefeat
	msgbox PokemonMansion_1F_Text_BraydonPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonMansion_3F_EventScript_ItemMaxPotion::
	finditem ITEM_MAX_POTION
	end

PokemonMansion_3F_EventScript_ItemIron::
	finditem ITEM_IRON
	end

PokemonMansion_3F_EventScript_DiaryFeb6th::
	msgbox PokemonMansion_1F_Text_MewGaveBirthToMewtwo, MSGBOX_SIGN
	end

@ Project Ditto placeholder: needs hand script (changes the map: special DrawWholeMapView; FireRed PokemonMansion_3F_EventScript_Statue)
PokemonMansion_3F_EventScript_Statue::
	msgbox PokemonMansion_3F_PokemonMansion_Text_PressSecretSwitch_Placeholder, MSGBOX_SIGN
	end

PokemonMansion_3F_PokemonMansion_Text_PressSecretSwitch_Placeholder:
	.string "A secret switch!$"
@ END ditto:import_frlg_events
