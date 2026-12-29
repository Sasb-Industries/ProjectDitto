@ Project Ditto: Power Plant statics, hand-scripted from FireRed (kanto_scripting.md, area 7).
@ Levels follow the brief: the two ELECTRODE at the top of this area's wild band (kanto_levels.py, stage
@ "blaine": 47-50) instead of FireRed's 34; ZAPDOS at FireRed's own 50 (Sasha, 2026-12-29: the plant opens
@ with the Thunder Badge, when a team is about Lv 50). Like FireRed they are gone once beaten, caught or run from, and stay if the player
@ whites out (the hide flag is set only after the battle).

PowerPlant_EventScript_Zapdos::
	lock
	faceplayer
	seteventmon SPECIES_ZAPDOS, 50
	waitse
	playmoncry SPECIES_ZAPDOS, CRY_MODE_ENCOUNTER
	message PowerPlant_Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, FALSE
	waitbuttonpress
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, PowerPlant_EventScript_DefeatedZapdos
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, PowerPlant_EventScript_RanFromZapdos
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, PowerPlant_EventScript_RanFromZapdos
	setflag FLAG_KANTO_HIDE_ZAPDOS
	removeobject VAR_LAST_TALKED
	release
	end

PowerPlant_EventScript_DefeatedZapdos::
	setflag FLAG_KANTO_HIDE_ZAPDOS
	goto Common_EventScript_RemoveStaticPokemon
	end

PowerPlant_EventScript_RanFromZapdos::
	setflag FLAG_KANTO_HIDE_ZAPDOS
	setvar VAR_0x8004, SPECIES_ZAPDOS
	goto Common_EventScript_LegendaryFlewAway
	end

PowerPlant_EventScript_Electrode1::
	lock
	faceplayer
	call PowerPlant_EventScript_FightElectrode
	setflag FLAG_KANTO_HIDE_POWER_PLANT_ELECTRODE_1
	goto Common_EventScript_RemoveStaticPokemon
	end

PowerPlant_EventScript_Electrode2::
	lock
	faceplayer
	call PowerPlant_EventScript_FightElectrode
	setflag FLAG_KANTO_HIDE_POWER_PLANT_ELECTRODE_2
	goto Common_EventScript_RemoveStaticPokemon
	end

@ Returns after a win, a run or a catch; a whiteout never comes back here, so the ELECTRODE stays.
PowerPlant_EventScript_FightElectrode::
	setwildbattle SPECIES_ELECTRODE, 50
	waitse
	playmoncry SPECIES_ELECTRODE, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	dowildbattle
	return

PowerPlant_Text_Gyaoo:
	.string "Gyaoo!$"

@ Project Ditto: Crystal's Power Plant manager gives ZAP CANNON; here it lies in the plant.
PowerPlant_EventScript_ItemTM59::
	finditem ITEM_TM59
	end

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for PowerPlant, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME PowerPlant_OnResume; MAP_SCRIPT_ON_TRANSITION PowerPlant_OnTransition

PowerPlant_MapScripts::
	.byte 0

PowerPlant_EventScript_ItemMaxPotion::
	finditem ITEM_MAX_POTION
	end

PowerPlant_EventScript_ItemTM17::
	finditem ITEM_TM17
	end

PowerPlant_EventScript_ItemTM25::
	finditem ITEM_TM25
	end

PowerPlant_EventScript_ItemThunderStone::
	finditem ITEM_THUNDER_STONE
	end

PowerPlant_EventScript_ItemElixir::
	finditem ITEM_ELIXIR
	end
@ END ditto:import_frlg_events
