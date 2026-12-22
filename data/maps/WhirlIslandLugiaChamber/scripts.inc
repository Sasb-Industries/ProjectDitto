
@ Project Ditto, area 9: LUGIA (Crystal's Lugia). It is in the chamber only while the player holds the
@ SILVER WING and has not fought it; as in Crystal it is gone once the battle starts, however it ends.
WhirlIslandLugiaChamber_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, WhirlIslandLugiaChamber_OnTransition
	.byte 0

WhirlIslandLugiaChamber_OnTransition::
	setflag FLAG_JOHTO_HIDE_WHIRL_ISLAND_LUGIA_CHAMBER_LUGIA
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_LUGIA, WhirlIslandLugiaChamber_EventScript_Return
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
	setwildbattle SPECIES_LUGIA, 74  @ top of the clair stage's wild band + 5; Crystal's is 60
	dowildbattle
	removeobject LOCALID_LUGIA_CHAMBER_LUGIA
	release
	end

WhirlIslandLugiaChamber_Text_Lugia:
	.string "Gyaaas!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for WhirlIslandLugiaChamber, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, WhirlIslandLugiaChamberLugiaCallback
@ END ditto:import_crystal_events
