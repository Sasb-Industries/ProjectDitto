@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for GoldenrodPokecenter1F, translated by tools/ditto/import_crystal_events.py.
@ Crystal trigger not placed: (3, 7) SCENE_GOLDENRODPOKECENTER1F_GS_BALL -> GoldenrodPokecenter1F_GSBallSceneLeft
@ Crystal trigger not placed: (4, 7) SCENE_GOLDENRODPOKECENTER1F_GS_BALL -> GoldenrodPokecenter1F_GSBallSceneRight

GoldenrodPokecenter1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, GoldenrodPokecenter1F_OnTransition_Respawn
	.byte 0

GoldenrodPokecenter1F_OnTransition_Respawn:
	setrespawn HEAL_LOCATION_JOHTO_GOLDENROD_CITY
	end

GoldenrodPokecenter1F_NurseScript::
	setvar VAR_0x800B, LOCALID_GOLDENROD_POKECENTER_1F_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
GoldenrodPokecenter1F_ObjectEvent::
	end

GoldenrodPokecenter1F_GameboyKidScript::
	msgbox GoldenrodPokecenter1F_GameboyKidText, MSGBOX_NPC
	end

GoldenrodPokecenter1F_LassScript::
	msgbox GoldenrodPokecenter1F_LassText, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (gives or checks items: giveitem; Crystal GoldenrodPokecenter1FPokefanF)
GoldenrodPokecenter1F_PokefanF::
	msgbox GoldenrodPokecenter1F_PokefanFDoYouHaveEonMailText_Placeholder, MSGBOX_NPC
	end

GoldenrodPokecenter1F_GameboyKidText:
	.string "The COLOSSEUM upstairs is for link\n"
	.string "battles.\p"
	.string "Battle records are posted on the\p"
	.string "wall, so I can't afford to lose.$"

GoldenrodPokecenter1F_LassText:
	.string "A higher level POKéMON doesn't always\n"
	.string "win.\p"
	.string "After all, it may have a type\n"
	.string "dis-advantage.\p"
	.string "I don't think there is a single\p"
	.string "POKéMON that is the toughest.$"

GoldenrodPokecenter1F_PokefanFDoYouHaveEonMailText_Placeholder:
	.string "Oh my, your pack looks so heavy!$"
@ END ditto:import_crystal_events
