
@ Project Ditto, area 9: HO-OH (Crystal's TinTowerHoOh). It stands here only while the player holds the
@ RAINBOW WING and has not fought it; as in Crystal it is gone once the battle starts, however it ends.
TinTowerRoof_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, TinTowerRoof_OnTransition
	.byte 0

TinTowerRoof_OnTransition::
	setflag FLAG_JOHTO_HIDE_TIN_TOWER_ROOF_HO_OH
	goto_if_set FLAG_JOHTO_STORY_FOUGHT_HO_OH, TinTowerRoof_EventScript_Return
	checkitem ITEM_RAINBOW_WING
	goto_if_eq VAR_RESULT, FALSE, TinTowerRoof_EventScript_Return
	clearflag FLAG_JOHTO_HIDE_TIN_TOWER_ROOF_HO_OH
TinTowerRoof_EventScript_Return::
	end

TinTowerRoof_TinTowerHoOh::
	lock
	faceplayer
	msgbox TinTowerRoof_Text_HoOh, MSGBOX_DEFAULT
	closemessage
	playmoncry SPECIES_HO_OH, CRY_MODE_ENCOUNTER
	delay 15
	waitmoncry
	setflag FLAG_JOHTO_STORY_FOUGHT_HO_OH
	setwildbattle SPECIES_HO_OH, 74, ITEM_SACRED_ASH  @ top of the clair stage's wild band + 5; Crystal's is 60
	dowildbattle
	removeobject LOCALID_TIN_TOWER_ROOF_HO_OH
	release
	end

TinTowerRoof_Text_HoOh:
	.string "Shaoooh!$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for TinTowerRoof, translated by tools/ditto/import_crystal_events.py.
@ Crystal map callback not ported: MAPCALLBACK_OBJECTS, TinTowerRoofHoOhCallback
@ END ditto:import_crystal_events
