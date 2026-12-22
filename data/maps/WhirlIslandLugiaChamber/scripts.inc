
@ Project Ditto, area 9: LUGIA (Crystal's Lugia). It is in the chamber only while the player holds the
@ SILVER WING and has not fought it; as in Crystal it is gone once the battle starts, however it ends; if it was not caught it is back
@ after the Hoenn league (Sasha, 2026-12-21), as often as it takes.
WhirlIslandLugiaChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WhirlIslandLugiaChamber_OnTransition
	.byte 0

WhirlIslandLugiaChamber_OnTransition::
	setflag FLAG_JOHTO_HIDE_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA
	goto_if_set FLAG_JOHTO_STORY_CAUGHT_LUGIA, WhirlIslandLugiaChamber_EventScript_Return
	goto_if_unset FLAG_JOHTO_STORY_FOUGHT_LUGIA, WhirlIslandLugiaChamber_EventScript_CheckWing
	goto_if_unset FLAG_SYS_GAME_CLEAR, WhirlIslandLugiaChamber_EventScript_Return  @ not caught: back after the Hoenn league
WhirlIslandLugiaChamber_EventScript_CheckWing::
	checkitem ITEM_SILVER_WING
	goto_if_eq VAR_RESULT, FALSE, WhirlIslandLugiaChamber_EventScript_Return
	clearflag FLAG_JOHTO_HIDE_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA
WhirlIslandLugiaChamber_EventScript_Return::
	end

WhirlIslandLugiaChamber_Lugia::
	lock
	faceplayer
	msgbox WhirlIslandLugiaChamber_Text_Lugia, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_LUGIA, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setflag FLAG_JOHTO_STORY_FOUGHT_LUGIA
	setwildbattle SPECIES_LUGIA, 75  @ top of the clair stage's wild band + 5, rounded; Crystal's is 60
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_CAUGHT, WhirlIslandLugiaChamber_EventScript_Gone
	setflag FLAG_JOHTO_STORY_CAUGHT_LUGIA
WhirlIslandLugiaChamber_EventScript_Gone::
	removeobject LOCALID_LUGIA_CHAMBER_LUGIA
	release
	end

WhirlIslandLugiaChamber_Text_Lugia:
	.string "Gyaaas!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for WhirlIslandLugiaChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, WhirlIslandLugiaChamberLugiaCallback
@ END ditto:import_crystal_events
