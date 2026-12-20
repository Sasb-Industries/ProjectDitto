SilverCavePokecenter1F_MapScripts::
	.byte 0

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for SilverCavePokecenter1F, translated by tools/ditto/import_crystal_events.py.

SilverCavePokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_SILVER_CAVE_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

SilverCavePokecenter1F_GrannyScript::
	msgbox SilverCavePokecenter1F_GrannyText, MSGBOX_NPC
	end

SilverCavePokecenter1F_GrannyText:
	.string "Trainers who seek power climb MT.\p"
	.string "SILVER despite its many dangers…\p"
	.string "With their trusted POKéMON, they must\p"
	.string "feel they can go anywhere…$"
@ END ditto:import_crystal_events
