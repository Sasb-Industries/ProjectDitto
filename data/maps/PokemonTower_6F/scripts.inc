@ Project Ditto: hand-scripted from FireRed (kanto_scripting.md, area 4).
@ The Marowak ghost blocks the stairs to 7F, as in FireRed. StartMarowakBattle (battle_setup.c)
@ fights it as a GHOST battle: without the SILPH SCOPE it cannot be identified or hurt and the
@ player can only run; with it the ghost is unmasked as MAROWAK Lv 40. It cannot be caught.
@ VAR_RESULT is FALSE once the spirit was calmed (the player won). The triggers fire while
@ VAR_TEMP_2 is 0; the map script sets it once the spirit is calmed.
PokemonTower_6F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PokemonTower_6F_OnTransition
	.byte 0

PokemonTower_6F_OnTransition::
	call_if_set FLAG_KANTO_STORY_MAROWAK_CALMED, PokemonTower_6F_EventScript_DisableGhostTriggers
	end

PokemonTower_6F_EventScript_DisableGhostTriggers::
	setvar VAR_TEMP_2, 1
	return

PokemonTower_6F_EventScript_MarowakGhost::
	lockall
	msgbox PokemonTower_6F_Text_BeGoneIntruders, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_MAROWAK, 40
	special StartMarowakBattle
	goto_if_eq VAR_RESULT, FALSE, PokemonTower_6F_EventScript_DefeatedMarowakGhost
	applymovement LOCALID_PLAYER, PokemonTower_6F_Movement_ForcePlayerUp
	waitmovement 0
	releaseall
	end

PokemonTower_6F_EventScript_DefeatedMarowakGhost::
	message PokemonTower_6F_Text_GhostWasCubonesMother
	waitmessage
	waitse
	playmoncry SPECIES_MAROWAK, CRY_MODE_NORMAL
	waitbuttonpress
	waitmoncry
	msgbox PokemonTower_6F_Text_MothersSpiritWasCalmed, MSGBOX_DEFAULT
	setflag FLAG_KANTO_STORY_MAROWAK_CALMED
	setvar VAR_TEMP_2, 1
	releaseall
	end

PokemonTower_6F_Movement_ForcePlayerUp:
	walk_up
	step_end

PokemonTower_6F_Text_BeGoneIntruders:
	.string "Be gone…\n"
	.string "Intruders…$"

PokemonTower_6F_Text_GhostWasCubonesMother:
	.string "The ghost was the restless spirit\n"
	.string "of CUBONE's mother!$"

PokemonTower_6F_Text_MothersSpiritWasCalmed:
	.string "The mother's spirit was calmed.\p"
	.string "It departed to the afterlife…$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PokemonTower_6F, translated by tools/ditto/import_frlg_events.py.
@ FireRed trigger not placed: (11, 15) VAR_MAP_SCENE_POKEMON_TOWER_6F == 0 -> PokemonTower_6F_EventScript_MarowakGhost
@ FireRed trigger not placed: (12, 16) VAR_MAP_SCENE_POKEMON_TOWER_6F == 0 -> PokemonTower_6F_EventScript_MarowakGhost

PokemonTower_6F_EventScript_Angelica::
	trainerbattle_single TRAINER_KANTO_CHANNELER_ANGELICA, PokemonTower_6F_Text_AngelicaIntro, PokemonTower_6F_Text_AngelicaDefeat
	msgbox PokemonTower_6F_Text_AngelicaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_6F_EventScript_Jennifer::
	trainerbattle_single TRAINER_KANTO_CHANNELER_JENNIFER, PokemonTower_6F_Text_JenniferIntro, PokemonTower_6F_Text_JenniferDefeat
	msgbox PokemonTower_6F_Text_JenniferPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_6F_EventScript_Emilia::
	trainerbattle_single TRAINER_KANTO_CHANNELER_EMILIA, PokemonTower_6F_Text_EmiliaIntro, PokemonTower_6F_Text_EmiliaDefeat
	msgbox PokemonTower_6F_Text_EmiliaPostBattle, MSGBOX_AUTOCLOSE
	end

PokemonTower_6F_EventScript_ItemRareCandy::
	finditem ITEM_RARE_CANDY
	end

PokemonTower_6F_EventScript_ItemXAccuracy::
	finditem ITEM_X_ACCURACY
	end

PokemonTower_6F_Text_AngelicaIntro:
	.string "Give…me…\n"
	.string "blood…$"

PokemonTower_6F_Text_AngelicaDefeat:
	.string "Groan!$"

PokemonTower_6F_Text_AngelicaPostBattle:
	.string "I feel anemic and weak…$"

PokemonTower_6F_Text_JenniferIntro:
	.string "Ke…ke…ke…\n"
	.string "ke…ke…ke!$"

PokemonTower_6F_Text_JenniferDefeat:
	.string "Keee!$"

PokemonTower_6F_Text_JenniferPostBattle:
	.string "What's going on here?$"

PokemonTower_6F_Text_EmiliaIntro:
	.string "Urff…\n"
	.string "Kwaah!$"

PokemonTower_6F_Text_EmiliaDefeat:
	.string "Something fell out!$"

PokemonTower_6F_Text_EmiliaPostBattle:
	.string "My hair didn't fall out!\n"
	.string "It was a malevolent spirit!$"
@ END ditto:import_frlg_events
