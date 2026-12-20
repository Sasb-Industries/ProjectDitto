@ BEGIN ditto:import_crystal_events (generated, do not edit by hand)
@ Crystal's events for OlivineCity, translated by tools/ditto/import_crystal_events.py.
@ Crystal scene script not ported (story state): OlivineCityNoop1Scene, SCENE_OLIVINECITY_RIVAL_ENCOUNTER
@ Crystal scene script not ported (story state): OlivineCityNoop2Scene, SCENE_OLIVINECITY_NOOP
@ Crystal map callback not ported: MAPCALLBACK_NEWMAP, OlivineCityFlypointCallback
@ Crystal trigger not placed: (13, 12) SCENE_OLIVINECITY_RIVAL_ENCOUNTER -> OlivineCityRivalSceneTop
@ Crystal trigger not placed: (13, 13) SCENE_OLIVINECITY_RIVAL_ENCOUNTER -> OlivineCityRivalSceneBottom

OlivineCity_MapScripts::
	.byte 0

OlivineCity_Sailor1Script::
	msgbox OlivineCity_Sailor1Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (depends on story state: ifequal; Crystal OlivineCityStandingYoungsterScript)
OlivineCity_StandingYoungsterScript::
	msgbox OlivineCity_StandingYoungsterPokegearText_Placeholder, MSGBOX_NPC
	end

OlivineCity_Sailor2Script::
	msgbox OlivineCity_Sailor2Text, MSGBOX_NPC
	end

@ Project Ditto placeholder: needs hand script (script assigned at run time (Crystal's ObjectEvent); Crystal ObjectEvent)
OlivineCity_ObjectEvent::
	end

OlivineCity_Sign::
	msgbox OlivineCity_SignText, MSGBOX_SIGN
	end

OlivineCity_PortSign::
	msgbox OlivineCity_PortSignText, MSGBOX_SIGN
	end

OlivineCity_OlivineGymSign::
	msgbox OlivineCity_OlivineGymSignText, MSGBOX_SIGN
	end

OlivineCity_OlivineLighthouseSign::
	msgbox OlivineCity_OlivineLighthouseSignText, MSGBOX_SIGN
	end

OlivineCity_BattleTowerSign::
	msgbox OlivineCity_BattleTowerSignText, MSGBOX_SIGN
	end

OlivineCity_PokecenterSign::
	goto DittoJohto_EventScript_PokecenterSign

OlivineCity_MartSign::
	goto DittoJohto_EventScript_MartSign

OlivineCity_Sailor1Text:
	.string "Dark roads are dangerous at night.\p"
	.string "But in the pitch-black of night,\p"
	.string "the sea is even more treacherous!\p"
	.string "Without the beacon of the LIGHTHOUSE\p"
	.string "to guide it, no ship can sail.$"

OlivineCity_StandingYoungsterPokegearText_Placeholder:
	.string "That thing you have--it's a POKé GEAR,\n"
	.string "right? Wow, that's cool.$"

OlivineCity_Sailor2Text:
	.string "The sea is sweet!\p"
	.string "Sunsets on the sea are marvelous!\p"
	.string "Sing with me! Yo-ho! Blow the man down!…$"

OlivineCity_SignText:
	.string "OLIVINE CITY\p"
	.string "The Port Closest to Foreign Lands$"

OlivineCity_PortSignText:
	.string "OLIVINE PORT FAST SHIP PIER$"

OlivineCity_OlivineGymSignText:
	.string "OLIVINE CITY POKéMON GYM LEADER:\n"
	.string "JASMINE\p"
	.string "The Steel-Clad Defense Girl$"

OlivineCity_OlivineLighthouseSignText:
	.string "OLIVINE LIGHTHOUSE Also known as the\n"
	.string "GLITTER LIGHTHOUSE$"

OlivineCity_BattleTowerSignText:
	.string "BATTLE TOWER AHEAD Opening Now!$"
@ END ditto:import_crystal_events
