@ Project Ditto: MEWTWO, from FireRed. Level: the area's wild band top (80) + 5 is above FireRed's 70,
@ so 85. Gone once beaten or caught; run from, it is back the next time you come.
CeruleanCave_B1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CeruleanCave_B1F_OnTransition
	.byte 0

CeruleanCave_B1F_OnTransition::
	call_if_unset FLAG_KANTO_STORY_FOUGHT_MEWTWO, CeruleanCave_B1F_EventScript_ShowMewtwo
	end

CeruleanCave_B1F_EventScript_ShowMewtwo::
	clearflag FLAG_KANTO_HIDE_MEWTWO
	return

CeruleanCave_B1F_EventScript_Mewtwo::
	lock
	faceplayer
	seteventmon SPECIES_MEWTWO, 85
	waitse
	playmoncry SPECIES_MEWTWO, CRY_MODE_ENCOUNTER
	message CeruleanCave_B1F_Text_Mew
	waitmessage
	waitmoncry
	delay 10
	playbgm MUS_RG_ENCOUNTER_GYM_LEADER, FALSE
	waitbuttonpress
	special BattleSetup_StartLegendaryBattle
	waitstate
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, CeruleanCave_B1F_EventScript_Mewtwo_Ran
	goto_if_eq VAR_RESULT, B_OUTCOME_PLAYER_TELEPORTED, CeruleanCave_B1F_EventScript_Mewtwo_Ran
	setflag FLAG_KANTO_STORY_FOUGHT_MEWTWO
	setflag FLAG_KANTO_HIDE_MEWTWO
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CeruleanCave_B1F_EventScript_Mewtwo_Won
	removeobject VAR_LAST_TALKED
	release
	end

CeruleanCave_B1F_EventScript_Mewtwo_Won::
	goto Common_EventScript_RemoveStaticPokemon

CeruleanCave_B1F_EventScript_Mewtwo_Ran::
	setvar VAR_0x8004, SPECIES_MEWTWO
	setflag FLAG_KANTO_HIDE_MEWTWO
	goto Common_EventScript_LegendaryFlewAway

CeruleanCave_B1F_Text_Mew:
	.string "Mew!$"

@ BEGIN ditto:import_frlg_events (generated, do not edit by hand)
@ FireRed's events for CeruleanCave_B1F, translated by tools/ditto/import_frlg_events.py.
@ FireRed map scripts not ported (story state): MAP_SCRIPT_ON_RESUME CeruleanCave_B1F_OnResume; MAP_SCRIPT_ON_TRANSITION CeruleanCave_B1F_OnTransition

CeruleanCave_B1F_EventScript_ItemUltraBall::
	finditem ITEM_ULTRA_BALL
	end

CeruleanCave_B1F_EventScript_ItemMaxRevive::
	finditem ITEM_MAX_REVIVE
	end
@ END ditto:import_frlg_events
