CherrygrovePokecenter1F_TeacherScript::
	lock
	faceplayer
	goto_if_set FLAG_JOHTO_A1_GAVE_EGG_TO_ELM, CherrygrovePokecenter1F_EventScript_TeacherOpen
	msgbox CherrygrovePokecenter1F_TeacherBuilding, MSGBOX_DEFAULT
	release
	end

CherrygrovePokecenter1F_EventScript_TeacherOpen::
	msgbox CherrygrovePokecenter1F_TeacherOpen, MSGBOX_DEFAULT
	release
	end

@ Project Ditto: NEW LINE for Sasha's review (there is no upstairs here: the trade counter is downstairs)
CherrygrovePokecenter1F_TeacherBuilding:
	.string "They've put in a counter for trading\n"
	.string "POKéMON over a cable.\p"
	.string "I haven't worked up the nerve to try\n"
	.string "it yet.$"

CherrygrovePokecenter1F_TeacherOpen:
	.string "They've put in a counter for trading\n"
	.string "POKéMON over a cable.\p"
	.string "I traded POKéMON there already!$"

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

CherrygrovePokecenter1F_FisherText:
	.string "It's great. I can store any number of\n"
	.string "POKéMON, and it's all free.$"

CherrygrovePokecenter1F_GentlemanText:
	.string "That PC is free for any trainer to use.$"
@ END ditto:import_crystal_events
