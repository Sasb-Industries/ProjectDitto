@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for CherrygrovePokecenter1F, translated by tools/ditto/import_crystal_events.py.

CherrygrovePokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, CherrygrovePokecenter1F_OnTransition_Respawn
	.byte 0

CherrygrovePokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_CHERRYGROVE_CITY
	end

CherrygrovePokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_CHERRYGROVE_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

CherrygrovePokecenter1F_FisherScript::
	msgbox CherrygrovePokecenter1F_FisherText, MSGBOX_NPC
	end

CherrygrovePokecenter1F_GentlemanScript::
	msgbox CherrygrovePokecenter1F_GentlemanText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: checkevent; Crystal CherrygrovePokecenter1FTeacherScript)
CherrygrovePokecenter1F_TeacherScript::
	msgbox CherrygrovePokecenter1F_TeacherText_Placeholder, MSGBOX_NPC
	end

CherrygrovePokecenter1F_FisherText:
	.string "It's great. I can store any number of\n"
	.string "POKéMON, and it's all free.$"

CherrygrovePokecenter1F_GentlemanText:
	.string "That PC is free for any trainer to use.$"

CherrygrovePokecenter1F_TeacherText_Placeholder:
	.string "The COMMUNICATION CENTER upstairs was\n"
	.string "just built.$"
@ END ditto:import_crystal_events
