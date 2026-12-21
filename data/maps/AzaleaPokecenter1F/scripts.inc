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

AzaleaPokecenter1F_GentlemanScript::
	msgbox AzaleaPokecenter1F_GentlemanText, MSGBOX_NPC
	end

AzaleaPokecenter1F_FishingGuruScript::
	msgbox AzaleaPokecenter1F_FishingGuruText, MSGBOX_NPC
	end

AzaleaPokecenter1F_PokefanFScript::
	msgbox AzaleaPokecenter1F_PokefanFText, MSGBOX_NPC
	end

AzaleaPokecenter1F_GentlemanText:
	.string "Do your POKéMON know HM moves?\p"
	.string "Those moves can be used even if your\n"
	.string "POKéMON has fainted.$"

AzaleaPokecenter1F_FishingGuruText:
	.string "BILL's PC can store up to 20 POKéMON\n"
	.string "per BOX.$"

AzaleaPokecenter1F_PokefanFText:
	.string "Do you know about APRICORNS?\p"
	.string "Crack one open, hollow it out and fit it\n"
	.string "with a special device.\p"
	.string "Then you can catch POKéMON with it.\p"
	.string "Before POKé BALLS were invented,\n"
	.string "everyone used APRICORNS.$"
@ END ditto:import_crystal_events
