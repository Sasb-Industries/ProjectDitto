@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for VioletPokecenter1F, translated by tools/ditto/import_crystal_events.py.

VioletPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VioletPokecenter1F_OnTransition_Respawn
	.byte 0

VioletPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_VIOLET_CITY
	end

VioletPokecenter1F_VioletPokecenterNurse::
	setvar VAR_0x800B, LOCALID_VIOLET_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

VioletPokecenter1F_GameboyKidScript::
	msgbox VioletPokecenter1F_GameboyKidText, MSGBOX_NPC
	end

VioletPokecenter1F_GentlemanScript::
	msgbox VioletPokecenter1F_GentlemanText, MSGBOX_NPC
	end

VioletPokecenter1F_YoungsterScript::
	msgbox VioletPokecenter1F_YoungsterText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gift Pokemon: giveegg; Crystal VioletPokecenter1F_ElmsAideScript)
VioletPokecenter1F_ElmsAideScript::
	msgbox VioletPokecenter1F_VioletPokecenterElmsAideFavorText_Placeholder, MSGBOX_NPC
	end

VioletPokecenter1F_GameboyKidText:
	.string "A guy named BILL made the POKéMON PC\n"
	.string "storage system.$"

VioletPokecenter1F_GentlemanText:
	.string "It was around three years ago.\p"
	.string "TEAM ROCKET was up to no good with\n"
	.string "POKéMON.\p"
	.string "But justice pre-vailed--a young kid\n"
	.string "broke 'em up.$"

VioletPokecenter1F_YoungsterText:
	.string "POKéMON are smart. They won't obey a\p"
	.string "trainer they don't respect.\p"
	.string "Without the right GYM BADGES, they\p"
	.string "will just do as they please.$"

VioletPokecenter1F_VioletPokecenterElmsAideFavorText_Placeholder:
	.string "{PLAYER}, long time, no see.$"
@ END ditto:import_crystal_events
