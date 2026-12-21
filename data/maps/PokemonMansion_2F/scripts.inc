@ Project Ditto: Pokemon Mansion 2F. FireRed's OnLoad redraws this floor's barriers when the
@ switch is on; the statue is FireRed's.
PokemonMansion_2F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, PokemonMansion_2F_OnLoad
	.byte 0

PokemonMansion_2F_OnLoad::
	call_if_set FLAG_KANTO_STORY_MANSION_SWITCH_STATE, PokemonMansion_EventScript_PressSwitch_2F
	end

PokemonMansion_2F_EventScript_Statue::
	lockall
	setvar VAR_0x8004, 1
	call PokemonMansion_EventScript_SecretSwitch
	playse SE_UNLOCK
	special DrawWholeMapView
	waitse
	releaseall
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonMansion_2F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_LOAD PokemonMansion_2F_OnLoad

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

PokemonMansion_2F_EventScript_DiaryJuly10th::
	msgbox PokemonMansion_1F_Text_ChristenedDiscoveredMonMew, MSGBOX_SIGN
	end

PokemonMansion_2F_EventScript_DiaryJuly5th::
	msgbox PokemonMansion_1F_Text_NewMonDiscoveredInGuyanaJungle, MSGBOX_SIGN
	end
@ END ditto:import_frlg_events
