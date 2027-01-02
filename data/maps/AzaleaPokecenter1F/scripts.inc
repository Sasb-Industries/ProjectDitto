AzaleaPokecenter1F_GentlemanScript::
	msgbox AzaleaPokecenter1F_Text_Gentleman, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
AzaleaPokecenter1F_Text_Gentleman:
	.string "Some HMs don't even have to be taught.\p"
	.string "For WHIRLPOOL, a POKéMON that could\n"
	.string "learn it is enough.$"

AzaleaPokecenter1F_FishingGuruScript::
	msgbox AzaleaPokecenter1F_Text_FishingGuru, MSGBOX_NPC
	end

@ Project Ditto: NEW LINE for Sasha's review
AzaleaPokecenter1F_Text_FishingGuru:
	.string "BILL's PC has 16 BOXES now, and each one\n"
	.string "holds 30 POKéMON.\p"
	.string "I've filled one with MAGIKARP.$"

@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for AzaleaPokecenter1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): AzaleaPokecenter1FNoopScene

AzaleaPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, AzaleaPokecenter1F_OnTransition_Respawn
	.byte 0

AzaleaPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_AZALEA_TOWN
	end

AzaleaPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_AZALEA_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

AzaleaPokecenter1F_PokefanFScript::
	msgbox AzaleaPokecenter1F_PokefanFText, MSGBOX_NPC
	end

AzaleaPokecenter1F_PokefanFText:
	.string "Do you know about APRICORNS?\p"
	.string "Crack one open, hollow it out and fit it\n"
	.string "with a special device.\p"
	.string "Then you can catch POKéMON with it.\p"
	.string "Before POKé BALLS were invented,\n"
	.string "everyone used APRICORNS.$"
@ END ditto:import_crystal_events
