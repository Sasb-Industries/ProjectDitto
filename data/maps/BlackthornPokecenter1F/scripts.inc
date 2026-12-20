@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for BlackthornPokecenter1F, translated by tools/ditto/import_crystal_events.py.

BlackthornPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, BlackthornPokecenter1F_OnTransition_Respawn
	.byte 0

BlackthornPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_BLACKTHORN_CITY
	end

BlackthornPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_BLACKTHORN_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

BlackthornPokecenter1F_GentlemanScript::
	msgbox BlackthornPokecenter1F_GentlemanText, MSGBOX_NPC
	end

BlackthornPokecenter1F_TwinScript::
	msgbox BlackthornPokecenter1F_TwinText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (standard script HappinessCheckScript; Crystal BlackthornPokecenter1FCooltrainerMScript)
BlackthornPokecenter1F_CooltrainerMScript::
	end

BlackthornPokecenter1F_GentlemanText:
	.string "Deep inside far-off INDIGO PLATEAU\p"
	.string "is the POKéMON LEAGUE.\p"
	.string "I hear the best trainers gather\p"
	.string "there from around the country.$"

BlackthornPokecenter1F_TwinText:
	.string "There was this move I just had\p"
	.string "to teach my POKé MON.\p"
	.string "So I got the MOVE DELETER to make it\n"
	.string "forget an HM move.$"
@ END ditto:import_crystal_events
