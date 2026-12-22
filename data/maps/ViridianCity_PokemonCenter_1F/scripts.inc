@ Project Ditto: explains how trade evolutions (Sasha, 2026-12-21) and the old friendship
@ evolutions (2026-12-22) work here.
ViridianCity_PokemonCenter_1F_EventScript_EvolutionExplainer::
	msgbox ViridianCity_PokemonCenter_1F_Text_EvolutionExplainer, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
ViridianCity_PokemonCenter_1F_Text_EvolutionExplainer:
	.string "No need to trade to evolve here!\n"
	.string "Some POKéMON do it by level.\p"
	.string "Others evolve when you use a certain\n"
	.string "item on them, like a STONE.\p"
	.string "Little PICHU and TOGEPI grow up by\n"
	.string "level, too. So do GOLBAT and CHANSEY.\p"
	.string "An EEVEE of LV. 30 becomes ESPEON in\n"
	.string "the daytime, or UMBREON at night.$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for ViridianCity_PokemonCenter_1F, translated by tools/ditto/import_frlg_events.py.

ViridianCity_PokemonCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, ViridianCity_PokemonCenter_1F_OnTransition_Respawn
	.byte 0

ViridianCity_PokemonCenter_1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_KANTO_VIRIDIAN_CITY
	end

ViridianCity_PokemonCenter_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_VIRIDIAN_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

ViridianCity_PokemonCenter_1F_EventScript_Gentleman::
	msgbox ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Boy::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_EventScript_Youngster::
	msgbox ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons, MSGBOX_NPC
	end

ViridianCity_PokemonCenter_1F_Text_FeelFreeToUsePC:
	.string "Please feel free to use that PC in\n"
	.string "the corner.\p"
	.string "The receptionist told me so.\n"
	.string "It's so kind of her!$"

ViridianCity_PokemonCenter_1F_Text_PokeCenterInEveryTown:
	.string "There's a POKéMON CENTER in every\n"
	.string "town ahead.\p"
	.string "They charge no money, so don't\n"
	.string "be shy about healing POKéMON.$"

ViridianCity_PokemonCenter_1F_Text_PokeCentersHealMons:
	.string "POKéMON CENTERS heal your tired,\n"
	.string "hurt, or fainted POKéMON.\p"
	.string "They make all POKéMON completely\n"
	.string "healthy.$"
@ END ditto:import_frlg_events
