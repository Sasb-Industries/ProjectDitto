@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for Route32Pokecenter1F, translated by tools/ditto/import_crystal_events.py.

Route32Pokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route32Pokecenter1F_OnTransition_Respawn
	.byte 0

Route32Pokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_ROUTE_32
	end

Route32Pokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_ROUTE_32_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: verbosegiveitem; Crystal Route32Pokecenter1FFishingGuruScript)
Route32Pokecenter1F_FishingGuruScript::
	msgbox Route32Pokecenter1F_FishingGuruText_Question_Placeholder, MSGBOX_NPC
	end

Route32Pokecenter1F_CooltrainerFScript::
	msgbox Route32Pokecenter1F_CooltrainerFText, MSGBOX_NPC
	end

Route32Pokecenter1F_FishingGuruText_Question_Placeholder:
	.string "This is a great fishing spot.$"

Route32Pokecenter1F_CooltrainerFText:
	.string "What should I make my POKéMON hold?\p"
	.string "Maybe an item that increases ATTACK\n"
	.string "power…$"
@ END ditto:import_crystal_events
