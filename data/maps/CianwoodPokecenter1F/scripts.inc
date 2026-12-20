@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CianwoodPokecenter1F, translated by tools/ditto/import_crystal_events.py.

CianwoodPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CianwoodPokecenter1F_OnTransition_Respawn
	.byte 0

CianwoodPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_CIANWOOD_CITY
	end

CianwoodPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_CIANWOOD_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CianwoodPokecenter1F_LassScript::
	msgbox CianwoodPokecenter1F_LassText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal CianwoodGymGuideScript)
CianwoodPokecenter1F_CianwoodGymGuideScript::
	msgbox CianwoodPokecenter1F_CianwoodGymGuideText_Placeholder, MSGBOX_NPC
	end

CianwoodPokecenter1F_SuperNerdScript::
	msgbox CianwoodPokecenter1F_SuperNerdText, MSGBOX_NPC
	end

CianwoodPokecenter1F_LassText:
	.string "Did you meet the POKéMANIAC?\p"
	.string "He's always brag-ging about his rare\n"
	.string "POKéMON.$"

CianwoodPokecenter1F_CianwoodGymGuideText_Placeholder:
	.string "The POKéMON GYM trainers here are\n"
	.string "macho bullies.$"

CianwoodPokecenter1F_SuperNerdText:
	.string "I love showing off the POKéMON that\p"
	.string "I've raised. Don't you?\p"
	.string "I'm going to get into a bunch of\p"
	.string "battles, and show off my POKéMON!$"
@ END ditto:import_crystal_events
