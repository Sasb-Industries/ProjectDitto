@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for MahoganyPokecenter1F, translated by tools/ditto/import_crystal_events.py.

MahoganyPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MahoganyPokecenter1F_OnTransition_Respawn
	.byte 0

MahoganyPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_MAHOGANY_TOWN
	end

MahoganyPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_MAHOGANY_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

MahoganyPokecenter1F_PokefanMScript::
	msgbox MahoganyPokecenter1F_PokefanMText, MSGBOX_NPC
	end

MahoganyPokecenter1F_YoungsterScript::
	msgbox MahoganyPokecenter1F_YoungsterText, MSGBOX_NPC
	end

MahoganyPokecenter1F_CooltrainerFScript::
	msgbox MahoganyPokecenter1F_CooltrainerFText, MSGBOX_NPC
	end

MahoganyPokecenter1F_PokefanMText:
	.string "What's this? TEAM ROCKET has come\n"
	.string "back?\p"
	.string "I saw some men in black at LAKE OF\n"
	.string "RAGE…$"

MahoganyPokecenter1F_YoungsterText:
	.string "I stop my POKéMON from evolving too\n"
	.string "early.\p"
	.string "I make them learn certain moves\n"
	.string "be-fore I let them evolve.$"

MahoganyPokecenter1F_CooltrainerFText:
	.string "POKéMON do become stronger when they\p"
	.string "evolve, but they also learn moves more\n"
	.string "slowly.$"
@ END ditto:import_crystal_events
