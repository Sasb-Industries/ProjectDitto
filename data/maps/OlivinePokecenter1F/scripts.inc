@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivinePokecenter1F, translated by tools/ditto/import_crystal_events.py.

OlivinePokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OlivinePokecenter1F_OnTransition_Respawn
	.byte 0

OlivinePokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_OLIVINE_CITY
	end

OlivinePokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_OLIVINE_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Project Ditto placeholder: needs hand script (standard script HappinessCheckScript; Crystal OlivinePokecenter1FFishingGuruScript)
OlivinePokecenter1F_FishingGuruScript::
	end

OlivinePokecenter1F_FisherScript::
	msgbox OlivinePokecenter1F_FisherText, MSGBOX_NPC
	end

OlivinePokecenter1F_TeacherScript::
	msgbox OlivinePokecenter1F_TeacherText, MSGBOX_NPC
	end

OlivinePokecenter1F_FisherText:
	.string "The SAILOR in the OLIVINE CAFE next\p"
	.string "door is really generous.\p"
	.string "He taught my POKéMON STRENGTH.\p"
	.string "Now it can move big boulders.$"

OlivinePokecenter1F_TeacherText:
	.string "There's a person in CIANWOOD CITY\n"
	.string "across the sea.\p"
	.string "I heard him brag-ging about his rare\n"
	.string "POKéMON.$"
@ END ditto:import_crystal_events
