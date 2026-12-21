@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for EcruteakPokecenter1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): EcruteakPokecenter1FMeetBillScene, SCENE_ECRUTEAKPOKECENTER1F_MEET_BILL
@ Crystal scene script not ported (story state): EcruteakPokecenter1FNoopScene, SCENE_ECRUTEAKPOKECENTER1F_NOOP

EcruteakPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EcruteakPokecenter1F_OnTransition_Respawn
	.byte 0

EcruteakPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_ECRUTEAK_CITY
	end

EcruteakPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_ECRUTEAK_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Project Ditto placeholder: needs hand script (Crystal special: special CheckMobileAdapterStatusSpecial; Crystal EcruteakPokecenter1FPokefanMScript)
EcruteakPokecenter1F_PokefanMScript::
	msgbox EcruteakPokecenter1F_PokefanMText_Placeholder, MSGBOX_NPC
	end

EcruteakPokecenter1F_CooltrainerFScript::
	msgbox EcruteakPokecenter1F_CooltrainerFText, MSGBOX_NPC
	end

EcruteakPokecenter1F_GymGuideScript::
	msgbox EcruteakPokecenter1F_GymGuideText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
EcruteakPokecenter1F_ObjectEvent::
	end

EcruteakPokecenter1F_PokefanMText_Placeholder:
	.string "The way the KIMONO GIRLS dance is\n"
	.string "marvelous. Just like the way they use\l"
	.string "their POKéMON.$"

EcruteakPokecenter1F_CooltrainerFText:
	.string "MORTY, the GYM LEADER, is soooo cool.\p"
	.string "His POKéMON are really tough too.$"

EcruteakPokecenter1F_GymGuideText:
	.string "LAKE OF RAGE…\p"
	.string "The appearance of a GYARADOS swarm…\p"
	.string "I smell a conspiracy. I know it!$"
@ END ditto:import_crystal_events
