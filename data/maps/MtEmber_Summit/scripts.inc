
MtEmber_Summit_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MtEmber_Summit_OnTransition
	.byte 0

MtEmber_Summit_OnTransition:
	call_if_unset FLAG_KANTO_STORY_FOUGHT_MOLTRES, MtEmber_Summit_EventScript_ShowMoltres
	end

MtEmber_Summit_EventScript_ShowMoltres::
	clearflag FLAG_KANTO_HIDE_MOLTRES
	return

@ Project Ditto: Moltres at FireRed's 50 or the area band's top + 5, whichever is higher, rounded to a multiple of 5 (decided): 55. Gone once
@ beaten or caught; run from, it is back the next time.
MtEmber_Summit_EventScript_Moltres::
	lock
	faceplayer
	seteventmon SPECIES_MOLTRES, 55
	waitse
	playmoncry SPECIES_MOLTRES, CRY_MODE_ENCOUNTER
	message MtEmber_Summit_Text_Gyaoo
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, FALSE
	waitbuttonpress
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, MtEmber_Summit_EventScript_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, MtEmber_Summit_EventScript_Ran
	setflag FLAG_KANTO_STORY_FOUGHT_MOLTRES
	setflag FLAG_KANTO_HIDE_MOLTRES
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, MtEmber_Summit_EventScript_Won
	removeobject VAR_LAST_TALKED
	release
	end

MtEmber_Summit_EventScript_Won::
	goto Common_EventScript_RemoveStaticPokemon

MtEmber_Summit_EventScript_Ran::
	setvar VAR_0x8004, SPECIES_MOLTRES
	setflag FLAG_KANTO_HIDE_MOLTRES
	goto Common_EventScript_LegendaryFlewAway

MtEmber_Summit_Text_Gyaoo:
	.string "Gyaoo!$"

@ Project Ditto: Jirachi's wishes (data/scripts/ditto_wishes.inc).
MtEmber_Summit_DittoWishSpot::
	goto DittoWish_EventScript_KantoSpot

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for MtEmber_Summit, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_TRANSITION MtEmber_Summit_OnTransition; MAP_SCRIPT_ON_RESUME MtEmber_Summit_OnResume
@ END ditto:import_frlg_events
